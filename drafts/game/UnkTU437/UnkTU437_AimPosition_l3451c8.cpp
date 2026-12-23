// Unit 437 (aim component): gives the point to aim at from the first central unit of kind 5 (its source's
// position, taking the source when it is due) or kind 6 (its target's position, or where the target's
// movement aims, pushed 90 units when the segment from the owner is blocked). Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkAimFilterSelf_ovb0198u {
    void** target;
};
bool fn_71003523bc(UnkAimFilterSelf_ovb0198u* self, const CVector3D* a, const CVector3D* b);

struct UnkAimMoveState_l3451c8;
Vector3 fn_7100973658(UnkAimMoveState_l3451c8* state);
Vector3 fn_71009737e8(UnkAimMoveState_l3451c8* state);

struct UnkAimMovement_l3451c8 {
    u8 pad_0x0[0x17a0];
    u8 field_0x17a0[1];  // the state of mode 4
    UnkAimMoveState_l3451c8* State4() { return reinterpret_cast<UnkAimMoveState_l3451c8*>(field_0x17a0); }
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

struct UnkCentralUnitEntry {
    u8 pad_0x0[0x10];
    UnkCentralUnit_l3451c8* unit;
};

struct UnkAimOwner_l3451c8 {
    u8 pad_0x0[0x30];
    UnkAimActor_l3451c8* actor;
};

static inline void Take(const base::UnkRefPtrMember& ref, base::CountedRef* slot) {
    fn_710031d208(slot, reinterpret_cast<const base::CountedRef*>(&ref));
}

static inline const CVector3D& AsCVector(const Vector3& v) {
    return reinterpret_cast<const CVector3D&>(v);
}

static inline void Store(Vector3* out, const CVector3D& v) {
    *out = reinterpret_cast<const Vector3&>(v);
}

static inline bool Reaches(UnkAimFilterSelf_ovb0198u* filter, const CVector3D& from, const CVector3D& to) {
    return fn_71003523bc(filter, &from, &to);
}

static inline CVector3D Scaled(f32 x, f32 y, f32 z, f32 s) {
    return CVector3D{x * s, y * s, z * s};
}

static inline void Add(CVector3D& point, const CVector3D& offset) {
    point.x = offset.x + point.x;
    point.y = offset.y + point.y;
    point.z = offset.z + point.z;
}

bool fn_71003451c8(UnkAimOwner_l3451c8* self, Vector3* out) {
    UnkCentralUnitList* list = fn_7100772c98();
    for (UnkCentralUnitEntry** it = list->data; it != list->data + list->count; ++it) {
        if (!*it)
            continue;
        UnkCentralUnit_l3451c8* unit = (*it)->unit;
        if (!unit || !unit->kind)
            continue;
        switch (unit->kind->kind) {
        case 5: {
            if (unit->source_state == 1) {
                Take(fn_7100353be8(unit->sources), &unit->source);
                unit->source_state = 2;
            }
            UnkAimActorRef_l3451c8* source = reinterpret_cast<UnkAimActorRef_l3451c8*>(unit->source.ptr);
            if (!source || !source->actor)
                return false;
            Store(out, source->actor->Position());
            return true;
        }
        case 6: {
            UnkAimActor_l3451c8* target = unit->target ? unit->target->actor : nullptr;
            if (!target)
                return false;
            UnkAimMovement_l3451c8* movement = target->movement;
            if (!movement)
                return false;
            UnkAimFilterSelf_ovb0198u filter = {reinterpret_cast<void**>(&target)};
            CVector3D aim = target->Position();
            u32 mode = fn_71010cc3a4(movement);
            UnkAimMoveState_l3451c8* state = movement->State4();
            if (mode == 4)
                aim = AsCVector(fn_7100973658(fn_71010cc3a4(movement) == 4 ? state : nullptr));
            if (!Reaches(&filter, self->actor->Position(), aim)) {
                if (mode == 4) {
                    Vector3 dir = fn_71009737e8(fn_71010cc3a4(movement) == 4 ? state : nullptr);
                    Add(aim, Scaled(dir.x, dir.y, dir.z, 90.0f));
                } else {
                    const base::math::Matrix44& m = fn_710002614c(&self->actor->transform);
                    Add(aim, Scaled(m.m[1], m.m[5], m.m[9], 90.0f));
                }
                if (!Reaches(&filter, self->actor->Position(), aim))
                    return false;
            }
            Store(out, aim);
            return true;
        }
        }
    }
    return false;
}
