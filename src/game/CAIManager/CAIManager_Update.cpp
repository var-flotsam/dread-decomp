// CAIManager's unit (tools/tu_map.py, unit 2540): the manager's per-frame update. It updates its seven
// subsystems with the frame time, counts down two timers, stops when an EMMI component is in the state
// fn_71005436e8 tests (fn_7100da9990), and keeps two lists of screen labels: with the AI tunables'
// bShowEnemyLife on, each AI's label follows it and shows two of its values; and the floating labels
// rise, fade out over their last half second and are removed when their time is up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <wchar.h>

#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU257.h"
#include "game/UnkTU811.h"
#include "game/UnkTextNode257.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAIManager/CTunableAIManager.h"
#include "reflected/CCharClassAIComponent.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkTimedRef;
struct UnkEmmyAIComponent_b46a1;
struct UnkItemBase_71011a91c4;

// The objects fn_7100552d7c lists (as src/game/CBreakableTileGroup.cpp sees them): a component at +0x10.
struct UnkListedItem {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* field_0x10;
};

// An AI's state (+0x1b8 of its component): two values the debug label shows, and its mode (2: the
// label goes away).
struct UnkAIState_da92b0 {
    u8 pad_0x0[0x50];
    f32 field_0x50;
    f32 field_0x54;
    u8 pad_0x58[0x18];
    s32 mode;
};

// What a debug label follows: its transform, its state, and a handle at +0x240 whose object, when it is a
// CCharClassAIComponent with debug_label_fixed_on_screen set, pins the label in place.
struct UnkAITarget_da92b0 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    UnkAIState_da92b0* state;  // 0x1b8
    u8 pad_0x1c0[0x80];
    WeakHandle* field_0x240;
};
static_assert(__builtin_offsetof(UnkAITarget_da92b0, state) == 0x1b8, "UnkAITarget_da92b0 placeholder layout");
static_assert(__builtin_offsetof(UnkAITarget_da92b0, field_0x240) == 0x240, "UnkAITarget_da92b0 placeholder layout");

struct UnkTextStyle_da92b0 {
    u8 pad_0x0[0x150];
    f32 r, g, b;  // 0x150
};

void fn_710020bbe4(void* position, const f32* value);

// A screen label: its position (+0x20), whether it changed (+0x11b) and its text (+0x130).
struct UnkLabel_da92b0 {
    u8 pad_0x0[0x20];
    u8 position[0xfb];
    bool changed;  // 0x11b
    u8 pad_0x11c[0x14];
    UnkTextNode257* text;  // 0x130

    void SetPosition(const Vector3& value) { fn_710020bbe4(position, &value.x); }
    void SetText(const wchar_t* string) {
        fn_71001c4418(text, reinterpret_cast<const s32*>(string));
        changed = true;
    }
};
static_assert(__builtin_offsetof(UnkLabel_da92b0, changed) == 0x11b, "UnkLabel_da92b0 placeholder layout");
static_assert(__builtin_offsetof(UnkLabel_da92b0, text) == 0x130, "UnkLabel_da92b0 placeholder layout");

struct UnkDebugLabel_da92b0 {
    UnkLabel_da92b0* label;
    UnkRefPtr target;  // a weak handle to an UnkAITarget_da92b0
    UnkDebugLabel_da92b0* next;

    ~UnkDebugLabel_da92b0() {
        if (label) {
            fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(label), 0);
            label = nullptr;
        }
    }
    UnkAITarget_da92b0* Target() const {
        WeakHandle* handle = static_cast<WeakHandle*>(target.ptr);
        return handle ? reinterpret_cast<UnkAITarget_da92b0*>(handle->target) : nullptr;
    }
    UnkAITarget_da92b0* operator->() const {
        return reinterpret_cast<UnkAITarget_da92b0*>(static_cast<WeakHandle*>(target.ptr)->target);
    }
};

struct UnkFloatingLabel_da92b0 {
    UnkLabel_da92b0* label;
    f32 time;
    Vector3 position;
    UnkFloatingLabel_da92b0* next;

    ~UnkFloatingLabel_da92b0() {
        if (label) {
            fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(label), 0);
            label = nullptr;
        }
    }
};
static_assert(__builtin_offsetof(UnkFloatingLabel_da92b0, next) == 0x18, "UnkFloatingLabel_da92b0 placeholder layout");

template <class Node>
struct UnkNodeList_da92b0 : base::UnkVtableList<Node> {
    struct Iterator {
        Node* node;

        Iterator& operator++() {
            node = node->next;
            return *this;
        }
    };

    // Unlinks, destroys and frees `node`; returns the place after it, or the end if it is not listed.
    Iterator Erase(Node* node) {
        Node* prev = nullptr;
        Node* it = this->head;
        while (it) {
            Node* cur = it;
            Node* next = it->next;
            it = next;
            if (cur != node) {
                prev = cur;
                continue;
            }
            if (prev) {
                prev->next = next;
                if (this->tail == node)
                    this->tail = prev;
            } else {
                this->head = next;
            }
            if (--this->count == 0) {
                this->head = nullptr;
                this->tail = nullptr;
            }
            node->~Node();
            this->allocator->Free(node);
            return {next};
        }
        return {nullptr};
    }
};

struct UnkAIManagerLink_da92b0 {
    UnkAITarget_da92b0* object;
    UnkAIManagerLink_da92b0* next;
};

struct UnkAIManager_da92b0 {
    u8 pad_0x0[0x20];
    UnkAIManagerLink_da92b0* field_0x20;  // the AIs whose state may get a debug label (fn_7100da9bd4)
    u8 pad_0x28[0x80 - 0x28];
    u8 field_0x80[1];
    u8 pad_0x81[0x228 - 0x81];
    u8 field_0x228[1];
    u8 pad_0x229[0x330 - 0x229];
    u8 field_0x330[1];
    u8 pad_0x331[0x368 - 0x331];
    u8 field_0x368[1];
    u8 pad_0x369[0x3f0 - 0x369];
    u8 field_0x3f0[1];
    u8 pad_0x3f1[0x470 - 0x3f1];
    u8 field_0x470[1];
    u8 pad_0x471[0x5e0 - 0x471];
    u8 field_0x5e0[1];
    u8 pad_0x5e1[0x2410 - 0x5e1];
    WeakHandle* field_0x2410;  // while its object lives, field_0x2418 counts down to fn_7100da9194
    f32 field_0x2418;
    bool field_0x241c;  // while set, field_0x2420 counts down to zero
    u8 pad_0x241d[3];
    f32 field_0x2420;
    u8 pad_0x2424[0x2528 - 0x2424];
    UnkNodeList_da92b0<UnkDebugLabel_da92b0> debug_labels;  // 0x2528
    u8 pad_0x2558[0x2598 - 0x2558];
    bool debug_labels_made;  // 0x2598
    u8 pad_0x2599[0x25a0 - 0x2599];
    UnkNodeList_da92b0<UnkFloatingLabel_da92b0> floating_labels;  // 0x25a0
};
static_assert(__builtin_offsetof(UnkAIManager_da92b0, debug_labels) == 0x2528, "UnkAIManager placeholder layout");
static_assert(__builtin_offsetof(UnkAIManager_da92b0, floating_labels) == 0x25a0, "UnkAIManager placeholder layout");

// The subsystems (+0x80, +0x228, +0x330, +0x368, +0x3f0 and +0x470, +0x5e0), each updated with the frame time.
void fn_710063a7d4(void* subsystem, f32 dt);
void fn_7100475604(void* subsystem, f32 dt);
void fn_71003fa378(void* subsystem, f32 dt);
void fn_71006dee0c(void* subsystem, f32 dt);
void fn_71006bd5a8(void* subsystem, f32 dt);
void fn_71006a1ef0(void* subsystem, f32 dt);
void fn_7100da9990(UnkAIManager_da92b0* self, bool a, bool b, bool c);
// The render manager's projection of a world position to screen coordinates, and its screen size.
void fn_7100219698(UnkRenderManager* self, const f32* position, s32* a, s32* b, u32 c, u32 d, u32 e);
u32 fn_7100219780(UnkRenderManager* self);
u32 fn_7100219744(UnkRenderManager* self);
void SetColorAndCacheRGBA8Bytes(UnkTextStyle_da92b0* style, const f32* colour);

extern const wchar_t g_unk_7101648650[] __attribute__((visibility("hidden")));  // L"%.2f/%.2f"

// A floating label's opacity: full until its last half second.
static inline f32 Alpha(f32 time) {
    f32 alpha = (time > 0.5f ? 0.5f : time) * 2.0f;
    if (time <= 0.0f)
        alpha = 0.0f;
    return alpha;
}

// Puts a label at a pixel position, normalised by the screen size.
template <class Node>
static inline void PlaceAt(Node* node, const s32& x, const s32& y) {
    f32 height = static_cast<f32>(fn_7100219780(g_unk_7101d47300));
    f32 width = static_cast<f32>(fn_7100219744(g_unk_7101d47300));
    f32 screen_x = static_cast<f32>(x * 2) / width + -1.0f;
    f32 screen_y = static_cast<f32>(y * 2) / height + -1.0f;
    node->label->SetPosition(Vector3(screen_x, height / width * screen_y, 0.0f));
}

void fn_7100da92b0(UnkAIManager_da92b0* self, f32 dt) {
    fn_710063a7d4(self->field_0x80, dt);
    fn_7100475604(self->field_0x228, dt);
    fn_71003fa378(self->field_0x330, dt);
    fn_71006dee0c(self->field_0x368, dt);
    fn_71006bd5a8(self->field_0x3f0, dt);
    fn_71006bd5a8(self->field_0x470, dt);
    fn_71006a1ef0(self->field_0x5e0, dt);

    if (self->field_0x2410 && self->field_0x2410->target) {
        self->field_0x2418 -= dt;
        if (self->field_0x2418 <= 0.0f)
            fn_7100da9194(reinterpret_cast<UnkTimedRef*>(self));
    }
    if (self->field_0x241c) {
        self->field_0x2420 -= dt;
        if (self->field_0x2420 <= 0.0f)
            self->field_0x2420 = 0.0f;
    }

    if (!fn_7100deabe4(g_unk_7101d47310)) {
        base::global::CRntVector<UnkListedItem*>* items = fn_7100552d7c();
        UnkListedItem** it = items->data;
        UnkListedItem** end = it + items->count;
        for (; it != end; ++it) {
            UnkListedItem* item = *it;
            if (!item)
                continue;
            ReflectedObject* component = item->field_0x10;
            if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710053b934()))
                continue;
            if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(component))) {
                fn_7100da9990(self, true, true, true);
                break;
            }
        }
    }

    if (!reinterpret_cast<const CAIManager::CTunableAIManager&>(g_tunable_ai_manager).bShowEnemyLife) {
        self->debug_labels.ClearDestroying();
        self->debug_labels_made = false;
    } else {
        if (!self->debug_labels_made) {
            self->debug_labels_made = true;
            for (UnkAIManagerLink_da92b0* link = self->field_0x20; link; link = link->next) {
                if (link->object->state)
                    fn_7100da9bd4(self, link->object);
            }
        }
        UnkNodeList_da92b0<UnkDebugLabel_da92b0>::Iterator it{self->debug_labels.head};
        while (it.node) {
            UnkAITarget_da92b0* target = it.node->Target();
            if (!target) {
                it = self->debug_labels.Erase(it.node);
            } else if (!target->state || target->state->mode == 2) {
                it = self->debug_labels.Erase(it.node);
            } else if (!it.node->label) {
                it = self->debug_labels.Erase(it.node);
            } else {
                ReflectedObject* pin =
                    target->field_0x240 ? reinterpret_cast<ReflectedObject*>(target->field_0x240->target) : nullptr;
                if (pin && fn_710009d50c(pin->refl_GetDynamicClass(), fn_7100408b2c()) &&
                    reinterpret_cast<CCharClassAIComponent*>(pin)->debug_label_fixed_on_screen) {
                    it.node->label->SetPosition(Vector3(-0.1f, -0.5f, 0.0f));
                } else {
                    Vector3 world = (*it.node)->transform.GetTranslation();
                    s32 x;
                    s32 y = 0;
                    fn_7100219698(g_unk_7101d47300, &world.x, &x, &y, 0, 0, 1);
                    PlaceAt(it.node, x, y);
                }
                wchar_t text[0x20];
                UnkAIState_da92b0* state = (*it.node)->state;
                swprintf(text, 0x20, g_unk_7101648650, static_cast<double>(state->field_0x54),
                         static_cast<double>(state->field_0x50));
                it.node->label->SetText(text);
                ++it;
            }
        }
    }

    UnkNodeList_da92b0<UnkFloatingLabel_da92b0>::Iterator it{self->floating_labels.head};
    while (it.node) {
        it.node->time -= dt;
        if (it.node->time <= 0.0f) {
            it = self->floating_labels.Erase(it.node);
        } else if (!it.node->label) {
            it = self->floating_labels.Erase(it.node);
        } else {
            it.node->position.y += dt * 200.0f;
            s32 x;
            s32 y = 0;
            fn_7100219698(g_unk_7101d47300, &it.node->position.x, &x, &y, 0, 0, 1);
            PlaceAt(it.node, x, y);
            const UnkTextStyle_da92b0* style = reinterpret_cast<UnkTextStyle_da92b0*>(it.node->label->text->layer);
            f32 alpha = Alpha(it.node->time);
            const f32 colour[4] = {style->r, style->g, style->b, alpha};
            SetColorAndCacheRGBA8Bytes(reinterpret_cast<UnkTextStyle_da92b0*>(it.node->label->text->layer), colour);
            ++it;
        }
    }
}
