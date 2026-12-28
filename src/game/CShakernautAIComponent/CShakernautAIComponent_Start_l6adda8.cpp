// CShakernautAIComponent unit (tools/tu_map.py unit 1047): the start. After the base's start it resets the two
// repeated actions to the tuning's interval, gives both slot arrays the tuning's count with every slot idle, takes
// the facing from the owner's matrix and notes where the movement stands.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/CShakernautAIComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

// One slot: a timer (below zero when idle) and a counted object released with the slot.
struct UnkShakernautSlot_l6adda8 {
    f32 timer;
    u32 field_0x4;
    u64 field_0x8;
    u64 field_0x10;
    base::RefCounted* object;  // 0x18

    UnkShakernautSlot_l6adda8() : field_0x8(0), field_0x10(0), object(nullptr) {
        timer = -1.0f;
        field_0x4 = 0;
    }
    ~UnkShakernautSlot_l6adda8() {
        if (base::RefCounted* p = object) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
static_assert(sizeof(UnkShakernautSlot_l6adda8) == 0x20, "layout");

using UnkShakernautSlots_l6adda8 = base::global::CRntVector<UnkShakernautSlot_l6adda8>;

// Grows the array's storage to hold n slots.
struct UnkVector_71006b2318;
void fn_71006b2318(UnkVector_71006b2318* self, u32 capacity);

struct UnkShakernautTuning_l6adda8 {
    u8 pad_0x0[0xf0];
    u32 count;     // 0xf0
    f32 interval;  // 0xf4
};

struct UnkShakernautOwner_l6adda8 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x240 - 0x1f8];
    ReflectedObject* ai;  // 0x240
};

// The enemy movement's path state (+0x8e8): its position.
struct UnkPathState_l6adda8 {
    u8 pad_0x0[0x8c];
    CVector2D pos;  // 0x8c
};

struct UnkShakernautMovement_l6adda8 {
    u8 pad_0x0[0x8e8];
    UnkPathState_l6adda8 path;  // 0x8e8
};

struct UnkShakernautAI_l6adda8 {
    u8 pad_0x0[0x30];
    UnkShakernautOwner_l6adda8* owner;  // 0x30
    u8 pad_0x38[0x146f0 - 0x38];
    UnkShakernautTuning_l6adda8* tuning;  // 0x146f0
    u8 pad_0x146f8[0x1480c - 0x146f8];
    f32 timer;                           // 0x1480c
    f32 facing[2];                       // 0x14810
    UnkShakernautSlots_l6adda8 slots_a;  // 0x14818
    UnkShakernautSlots_l6adda8 slots_b;  // 0x14840
    bool active[2];                      // 0x14868
    u32 done[2];                         // 0x1486c
    f32 elapsed[2];                      // 0x14874
    CVector2D pos_a;                     // 0x1487c
    CVector2D pos_b;                     // 0x14884
    u8 pad_0x1488c[0x148a0 - 0x1488c];
    u32 field_0x148a0;
};
static_assert(__builtin_offsetof(UnkShakernautAI_l6adda8, slots_a) == 0x14818, "layout");
static_assert(__builtin_offsetof(UnkShakernautAI_l6adda8, field_0x148a0) == 0x148a0, "layout");

struct UnkShakernautAIComponent_A3_b75;
void fn_71006ad858(UnkShakernautAIComponent_A3_b75* self);

// Gives the array n slots: new ones are idle, dropped ones release their object.
static inline void ResizeSlots(UnkShakernautSlots_l6adda8* slots, u32 n) {
    if (slots->count < n) {
        fn_71006b2318(reinterpret_cast<UnkVector_71006b2318*>(slots), n);
        for (u32 i = slots->count; i < n; ++i)
            new (&slots->data[i]) UnkShakernautSlot_l6adda8();
        slots->count = n;
    } else if (slots->count > n) {
        slots->Truncate(n);
    }
}

// The object as this component (its class getter's result is the class itself), else null.
static inline UnkShakernautAI_l6adda8* AsShakernaut(ReflectedObject* object) {
    const CClass* cls = object->refl_GetDynamicClass();
    fn_71006ad0a4();
    return fn_710009d50c(cls, &g_unk_7172706520) ? reinterpret_cast<UnkShakernautAI_l6adda8*>(object) : nullptr;
}

void fn_71006adda8(UnkShakernautAI_l6adda8* self) {
    fn_7100369650(reinterpret_cast<char*>(self));
    UnkShakernautTuning_l6adda8* tuning = AsShakernaut(self->owner->ai)->tuning;

    self->active[0] = false;
    self->active[1] = false;
    self->timer = 0.0f;
    self->done[0] = 0;
    self->field_0x148a0 = 0;
    self->elapsed[0] = tuning->interval;
    self->done[1] = 0;
    self->elapsed[1] = tuning->interval;

    ResizeSlots(&self->slots_a, tuning->count);
    ResizeSlots(&self->slots_b, tuning->count);
    for (UnkShakernautSlot_l6adda8& slot : self->slots_a)
        slot.timer = -1.0f;
    for (UnkShakernautSlot_l6adda8& slot : self->slots_b)
        slot.timer = -1.0f;

    const base::math::Matrix44& m = self->owner->xform.GetMatrix();
    Vector3 forward(m.m[2], m.m[6], m.m[10]);
    fn_710007b444(self->facing, reinterpret_cast<const UnkVec3*>(&forward));
    fn_71006ad858(reinterpret_cast<UnkShakernautAIComponent_A3_b75*>(self));

    ReflectedObject* movement = self->owner->movement;
    if (movement && !fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()))
        movement = nullptr;
    UnkPathState_l6adda8* path =
        fn_71010cc3a4(movement) == 1 ? &reinterpret_cast<UnkShakernautMovement_l6adda8*>(movement)->path : nullptr;
    self->pos_a.x = path->pos.x;
    self->pos_a.y = path->pos.y;
    self->pos_b.x = path->pos.x;
    self->pos_b.y = path->pos.y;
}
