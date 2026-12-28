// The CKraidAIComponent unit. fn_71005fc028, the start step: after the base's step, refreshes the two areas
// (+0x14ce0, +0x14d30) from the boxes of the objects their links resolve to, sets up the fight's state, sends
// the animation a fixed request with mode 2, silences the layer node and hooks the listener (+0x14e08) to
// the animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassKraidAttack.h"
#include "game/UnkActionSend.h"
#include "game/UnkGameManager.h"
#include "game/UnkSlots.h"
#include "game/UnkTU218.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/animtree/CLayerNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern u64 g_unk_710164a210;
extern __attribute__((visibility("hidden"))) u64 g_unk_71726f3798;  // the layer node's key
void* fn_71005fc64c(UnkWeakTarget* target);
void fn_7100602158();

struct UnkKraidHash_l5fc028 {
    u8 pad_0x0[0x30];
    u64 hash;
};
extern __attribute__((visibility("hidden"))) UnkKraidHash_l5fc028* g_unk_71726f3768;

struct UnkKraidTunable_l5fc028 {
    u8 pad_0x0[0x30];
    s32 mode;   // 0x30
    u32 value;  // 0x34
};

// A handle to an actor, resolved from its reflected source on first use.
struct UnkKraidLink_l5fc028 {
    u8 pad_0x0[0x8];
    u8 source[0x28];
    u32 state;
    u32 pad_0x34;
    base::CountedRef handle;

    WeakHandle* Handle() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(source);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return reinterpret_cast<WeakHandle*>(handle.ptr);
    }
};
static_assert(sizeof(UnkKraidLink_l5fc028) == 0x40, "layout");

struct UnkKraidBox_l5fc028 {
    base::math::CVector3D min;
    base::math::CVector3D max;
};

// The object a link's actor is tracked by: it reports its box.
struct UnkKraidBounded_l5fc028 {
    u8 field_0x8[0x8];
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkKraidBox_l5fc028 Box(const void* arg);
};

struct UnkKraidTracker_l5fc028 {
    u8 pad_0x0[0x30];
    UnkKraidBounded_l5fc028* object;  // 0x30
};

// A box seen in the plane.
struct UnkKraidCorners_l5fc028 {
    base::math::CVector2D min;
    base::math::CVector2D max;

    UnkKraidCorners_l5fc028() = default;
    explicit UnkKraidCorners_l5fc028(const UnkKraidBox_l5fc028& box) {
        fn_710007b430(&min, &box.min);
        fn_710007b430(&max, &box.max);
    }
};

// Takes the corners of the box of the object the link resolves to.
static inline void Refresh(UnkKraidLink_l5fc028* link, UnkKraidCorners_l5fc028* out) {
    if (link->state == 0)
        return;
    WeakHandle* handle = link->Handle();
    UnkKraidTracker_l5fc028* tracker =
        reinterpret_cast<UnkKraidTracker_l5fc028*>(fn_710028aca8(handle ? handle->target : nullptr));
    if (!tracker)
        return;
    UnkKraidBounded_l5fc028* object = tracker->object;
    UnkKraidCorners_l5fc028 corners(object->Box(&object->field_0x8));
    out->min.x = corners.min.x;
    out->min.y = corners.min.y;
    out->max.x = corners.max.x;
    out->max.y = corners.max.y;
}

struct UnkKraidNodeMap_l5fc028 {
    u8 pad_0x0[0x78];
    ReflectedObject** values;  // 0x78
    u64* keys;                 // 0x80
    u32 count;                 // 0x88

    ReflectedObject** Find(const u64& key) {
        for (u64 i = 0; i != count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return values + count;
    }
};

struct UnkKraidTree_l5fc028 {
    u8 pad_0x0[0x40];
    UnkKraidNodeMap_l5fc028* map;  // 0x40
};

// The scene object's slots: the table that finds one by its key is at +0x78.
struct UnkKraidSlots_l5fc028 {
    u8 pad_0x0[0x78];
    void* table;
};

struct UnkKraidSceneObject_l5fc028 {
    u8 pad_0x0[0x138];
    UnkKraidSlots_l5fc028* slots;  // 0x138
};

struct UnkKraidScene_l5fc028 {
    u8 pad_0x0[0x50];
    UnkKraidSceneObject_l5fc028* object;  // 0x50
};

struct UnkKraidOwner_l5fc028 {
    u8 pad_0x0[0x220];
    UnkKraidTree_l5fc028* tree;    // 0x220
    UnkKraidScene_l5fc028* scene;  // 0x228
};

struct UnkKraidParams_l5fc028 {
    u8 pad_0x0[0x530];
    f32 life;  // 0x530
    u8 pad_0x534[8];
    f32 low;   // 0x53c
    f32 high;  // 0x540
};

struct UnkKraidAI_l5fc028;

struct UnkKraidFlags_l5fc028 {
    bool field_0x0;
    bool field_0x1;
    bool field_0x2;
    bool field_0x3;
    bool field_0x4;
    bool field_0x5;
    bool field_0x6;
};

struct UnkKraidListener_l5fc028 {
    u8 pad_0x0[8];
    UnkKraidAI_l5fc028* owner;  // 0x8
    void (*callback)();         // 0x10
    UnkRefPtr track;            // 0x18: the track's weak handle

    void SetCallback(UnkKraidAI_l5fc028* object, void (*function)()) {
        owner = object;
        callback = function;
    }

    // Unregisters from the track followed now.
    void Disconnect() {
        if (UnkRefObject* handle = track.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_710117b3f0(target, this);
            ResetRef(&track.ptr);
        }
    }

    // Follows `target` and registers with it.
    void Connect(UnkWeakTarget* target) {
        UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
        fn_7100316018(target, ref);
        fn_710117b3e8(ref->handle ? ref->handle->target : nullptr, this);
    }
};

struct UnkKraidAI_l5fc028 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkKraidOwner_l5fc028* owner;  // 0x30
    u8 pad_0x38[0x14970];
    f32 field_0x149a8;
    u8 pad_0x149ac[4];
    f32 life;  // 0x149b0
    void* field_0x149b8;
    bool field_0x149c0;
    f32 field_0x149c4;
    u8 pad_0x149c8[8];
    UnkKraidFlags_l5fc028 flags;  // 0x149d0
    u8 pad_0x149d7[9];
    bool field_0x149e0;
    bool field_0x149e1;
    u32 field_0x149e4;
    u8 pad_0x149e8[0x28];
    u32 field_0x14a10;
    bool field_0x14a14;
    u8 pad_0x14a15[0x1b];
    UnkKraidParams_l5fc028* params;  // 0x14a30
    u8 pad_0x14a38[0x14ca0 - 0x14a38];
    UnkKraidLink_l5fc028 first_link;   // 0x14ca0
    UnkKraidCorners_l5fc028 first;     // 0x14ce0
    UnkKraidLink_l5fc028 second_link;  // 0x14cf0
    UnkKraidCorners_l5fc028 second;    // 0x14d30
    u8 pad_0x14d40[0xc0];
    u8 field_0x14e00;
    u8 pad_0x14e01[7];
    UnkKraidListener_l5fc028 listener;  // 0x14e08

    void vf_0x208(bool a, bool b) {
        reinterpret_cast<void (*)(UnkKraidAI_l5fc028*, bool, bool)>(vtable[0x208 / 8])(this, a, b);
    }
};
static_assert(__builtin_offsetof(UnkKraidAI_l5fc028, flags) == 0x149d0, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l5fc028, field_0x14a10) == 0x14a10, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l5fc028, params) == 0x14a30, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l5fc028, first) == 0x14ce0, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l5fc028, listener) == 0x14e08, "layout");

static inline UnkLayerNode* FindLayer(UnkKraidTree_l5fc028* tree) {
    UnkKraidNodeMap_l5fc028* map = tree->map;
    ReflectedObject** it = map->Find(g_unk_71726f3798);
    ReflectedObject* layer = nullptr;
    if (it != map->values + map->count) {
        if (ReflectedObject* node = *it)
            layer = fn_710009d50c(node->refl_GetDynamicClass(), fn_71002e43a4()) ? node : nullptr;
    }
    return reinterpret_cast<UnkLayerNode*>(layer);
}

// Smooth ramp of t over 0..1.
static inline f32 Ease(f32 t) {
    f32 r = t * t;
    if (!(t >= 1.0f)) {
        const f32 u = 1.0f - t;
        const f32 w = 1.0f - u * u;
        if (t < 0.0f) {
            r = w;
        } else {
            const f32 rest = u * w;
            r = t * r + rest;
        }
    }
    return !(r <= 0.0f) ? r : 0.0f;
}

// Sets the life left and shows the part lost on the scene object's slot.
static inline void SetLife(UnkKraidAI_l5fc028* self, f32 life) {
    self->life = life;
    UnkKraidSceneObject_l5fc028* object = self->owner->scene->object;
    const u64 key = 0x6b084cde3ed5995e;
    u32 id = -1;
    if (object && fn_7100199d88(object->slots->table, &key, &id)) {
        const f32 v = Ease(1.0f - life / self->params->life);
        base::math::CVector4D color;
        color.x = v;
        color.y = v;
        color.z = v;
        color.w = 1.0f;
        fn_71001c2764(reinterpret_cast<UnkSlots*>(object->slots), id, 0, &color, 1, true);
    }
}

static inline f32 RandomBetween(f32 low, f32 high) {
    const f32 r = static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
    return low + (high - low) * r;
}

static inline UnkWeakTarget* FindTarget(UnkGameManager* manager, UnkKraidHash_l5fc028* const& name,
                                        u32 flags_value) {
    const u64 key = name->hash;
    const u32 flags = flags_value;
    return fn_7100debbc8(manager, &key, &flags);
}

void fn_71005fc028(UnkKraidAI_l5fc028* self) {
    fn_71003acb5c(reinterpret_cast<UnkCoreXAI_A2_b73*>(self));
    self->field_0x149a8 = -1.0f;
    Refresh(&self->first_link, &self->first);
    Refresh(&self->second_link, &self->second);
    UnkKraidTunable_l5fc028* tunable = reinterpret_cast<UnkKraidTunable_l5fc028*>(&g_tunable_char_class_kraid_ai_component);
    if (tunable->mode == 1)
        self->vf_0x208(true, true);
    if (UnkKraidSceneObject_l5fc028* object = self->owner->scene->object)
        fn_7100199420(object->slots->table, &g_unk_710164a210, false);
    SetLife(self, self->params->life);
    self->field_0x149b8 =
        fn_71005fc64c(FindTarget(g_unk_7101d47310, g_unk_71726f3768, g_unk_71727bebb8));
    self->field_0x149c0 = false;
    self->field_0x149e1 = false;
    self->field_0x14a10 = 0;
    self->flags = UnkKraidFlags_l5fc028();
    self->field_0x149c4 = RandomBetween(self->params->low, self->params->high);
    UnkKraidTree_l5fc028* tree = self->owner->tree;
    UnkSendAction(tree, 0xdec1d0efc9e2415f, 0x9317bfcf28edee2b, 2, base::global::timeline::AllLayers().bits);
    self->field_0x149e0 = true;
    self->field_0x14a14 = false;
    self->field_0x149e4 = tunable->value;
    if (tree) {
        fn_71002e465c(FindLayer(tree), 0.0f);
        self->listener.SetCallback(self, fn_7100602158);
        self->listener.Disconnect();
        self->listener.Connect(reinterpret_cast<UnkWeakTarget*>(tree));
    }
    self->field_0x14e00 = 0;
}
