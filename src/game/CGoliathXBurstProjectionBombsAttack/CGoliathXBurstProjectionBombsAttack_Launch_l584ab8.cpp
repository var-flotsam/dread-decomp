// CGoliathXBurstProjectionBombsAttack's unit (tools/tu_map.py unit 835): launches the bombs. With bombs
// already out it sets each one off and tells the owner's timeline; otherwise it spawns one bomb at the
// owner's node (flag +0x64) or a line of bombs across the arena, from one side or from both, and keeps their
// weak handles in the list at +0x38.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkMatrix44Words.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAIReach.h"
#include "game/UnkActor.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

extern "C" int rand();

struct UnkTag_7100241b30;
template <class Tag>
struct UnkSlotArray;
void fn_7100241b30(UnkSlotArray<UnkTag_7100241b30>* self, u32 capacity);

struct UnkBurstBombMovement_b60;
void fn_710058b4ac(UnkBurstBombMovement_b60* self);

extern const u64 g_unk_7101649fd0;  // timeline id: a launch
extern const u64 g_unk_7101649fd8;  // the owner's launch node
extern const Vector3 g_unk_7101649fe0 __attribute__((visibility("hidden")));  // offset from that node
extern const u64 g_unk_7101649ff0;  // timeline id: the single bomb is set off
extern const u64 g_unk_7101649ff8;  // timeline id: a line's bomb is set off
extern CStrId g_unk_71726e55b0 __attribute__((visibility("hidden")));  // the bomb's actor definition

// The bomb's movement (what fn_71005857e8 finds on the bomb actor).
struct UnkBombMovement_l584ab8 {
    void** vtable;
    u8 pad_0x8[0x74];
    f32 field_0x7c;
    u8 pad_0x80[0x480];
    f32 field_0x500;
    u32 field_0x504;
    u8 pad_0x508[0x894];
    f32 target_x;  // 0xd9c
    f32 target_y;  // 0xda0
    f32 target_z;  // 0xda4
    bool first;    // 0xda8

    void vf_0x290(UnkActor* owner) {
        reinterpret_cast<void (*)(UnkBombMovement_l584ab8*, UnkActor*)>(vtable[0x290 / 8])(this, owner);
    }
};
static_assert(__builtin_offsetof(UnkBombMovement_l584ab8, target_x) == 0xd9c, "layout");

UnkBombMovement_l584ab8* fn_71005857e8(UnkActor* actor);

struct UnkBombsData_l584ab8 {
    u8 pad_0x0[0xf4];
    u32 field_0xf4;
};

// A bomb's weak handle, with the actor it refers to by type.
struct UnkBombHandle_l584ab8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
    UnkActor* actor;
};
static_assert(sizeof(UnkBombHandle_l584ab8) == sizeof(WeakHandle), "layout");

struct UnkBombList_l584ab8 {
    UnkBombHandle_l584ab8** data;
    u32 count;
    u32 capacity;
    u32 step;
};

// The actor that makes the attack, with its components by type.
struct UnkBombsOwner_l584ab8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1c0];
    UnkEntity* entity;  // 0x228
    u8 pad_0x230[0x10];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0xa0];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkBombsOwner_l584ab8, timeline) == 0x2e8, "layout");

struct UnkBombsAttack_l584ab8 {
    u8 pad_0x0[0x8];
    UnkBombsOwner_l584ab8* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkBombsData_l584ab8* data;  // 0x28
    u8 pad_0x30[0x8];
    UnkBombList_l584ab8 bombs;  // 0x38
    u8 pad_0x50[0x14];
    bool single;  // 0x64
    u32 field_0x68;

    UnkActor* Actor() const { return reinterpret_cast<UnkActor*>(owner); }
};
static_assert(__builtin_offsetof(UnkBombsAttack_l584ab8, field_0x68) == 0x68, "layout");

// The area of the Goliath's arena the bombs land in.
struct UnkGoliathArea_l584ab8 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

struct UnkGoliathXAI_l584ab8 {
    u8 pad_0x0[0x14c70];
    UnkGoliathArea_l584ab8 area;  // 0x14c70
};

// The address of a temporary, for the callees that take their matrix by pointer.
template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

static inline const Matrix44* TransformOf(UnkActor* actor) {
    return reinterpret_cast<const Matrix44*>(actor->field_0x38);
}

// A counted reference to a weak handle.
struct UnkBombRef_l584ab8 {
    UnkRefObject* object;

    explicit UnkBombRef_l584ab8(UnkRefObject* p) : object(p) {
        if (p)
            ++p->ref_count;
    }
    ~UnkBombRef_l584ab8() { Release(); }
    UnkBombRef_l584ab8& operator=(UnkRefObject* p) {
        if (object != p) {
            if (p)
                ++p->ref_count;
            Release();
            object = p;
        }
        return *this;
    }

    UnkBombHandle_l584ab8* Get() const { return reinterpret_cast<UnkBombHandle_l584ab8*>(object); }
    void Release() {
        if (UnkBombHandle_l584ab8* h = Get()) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
    UnkActor* Actor() const { return object ? Get()->actor : nullptr; }
};

// GetWeakHandle, with a new handle's count set before its vtable: the game's order here.
static inline WeakHandle* HandleOf(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

// The id's text, counting the read.
static inline const char* TextOf(CStrId& id) {
    ++id.data->reads;
    return reinterpret_cast<const char*>(&id.data->String());
}

// Loads the actor definition `id` and returns the new actor's weak handle.
static inline UnkRefObject* Spawn(UnkActorDefFactory* factory, const char* text, CStrId* id,
                                  UnkSpawnFlags_le0014c flags) {
    return HandleOf(reinterpret_cast<UnkWeakTarget*>(
        fn_710119438c(factory, text, id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(flags), nullptr)));
}

static inline void PushBack(UnkBombList_l584ab8* list, const UnkBombRef_l584ab8& ref) {
    // A full list grows to the next multiple of its step.
    u32 n = list->count;
    u32 capacity = list->capacity;
    if (capacity <= n && list->step != 0)
        capacity = (n / list->step + 1) * list->step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_7100241b30(reinterpret_cast<UnkSlotArray<UnkTag_7100241b30>*>(list), capacity);
    UnkBombHandle_l584ab8** slot = &list->data[list->count];
    *slot = nullptr;
    AssignRef(slot, ref.Get());
    ++list->count;
}

// Adds a spawned bomb to the list and puts it at `pos`; returns its movement or null.
static inline UnkBombMovement_l584ab8* Launch(UnkBombList_l584ab8& bombs, const UnkBombRef_l584ab8& ref,
                                              const Vector3* pos) {
    PushBack(&bombs, ref);
    ref.Get()->actor->vf_0xd0(pos, true);
    return fn_71005857e8(ref.Get()->actor);
}

void fn_7100584ab8(UnkBombsAttack_l584ab8* self) {
    if (self->bombs.count != 0) {
        --self->field_0x68;
        for (UnkBombHandle_l584ab8 **it = self->bombs.data, **end = it + self->bombs.count; it != end; ++it) {
            UnkBombRef_l584ab8 ref(reinterpret_cast<UnkRefObject*>(*it));
            UnkActor* bomb = ref.Actor();
            if (!bomb)
                continue;
            UnkBombMovement_l584ab8* movement = fn_71005857e8(bomb);
            if (!movement)
                continue;
            fn_710058b4ac(reinterpret_cast<UnkBurstBombMovement_b60*>(movement));
            if (UnkTimelineComponent* timeline = self->owner->timeline) {
                const u64* id = self->single ? &g_unk_7101649ff0 : &g_unk_7101649ff8;
                u32 mask = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, id, &mask, false, -1.0f);
            }
        }
        return;
    }

    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        u32 mask = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_7101649fd0, &mask, false, -1.0f);
    }

    UnkBombsOwner_l584ab8* owner = self->owner;
    Vector3 pos(owner->x, owner->y, owner->z);
    Matrix44 node = {};
    node.m[15] = 1.0f;
    node.m[10] = 1.0f;
    node.m[5] = 1.0f;
    node.m[0] = 1.0f;
    if (fn_71011735e8(owner->entity, &g_unk_7101649fd8, &node, 0)) {
        pos = Vector3(node.m[3], node.m[7], node.m[11]);
        // The offset turned by the node's rotation.
        Vector3 offset = TransformPointByMatrixWithPerspectiveDivide(
            reinterpret_cast<const UnkMat4f*>(
                AddressOf(CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&node)))),
            &g_unk_7101649fe0);
        pos.x = offset.x + pos.x;
        pos.y = offset.y + pos.y;
        pos.z = offset.z + pos.z;
    }

    if (self->single) {
        UnkBombRef_l584ab8 ref(Spawn(g_unk_71726a0220, TextOf(g_unk_71726e55b0), &g_unk_71726e55b0,
                                     UnkSpawnFlags_le0014c(g_unk_7172a0ba48)));
        if (ref.Actor()) {
            if (UnkBombMovement_l584ab8* movement = Launch(self->bombs, ref, &pos)) {
                movement->vf_0x290(self->Actor());
                movement->field_0x7c = 1.0f;
                movement->field_0x504 = self->data->field_0xf4;
                movement->first = true;
            }
        }
        return;
    }

    f32 chance = (rand() & 0x7fff) * (1.0 / 32767.0);
    ReflectedObject* ai = self->owner->ai;
    UnkGoliathXAI_l584ab8* goliath = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100587ee4())
                                         ? reinterpret_cast<UnkGoliathXAI_l584ab8*>(ai)
                                         : nullptr;
    UnkAIReach reach = fn_7100977b90(fn_7100d7c990(self->Actor())->field_0x1f8);
    (void)reach;
    if (!goliath)
        return;

    UnkGoliathArea_l584ab8* area = &goliath->area;
    UnkActor* actor = self->Actor();
    const Matrix44* transform = TransformOf(actor);
    f32 start_x = actor->field_0x44;
    f32 z = actor->field_0x64;
    start_x = start_x + fn_710002614c(transform).m[2] * -350.0f;
    f32 start_y = area->min_y + 100.0f;
    f32 end_x = area->max_x + -150.0f;
    f32 end_y = area->max_y + -150.0f;
    // Facing right the line ends at the arena's left side, else at its right side.
    if (fn_710002614c(TransformOf(self->Actor())).m[2] > 0.0f)
        end_x = area->min_x + 150.0f;
    bool both_sides = chance < 0.5f;
    f32 count = both_sides ? 2.0f : 4.0f;
    f32 step_x = (end_x - start_x) / (count + -1.0f);
    f32 step_y = (end_y - start_y) / (count + -1.0f);

    bool first = true;
    if (!both_sides) {
        for (s32 i = 0; count > i; ++i) {
            UnkBombRef_l584ab8 ref(Spawn(g_unk_71726a0220, TextOf(g_unk_71726e55b0), &g_unk_71726e55b0,
                                         UnkSpawnFlags_le0014c(g_unk_7172a0ba48)));
            if (ref.Actor()) {
                if (UnkBombMovement_l584ab8* movement = Launch(self->bombs, ref, &pos)) {
                    f32 offset_x = step_x * i;
                    f32 offset_y = step_y * i;
                    f32 x = start_x + offset_x;
                    f32 y = start_y + offset_y;
                    movement->vf_0x290(self->Actor());
                    movement->target_z = z;
                    movement->field_0x504 = 1;
                    movement->target_x = x;
                    movement->target_y = y;
                    movement->field_0x7c = 0.0f;
                    movement->first = first;
                    first = false;
                }
            }
        }
    } else {
        // One bomb from each side a step, towards the middle.
        for (s32 i = 0; count > i; ++i) {
            f32 offset_x = step_x * i;
            f32 y = start_y + step_y * i;
            UnkBombRef_l584ab8 ref(Spawn(g_unk_71726a0220, TextOf(g_unk_71726e55b0), &g_unk_71726e55b0,
                                         UnkSpawnFlags_le0014c(g_unk_7172a0ba48)));
            if (ref.Actor()) {
                if (UnkBombMovement_l584ab8* movement = Launch(self->bombs, ref, &pos)) {
                    f32 x = start_x + offset_x;
                    movement->vf_0x290(self->Actor());
                    movement->field_0x504 = 1;
                    movement->target_z = z;
                    movement->target_x = x;
                    movement->target_y = y;
                    movement->field_0x7c = 0.0f;
                    movement->first = first;
                    first = false;
                }
            }
            ref = Spawn(g_unk_71726a0220, TextOf(g_unk_71726e55b0), &g_unk_71726e55b0,
                        UnkSpawnFlags_le0014c(g_unk_7172a0ba48));
            if (ref.Actor()) {
                if (UnkBombMovement_l584ab8* movement = Launch(self->bombs, ref, &pos)) {
                    f32 x = end_x - offset_x;
                    movement->vf_0x290(self->Actor());
                    movement->target_x = x;
                    movement->field_0x500 = 0.6f;
                    movement->field_0x504 = 1;
                    movement->target_y = y;
                    movement->target_z = 0.0f;
                    movement->field_0x7c = 0.0f;
                    movement->first = first;
                    first = false;
                }
            }
        }
    }
}
