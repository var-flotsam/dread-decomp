// build-flags: debug-info
// CFingSwarmControllerComponent's unit (tools/tu_map.py unit 821): one group's flocking step. Each live
// member is steered back towards the centre or away from its close neighbours, its speed is capped and it
// moves; the group then gets its centre, its radius and its shape's radius.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU2560.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::CClass;

// As src/game/CDaivoSwarmControllerComponent/CDaivoSwarmControllerComponent_Swarm_ovb0012.cpp defines it.
struct UnkVec3Result {
    f32 x;
    f32 y;
    f32 z;
    UnkVec3Result(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkVec3Result(const UnkVec3Result& o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkFingKey {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkFingBillboard {
    void** vtable;
    u8 pad_0x8[0xc8];
    UnkFingKey* field_0xd0;
};

// One member of a group.
struct UnkFingMember {
    u8 pad_0x0[0x28];
    u32 field_0x28;
    CVector3D position;  // 0x2c
    CVector3D velocity;  // 0x38
    u8 pad_0x44[0x64 - 0x44];
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    u8 pad_0x70[0x180 - 0x70];
    u8 field_0x180;
};

class UnkFingShape {
public:
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
};

struct UnkFingShapeHolder {
    u8 pad_0x0[0x158];
    UnkFingShape* shape;  // 0x158
};

// A group of members (0x148 bytes).
struct UnkFingGroup {
    u8 pad_0x0[0x44];
    f32 radius;  // 0x44
    u8 pad_0x48[0xa0 - 0x48];
    CVector3D centre;  // 0xa0
    u8 pad_0xac[0xb0 - 0xac];
    UnkFingShapeHolder* field_0xb0;
    UnkFingMember** members;  // 0xb8
    u32 memberCount;  // 0xc0
    u8 pad_0xc4[0x148 - 0xc4];
};

struct UnkFingGroupList {
    u8 pad_0x0[0x10];
    UnkFingBillboard* field_0x10;
    u8 pad_0x18[0x50 - 0x18];
    UnkFingGroup* groups;  // 0x50
    u8 pad_0x58[0x110 - 0x58];
    s32 count;  // 0x110

    // The group at `i`, or null past the end.
    UnkFingGroup* At(s32 i) {
        if (i < count && groups != nullptr)
            return &groups[i];
        return nullptr;
    }
};

struct UnkFingData {
    u8 pad_0x0[0x10];
    UnkFingGroupList* groupList;  // 0x10
};

struct UnkFingSwarm {
    u8 pad_0x0[0xe8];
    UnkFingData* data;  // 0xe8
};

struct UnkParent_71007455dc;
struct UnkSphereShape_ovb0135;
struct UnkSwarmMember_l73f888;
void fn_7100745f10(UnkSwarmMember_l73f888* self, f32 radius);
extern u8 g_unk_7101649f58[];

static inline bool IsNear(f32 a, f32 b, f32 epsilon) {
    return a - epsilon <= b && a + epsilon >= b;
}

// Whether `a` is within 0.001 of `b` on every axis.
inline bool IsNearRef_71005796a0(const f32& a, const f32& b, const f32& epsilon) {
    const bool below = a - epsilon <= b;
    const bool above = a + epsilon >= b;
    return below & above;
}

inline bool IsNear_71005796a0(const CVector3D& a, const CVector3D& b) {
    return IsNearRef_71005796a0(a.x, b.x, 0.001f) && IsNearRef_71005796a0(a.y, b.y, 0.001f) &&
           IsNearRef_71005796a0(a.z, b.z, 0.001f);
}

static inline CVector3D Scaled(const CVector3D& v, f32 scale) {
    CVector3D out;
    out.x = v.x * scale;
    out.y = v.y * scale;
    out.z = v.z * scale;
    return out;
}

static inline f32 Sign(f32 value) {
    return (f32)((value > 0.0f) - (value < 0.0f));
}

static inline bool IsAlive(UnkFingMember* member) {
    return fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(member));
}

void fn_71005796a0(UnkFingSwarm* self, s32 index, f32 dt) {
    UnkFingGroupList* list = self->data ? self->data->groupList : nullptr;
    UnkFingGroup* group = list->At(index);
    if (group->memberCount != 0) {
        f32 farthest = 10.0f;
        CVector3D sum;
        sum.z = 0.0f;
        sum.y = 0.0f;
        sum.x = 0.0f;
        u32 alive = 0;
        for (u32 i = 0; i < group->memberCount; i++) {
            UnkFingMember* member = group->members[i];
            if (!member || !IsAlive(member) || member->field_0x28 != 0)
                continue;

            CVector3D position = member->position;
            const f32 distSq = LengthSq(position);
            farthest = distSq > farthest ? distSq : farthest;

            CVector3D push;
            if (distSq > group->radius * group->radius * 0.75f * 0.75f) {
                // Too far out: back towards the centre.
                push = Normalized(position) * -5000.0f;
            } else {
                // Away from the neighbours closer than 50.
                CVector3D away;
                away.z = 0.0f;
                away.y = 0.0f;
                away.x = 0.0f;
                for (u32 j = 0; j < group->memberCount; j++) {
                    UnkFingMember* other = group->members[j];
                    if (!other || !IsAlive(other) || i == j)
                        continue;
                    const CVector3D otherPosition = other->position;
                    if (DistanceSq(position, otherPosition) < 2500.0f) {
                        const CVector3D offset = position - otherPosition;
                        away.x += offset.x;
                        away.y += offset.y;
                        away.z += offset.z;
                    }
                }
                if (IsNear_71005796a0(away, g_unk_710164779c))
                    push = Normalized(position) * -100.0f;
                else
                    push = Normalized(away) * 5000.0f;
            }

            const CVector3D oldVelocity = member->velocity;
            CVector3D velocity = Scaled(push, dt) + oldVelocity;
            if (LengthSq(velocity) > 62500.0f)
                velocity = Normalized(velocity) * 250.0f;

            if (!member->field_0x180 && IsNear(Sign(member->field_0x6c), Sign(velocity.x), 1e-06f)) {
                UnkFingBillboard* obj = self->data->groupList->field_0x10;
                UnkFingBillboard* billboard =
                    obj && fn_710009d50c(reinterpret_cast<const CClass* (*)(UnkFingBillboard*)>(obj->vtable[0])(obj),
                                         fn_710072be34())
                        ? obj
                        : nullptr;
                void* manager = g_unk_71726da048;
                if (!manager) {
                    manager = AllocateObject(0xe0, 0x3f);
                    fn_7100e1bca4(manager);
                    g_unk_71726da048 = manager;
                }
                u64 key = billboard->field_0xd0->field_0x30;
                fn_7100745440(reinterpret_cast<UnkUnit2560Element*>(member), fn_7100e1cb50(manager, &key, g_unk_7101649f58), 0);
                member->field_0x64 = 1.0f;
                member->field_0x180 = 1;
            }

            member->velocity = velocity;
            position = position + velocity * dt;
            member->position = position;
            sum = sum + position;
            alive++;
        }

        if (alive != 0) {
            const f32 count = alive;
            const CVector3D average = {sum.x / count, sum.y / count, sum.z / count};
            f32 spread = 10.0f;
            for (u32 i = 0; i < group->memberCount; i++) {
                UnkFingMember* member = group->members[i];
                if (!IsAlive(member))
                    continue;
                const CVector3D position = member->position;
                const f32 distSq = DistanceSq(position, average);
                spread = spread > distSq ? spread : distSq;
            }

            fn_7100745f10(reinterpret_cast<UnkSwarmMember_l73f888*>(group), sqrtf(farthest));
            const UnkVec3Result centre = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(group));
            group->centre = average + reinterpret_cast<const CVector3D&>(centre);
            UnkFingShape* shape = group->field_0xb0->shape;
            if (shape && shape->vf_0x18() == 2)
                fn_7100d618f8(reinterpret_cast<UnkSphereShape_ovb0135*>(shape), sqrtf(spread));
            return;
        }
    }
    fn_7100745f10(reinterpret_cast<UnkSwarmMember_l73f888*>(group), 10.0f);
}
