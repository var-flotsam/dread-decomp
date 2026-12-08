// UnkTU1387: places a node at an offset from an actor (or from one of its model's named nodes),
// turned by the actor's rotation with the scale taken out. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU290.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3_b42.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Vector3 fn_71008e6254(const base::math::Vector3* v, s32 kind);
UnkVec3_b42 fn_71008e62b8(const UnkVec3_b42* value, s32 mode);
base::math::Matrix44 fn_7100076e30(const base::math::Matrix44& src);
base::math::Matrix44 fn_7100078e54(f32 a, f32 b, f32 c);

struct UnkFollowSource {
    u8 pad_0x0[0x4];
    s32 kind;                       // 0x4
    u8 pad_0x8[0x8];
    base::global::CStrId node_name;  // 0x10
};

struct UnkFollowActor {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x194];
    UnkEntity* field_0x228;
};
static_assert(__builtin_offsetof(UnkFollowActor, field_0x228) == 0x228, "UnkFollowActor layout");

struct UnkFollowTarget {
    u8 pad_0x0[0x20];
    u8 node_0x20[0x10];
};

struct UnkFollow {
    u8 pad_0x0[0x8];
    UnkFollowSource* source;      // 0x8
    UnkFollowActor* actor;        // 0x10
    u8 pad_0x18[0x4];
    base::math::Vector3 offset;   // 0x1c
    u8 pad_0x28[0xf8];
    UnkFollowTarget* target;      // 0x120
};
static_assert(__builtin_offsetof(UnkFollow, target) == 0x120, "UnkFollow layout");

// The actor's position, as the kind places it.
inline base::math::Vector3 FollowPosition(UnkFollowActor* actor, s32 kind) {
    base::math::Vector3 translation = actor->transform.GetTranslation();
    return fn_71008e6254(&translation, kind);
}

// The actor's rotation angles with its scale taken out, as the kind places them.
inline UnkVec3_b42 FollowRotation(UnkFollowActor* actor, s32 kind) {
    const base::math::Matrix44& world = actor->transform.GetMatrix();
    base::math::Matrix44 rot;
    rot.m[0] = world.m[0];
    rot.m[1] = world.m[1];
    rot.m[2] = world.m[2];
    rot.m[3] = 0.0f;
    rot.m[4] = world.m[4];
    rot.m[5] = world.m[5];
    rot.m[6] = world.m[6];
    rot.m[7] = 0.0f;
    rot.m[8] = world.m[8];
    rot.m[9] = world.m[9];
    rot.m[10] = world.m[10];
    rot.m[11] = 0.0f;
    rot.m[12] = world.m[12];
    rot.m[13] = world.m[13];
    rot.m[14] = world.m[14];
    rot.m[15] = world.m[15];

    // The inverse of the actor's scale, per axis (a zero factor stays 1).
    const base::math::Vector3& scale = actor->transform.scale;
    f32 sx = scale.x == 0.0f ? 1.0f : 1.0f / scale.x;
    f32 sy = scale.y == 0.0f ? 1.0f : 1.0f / scale.y;
    f32 sz = scale.z == 0.0f ? 1.0f : 1.0f / scale.z;
    base::math::Matrix44 unscaled = fn_71000127c8(fn_7100079138(sx, sy, sz), rot);
    base::math::Vector3 angles = fn_7100076acc(reinterpret_cast<const Transform*>(&unscaled));
    return fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
}

void fn_71008e99ac(UnkFollow* self) {
    if (!self->source || !self->actor)
        return;

    base::math::Vector3 offset = self->offset;
    s32 kind = self->source->kind;
    base::math::Vector3 position = FollowPosition(self->actor, kind);
    UnkVec3_b42 rotation = FollowRotation(self->actor, kind);

    // Follow the model's node of that name instead, when there is one.
    base::global::StringPoolEntry* name = self->source->node_name.data;
    if (name != &g_string_pool->empty) {
        UnkEntity* entity = self->actor->field_0x228;
        if (entity) {
            base::math::Matrix44 pose;
            bool found;
            {
                u64 key = name->Key();
                found = fn_71011735e8(entity, &key, &pose, 0);
            }
            if (found) {
                base::math::Vector3 scale = fn_7100076cec(reinterpret_cast<Transform*>(&pose));
                if (scale.x != 0.0f && scale.y != 0.0f && scale.z != 0.0f)
                    fn_71000774fc(reinterpret_cast<Transform*>(&pose));
                {
                    base::math::Vector3 translation(pose.m[3], pose.m[7], pose.m[11]);
                    position = fn_71008e6254(&translation, kind);
                }
                base::math::Vector3 angles;
                {
                    base::math::Matrix44 unscaled = fn_7100076e30(pose);
                    angles = fn_7100076acc(reinterpret_cast<const Transform*>(&unscaled));
                }
                rotation = fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
            }
        }
    }

    UnkFollowTarget* target = self->target;
    base::math::Matrix44 turn = fn_7100078e54(rotation.x, rotation.y, rotation.z);
    base::math::Vector3 turned =
        TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn), &offset);
    base::math::Vector3 result(position.x + turned.x, position.y + turned.y, position.z + turned.z);
    fn_710020ca64(reinterpret_cast<UnkMatrixNode*>(target->node_0x20), &result);
}
