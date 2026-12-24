// CGoliathXBurstProjectionBombsAttack's unit (tools/tu_map.py unit 835): launches the bombs. With bombs
// already out it sets each one off and tells the owner's timeline; otherwise it spawns one bomb at the
// owner's node (flag +0x64) or a line of bombs across the arena, from one side or from both, and keeps their
// weak handles in the list at +0x38. Inferred names, layouts and comments are unchecked unless marked.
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

struct UnkBombList_l584ab8 {
    WeakHandle** data;
    u32 count;
    u32 capacity;
    u32 step;
};

// The attack's back reference to the actor that makes it.
struct UnkOwnerRef_l584ab8 {
    UnkActor* actor;

    UnkActor* Get() const { return actor; }
    operator UnkActor*() const { return Get(); }
    UnkActor* operator->() const { return Get(); }
};

struct UnkBombsAttack_l584ab8 {
    u8 pad_0x0[0x8];
    UnkOwnerRef_l584ab8 owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkBombsData_l584ab8* data;  // 0x28
    u8 pad_0x30[0x8];
    UnkBombList_l584ab8 bombs;  // 0x38
    u8 pad_0x50[0x14];
    bool single;  // 0x64
    u32 field_0x68;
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
    WeakHandle* handle;

    explicit UnkBombRef_l584ab8(WeakHandle* h) : handle(h) {
        if (h)
            ++h->ref_count;
    }
    ~UnkBombRef_l584ab8() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    UnkBombRef_l584ab8& operator=(WeakHandle* h) {
        AssignRef(&handle, h);
        return *this;
    }
};

// The id's text, counting the read.
static inline const char* TextOf(CStrId& id) {
    ++id.data->reads;
    return reinterpret_cast<const char*>(&id.data->String());
}

// Loads the actor definition `id` and returns the new actor's weak handle.
static inline WeakHandle* Spawn(UnkActorDefFactory* factory, const char* text, CStrId* id, UnkSpawnFlags_le0014c flags) {
    return GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(
        fn_710119438c(factory, text, id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(flags), nullptr)));
}

// The capacity a list of `n` entries needs for one more: the next multiple of its step when it is full.
static inline u32 GrownCapacity(u32 n, u32 capacity, u32 step) {
    if (n < capacity || step == 0)
        return capacity;
    return (n / step + 1) * step;
}

static inline void PushBack(UnkBombList_l584ab8* list, const UnkBombRef_l584ab8& ref) {
    u32 n = list->count;
    u32 capacity = GrownCapacity(n, list->capacity, list->step);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_7100241b30(reinterpret_cast<UnkSlotArray<UnkTag_7100241b30>*>(list), capacity);
    WeakHandle** slot = &list->data[list->count];
    *slot = nullptr;
    AssignRef(slot, ref.handle);
    ++list->count;
}

// Adds a spawned bomb to the list and puts it at `pos`; returns its movement, handed to `owner`, or null.
static inline UnkBombMovement_l584ab8* Launch(const UnkOwnerRef_l584ab8& owner, UnkBombList_l584ab8& bombs,
                                              const UnkBombRef_l584ab8& ref, const Vector3* pos) {
    PushBack(&bombs, ref);
    reinterpret_cast<UnkActor*>(ref.handle->target)->vf_0xd0(pos, true);
    UnkBombMovement_l584ab8* movement = fn_71005857e8(reinterpret_cast<UnkActor*>(ref.handle->target));
    if (movement)
        movement->vf_0x290(owner);
    return movement;
}
void fn_7100584ab8(UnkBombsAttack_l584ab8* self) {
    if (self->bombs.count != 0) {
        --self->field_0x68;
        for (WeakHandle **it = self->bombs.data, **end = it + self->bombs.count; it != end; ++it) {
            UnkBombRef_l584ab8 ref(*it);
            if (!ref.handle)
                continue;
            UnkWeakTarget* target = ref.handle->target;
            if (!target)
                continue;
            UnkBombMovement_l584ab8* movement = fn_71005857e8(reinterpret_cast<UnkActor*>(target));
            if (!movement)
                continue;
            fn_710058b4ac(reinterpret_cast<UnkBurstBombMovement_b60*>(movement));
            UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
            if (timeline) {
                const u64* id = self->single ? &g_unk_7101649ff0 : &g_unk_7101649ff8;
                u32 mask = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, id, &mask, false, -1.0f);
            }
        }
        return;
    }

    if (UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
        u32 mask = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_7101649fd0, &mask, false, -1.0f);
    }

    UnkActor* owner = self->owner;
    Vector3 pos(owner->field_0x44, owner->field_0x54, owner->field_0x64);
    Matrix44 node = {};
    node.m[15] = 1.0f;
    node.m[10] = 1.0f;
    node.m[5] = 1.0f;
    node.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(owner->field_0x228), &g_unk_7101649fd8, &node, 0)) {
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
        if (ref.handle && ref.handle->target) {
            if (UnkBombMovement_l584ab8* movement = Launch(self->owner, self->bombs, ref, &pos)) {
                movement->field_0x7c = 1.0f;
                movement->field_0x504 = self->data->field_0xf4;
                movement->first = true;
            }
        }
        return;
    }

    s32 r = rand();
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    UnkGoliathXAI_l584ab8* goliath = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100587ee4())
                                         ? reinterpret_cast<UnkGoliathXAI_l584ab8*>(ai)
                                         : nullptr;
    UnkAIReach reach = fn_7100977b90(fn_7100d7c990(self->owner)->field_0x1f8);
    (void)reach;
    if (!goliath)
        return;

    f32 chance = (f32)((r & 0x7fff) * (1.0 / 32767.0));
    UnkGoliathArea_l584ab8* area = &goliath->area;
    f32 start_x = self->owner->field_0x44;
    f32 z = self->owner->field_0x64;
    start_x = start_x + fn_710002614c(TransformOf(self->owner)).m[2] * -350.0f;
    f32 start_y = area->min_y + 100.0f;
    f32 max_x = area->max_x;
    f32 end_y = area->max_y + -150.0f;
    // Facing right the line ends at the arena's left side, else at its right side.
    f32 end_x = fn_710002614c(TransformOf(self->owner)).m[2] > 0.0f ? area->min_x + 150.0f : max_x + -150.0f;
    bool both_sides = chance < 0.5f;
    f32 count = both_sides ? 2.0f : 4.0f;
    f32 step_x = (end_x - start_x) / (count + -1.0f);
    f32 step_y = (end_y - start_y) / (count + -1.0f);

    bool first = true;
    if (!both_sides) {
        for (s32 i = 0; i < count; ++i) {
            f32 x = start_x + step_x * i;
            f32 y = start_y + step_y * i;
            UnkBombRef_l584ab8 ref(Spawn(g_unk_71726a0220, TextOf(g_unk_71726e55b0), &g_unk_71726e55b0,
                                         UnkSpawnFlags_le0014c(g_unk_7172a0ba48)));
            if (!ref.handle || !ref.handle->target)
                continue;
            if (UnkBombMovement_l584ab8* movement = Launch(self->owner, self->bombs, ref, &pos)) {
                movement->target_z = z;
                movement->field_0x504 = 1;
                movement->target_x = x;
                movement->target_y = y;
                movement->field_0x7c = 0.0f;
                movement->first = first;
                first = false;
            }
        }
    } else {
        // One bomb from each side a step, towards the middle.
        for (s32 i = 0; i < count; ++i) {
            f32 left_x = start_x + step_x * i;
            f32 right_x = end_x - step_x * i;
            f32 y = start_y + step_y * i;
            UnkBombRef_l584ab8 ref(Spawn(g_unk_71726a0220, TextOf(g_unk_71726e55b0), &g_unk_71726e55b0,
                                         UnkSpawnFlags_le0014c(g_unk_7172a0ba48)));
            if (ref.handle && ref.handle->target) {
                if (UnkBombMovement_l584ab8* movement = Launch(self->owner, self->bombs, ref, &pos)) {
                    movement->field_0x504 = 1;
                    movement->target_z = z;
                    movement->target_x = left_x;
                    movement->target_y = y;
                    movement->field_0x7c = 0.0f;
                    movement->first = first;
                    first = false;
                }
            }
            ref = Spawn(g_unk_71726a0220, TextOf(g_unk_71726e55b0), &g_unk_71726e55b0,
                        UnkSpawnFlags_le0014c(g_unk_7172a0ba48));
            if (ref.handle && ref.handle->target) {
                if (UnkBombMovement_l584ab8* movement = Launch(self->owner, self->bombs, ref, &pos)) {
                    movement->target_x = right_x;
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
