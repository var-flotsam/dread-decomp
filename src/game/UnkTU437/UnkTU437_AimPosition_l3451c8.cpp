// Unit 437 (aim component): gives the point to aim at from the first central unit of kind 5 (its source's
// position, taking the source when it is due) or kind 6 (its target's position, or where the target's
// movement aims, pushed 90 units when the segment from the owner is blocked).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkAimFilterSelf_ovb0198u {
    void** target;
};
bool fn_71003523bc(UnkAimFilterSelf_ovb0198u* self, const CVector3D* a, const CVector3D* b);

struct UnkUnit1444_o0309;
struct UnkUnit1444_ovb0177;
base::math::Vector3 fn_71009737e8(UnkUnit1444_ovb0177* self);

struct UnkAimMovement_l3451c8 {
    u8 pad_0x0[0x17a0];
    u8 field_0x17a0[1];  // the state of mode 4
};

struct UnkAimActor_l3451c8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
    u8 pad_0x78[0x218 - 0x78];
    UnkAimMovement_l3451c8* movement;  // 0x218
    CVector3D Position() const { return CVector3D{transform.m[3], transform.m[7], transform.m[11]}; }
};

struct UnkAimActorRef_l3451c8 {
    u8 pad_0x0[0x10];
    UnkAimActor_l3451c8* actor;
};

struct UnkUnitKind_l3451c8 {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkCentralUnit_l3451c8 {
    u8 pad_0x0[0x40];
    UnkUnitKind_l3451c8* kind;
    u8 pad_0x48[0x500 - 0x48];
    u8 sources[0x28];
    s32 source_state;  // 0x528
    u8 pad_0x52c[4];
    base::CountedRef source;  // 0x530
    u8 pad_0x538[0x6d8 - 0x538];
    UnkAimActorRef_l3451c8* target;  // 0x6d8
};
static_assert(__builtin_offsetof(UnkCentralUnit_l3451c8, source) == 0x530, "layout");
static_assert(__builtin_offsetof(UnkCentralUnit_l3451c8, target) == 0x6d8, "layout");

struct UnkAimCtrl_l3525a4;

// What this function reads of the UnkAimCtrl_l3525a4.
struct UnkAimOwner_l3451c8 {
    u8 pad_0x0[0x30];
    UnkAimActor_l3451c8* actor;
};

static inline void Take_l3451c8(const base::UnkRefPtrMember& ref, base::CountedRef* slot) {
    fn_710031d208(slot, reinterpret_cast<const base::CountedRef*>(&ref));
}

static inline const CVector3D& AsCVector_l3451c8(const Vector3& v) {
    return reinterpret_cast<const CVector3D&>(v);
}

static inline void Store_l3451c8(Vector3* out, const CVector3D& v) {
    *out = reinterpret_cast<const Vector3&>(v);
}

static inline bool Reaches_l3451c8(UnkAimFilterSelf_ovb0198u* filter, const CVector3D& from, const CVector3D& to) {
    return fn_71003523bc(filter, &from, &to);
}

static inline CVector3D Scaled_l3451c8(f32 x, f32 y, f32 z, f32 s) {
    return CVector3D{x * s, y * s, z * s};
}

static inline void Add_l3451c8(CVector3D& point, const CVector3D& offset) {
    point.x = offset.x + point.x;
    point.y = offset.y + point.y;
    point.z = offset.z + point.z;
}

// CLEANUP(steering): goto: the one shared "no point" exit out of the loop and its switch
bool fn_71003451c8(UnkAimCtrl_l3525a4* self_, base::math::Vector3* out) {
    auto* self = reinterpret_cast<UnkAimOwner_l3451c8*>(self_);
    UnkCentralUnitList* list = fn_7100772c98();
    for (UnkCentralUnitEntry** it = list->data; it != list->data + list->count; ++it) {
        if (!*it)
            continue;
        auto* unit = reinterpret_cast<UnkCentralUnit_l3451c8*>((*it)->object);
        if (!unit || !unit->kind)
            continue;
        switch (unit->kind->kind) {
        case 5: {
            if (unit->source_state == 1) {
                Take_l3451c8(fn_7100353be8(unit->sources), &unit->source);
                unit->source_state = 2;
            }
            UnkAimActorRef_l3451c8* source = reinterpret_cast<UnkAimActorRef_l3451c8*>(unit->source.ptr);
            // Each `goto none` is the one shared exit: returning in place duplicates the epilogue.
            if (!source || !source->actor)
                goto none;
            Store_l3451c8(out, source->actor->Position());
            return true;
        }
        case 6: {
            UnkAimActor_l3451c8* target = unit->target ? unit->target->actor : nullptr;
            if (!target)
                goto none;
            UnkAimMovement_l3451c8* movement = target->movement;
            if (!movement)
                goto none;
            UnkAimFilterSelf_ovb0198u filter = {reinterpret_cast<void**>(&target)};
            CVector3D aim = target->Position();
            u32 mode = fn_71010cc3a4(movement);
            u8* state = movement->field_0x17a0;
            if (mode == 4)
                aim = AsCVector_l3451c8(fn_7100973658(reinterpret_cast<UnkUnit1444_o0309*>(fn_71010cc3a4(movement) == 4 ? state : nullptr)));
            if (!Reaches_l3451c8(&filter, self->actor->Position(), aim)) {
                if (mode == 4) {
                    Vector3 dir = fn_71009737e8(reinterpret_cast<UnkUnit1444_ovb0177*>(fn_71010cc3a4(movement) == 4 ? state : nullptr));
                    Add_l3451c8(aim, Scaled_l3451c8(dir.x, dir.y, dir.z, 90.0f));
                } else {
                    const base::math::Matrix44& m = fn_710002614c(&self->actor->transform);
                    Add_l3451c8(aim, Scaled_l3451c8(m.m[1], m.m[5], m.m[9], 90.0f));
                }
                if (!Reaches_l3451c8(&filter, self->actor->Position(), aim))
                    goto none;
            }
            Store_l3451c8(out, aim);
            return true;
        }
        }
    }
none:  // No unit gives a point, or the first that could has nothing to aim at or cannot be reached.
    return false;
}
