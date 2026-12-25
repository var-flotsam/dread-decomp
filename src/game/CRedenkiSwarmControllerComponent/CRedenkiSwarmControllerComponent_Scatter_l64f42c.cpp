// CRedenkiSwarmControllerComponent's unit (977): scatters a group's members around the point the tuned distance
// back along the swarm's path from the group, giving each a random distance, phase and height and turning it
// away from the way walked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CSwarmControllerComponent.h"
#include "game/GetPositionPlusParentTranslationAndOffset.h"
#include "game/StartColorFadeFromToOverTime.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkDaivoFade_b0012;
struct UnkFadeGroup_b0012;
struct UnkFlockingSwarm_l7397a0;
struct UnkSwarmGroup_l7397a0;
struct UnkSwarmMember_l73f888;
void fn_71007397a0(UnkFlockingSwarm_l7397a0* self, UnkSwarmGroup_l7397a0* group);

// A node of the swarm's path: its area and its index in it.
struct UnkPathKey_l64f42c {
    u32 area;
    u32 index;
};

struct UnkPathNode_l64f42c {
    void** vtable;
    u8 pad_0x8[0x14 - 0x8];
    f32 value;  // 0x14

    const CVector3D* Pos() {
        return reinterpret_cast<const CVector3D* (*)(UnkPathNode_l64f42c*)>(vtable[0x18 / 8])(this);
    }
};

struct UnkScatterMember_l64f42c {
    u8 pad_0x0[0x2c];
    Vector3 position;  // 0x2c
    u8 pad_0x38[0x44 - 0x38];
    f32 radius;  // 0x44: as a fraction of the group's
    f32 phase;   // 0x48
    u8 pad_0x4c[0x6c - 0x4c];
    u32 field_0x6c;
    u32 field_0x70;
    u8 pad_0x74[0x168 - 0x74];
    f32 heading;  // 0x168: as the two bytes below
    u8 pad_0x16c[4];
    u8 field_0x170;  // the angle the member faces, in 1/256 turns
    u8 field_0x171;
};

struct UnkScatterGroup_l64f42c {
    u8 pad_0x0[0x40];
    f32 radius;  // 0x40
    u8 pad_0x44[4];
    UnkPathKey_l64f42c node;      // 0x48
    UnkPathKey_l64f42c nextNode;  // 0x50
    u8 pad_0x58[0x64 - 0x58];
    f32 distance;  // 0x64: to the next node
    u8 pad_0x68[0x88 - 0x68];
    CVector3D way;  // 0x88: to the next node
    u8 pad_0x94[0xb8 - 0x94];
    UnkScatterMember_l64f42c** members;  // 0xb8
    u32 memberCount;                     // 0xc0

    UnkScatterMember_l64f42c* At(u64 i) { return i < memberCount ? members[i] : nullptr; }
};

struct UnkScatterTuning_l64f42c {
    u8 pad_0x0[0x468];
    u32 field_0x468;
    f32 spread;  // 0x46c
};

struct UnkScatterSwarm_l64f42c {
    u8 pad_0x0[0x560];
    UnkScatterTuning_l64f42c* tuning;  // 0x560
};

static inline UnkPathNode_l64f42c* Node_l64f42c(UnkScatterSwarm_l64f42c* self, UnkPathKey_l64f42c& key) {
    return reinterpret_cast<UnkPathNode_l64f42c*>(fn_7100749e44(reinterpret_cast<UnkFlockingSwarm_l73f888*>(self),
                                                                reinterpret_cast<UnkSwarmNodeKey_l73f888*>(&key)));
}

static inline void SetValue_l64f42c(UnkScatterGroup_l64f42c* group, f32 value) {
    fn_7100745f10(reinterpret_cast<UnkSwarmMember_l73f888*>(group), value);
}

static inline f32 Random01_l64f42c() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }
static inline f32 RandomRange_l64f42c(f32 min, f32 max) { return (max - min) * Random01_l64f42c() + min; }

// The angle between v and the x axis.
inline f32 AngleToXAxis_l64f42c(const CVector3D& v) {
    CVector3D way = base::math::Normalized(v);
    CVector3D axis = base::math::Normalized(CVector3D{1.0f, 0.0f, 0.0f});
    f32 cosine = base::math::Dot(way, axis);
    cosine = !(cosine >= 1.0f) ? cosine : 1.0f;
    cosine = !(cosine < -1.0f) ? cosine : -1.0f;
    return acosf(cosine);
}

inline bool Near_l64f42c(const CVector3D& a, const CVector3D& b) {
    return a.x - 0.001f <= b.x && a.x + 0.001f >= b.x && a.y - 0.001f <= b.y && a.y + 0.001f >= b.y &&
           a.z - 0.001f <= b.z && a.z + 0.001f >= b.z;
}

inline CVector3D Divided_l64f42c(const CVector3D& v, f32 s) {
    return CVector3D{v.x / s, v.y / s, v.z / s};
}

// The point `distance` back from `at` along `way`.
inline CVector3D StepBack_l64f42c(const CVector3D& at, CVector3D way, f32 distance) {
    return at - way * distance;
}

// Between b (at 0) and a (at 1), kept to them outside.
inline f32 Blend_l64f42c(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return a;
    if (t < 0.0f)
        return b;
    const f32 rest = 1.0f - t;
    return t * a + rest * b;
}

void fn_710064f42c(UnkDaivoFade_b0012* controller, UnkFadeGroup_b0012* fadeGroup) {
    UnkScatterSwarm_l64f42c* self = reinterpret_cast<UnkScatterSwarm_l64f42c*>(controller);
    UnkScatterGroup_l64f42c* group = reinterpret_cast<UnkScatterGroup_l64f42c*>(fadeGroup);
    fn_71007397a0(reinterpret_cast<UnkFlockingSwarm_l7397a0*>(self), reinterpret_cast<UnkSwarmGroup_l7397a0*>(group));

    // Walk the tuned distance back along the path.
    const f32 spread = self->tuning->spread;
    const u32 index = group->node.index;
    CVector3D offset;
    {
        UnkPathKey_l64f42c key = group->nextNode;
        offset = StepBack_l64f42c(*Node_l64f42c(self, key)->Pos(), group->way, group->distance);
    }
    f32 length;
    {
        UnkPathKey_l64f42c key = group->nextNode;
        const CVector3D* to = Node_l64f42c(self, key)->Pos();
        UnkPathKey_l64f42c previous = group->node;
        length = base::math::Distance(*to, *Node_l64f42c(self, previous)->Pos()) - group->distance;
    }
    if (spread <= length) {
        offset = -(group->way * spread);
        UnkPathKey_l64f42c key = group->nextNode;
        const f32 value = Node_l64f42c(self, key)->value;
        key = group->node;
        SetValue_l64f42c(group, Blend_l64f42c(value, Node_l64f42c(self, key)->value, 1.0f - spread / length));
    }
    f32 left = spread - length;
    while (index != 0 && left > 0.0f) {
        UnkPathKey_l64f42c key = {};
        key.index = index;
        const CVector3D from = *Node_l64f42c(self, key)->Pos();
        UnkPathKey_l64f42c previous = key;
        --previous.index;
        const CVector3D to = *Node_l64f42c(self, previous)->Pos();
        const CVector3D segment = to - from;
        const f32 segmentLength = base::math::Length(segment);
        if (left <= segmentLength) {
            const CVector3D point = from + Divided_l64f42c(segment, segmentLength) * left;
            const f32 value = Node_l64f42c(self, key)->value;
            const f32 blended = Blend_l64f42c(value, Node_l64f42c(self, previous)->value, 1.0f - left / segmentLength);
            offset = point - offset;
            SetValue_l64f42c(group, blended);
        }
        left -= segmentLength;
    }
    if (left > 0.0f)
        offset = g_unk_710164779c;

    // Which way the members face.
    const f32 radius = group->radius;
    CVector3D facing = Near_l64f42c(offset, g_unk_710164779c) ? group->way : -offset;
    facing = base::math::Normalized(facing);
    f32 angle = AngleToXAxis_l64f42c(facing);
    if (facing.y < 0.0f)
        angle = 6.2831855f - angle;

    const u8 heading = angle * 256.0f / 6.2831855f;
    const u32 count = group->memberCount;
    if (count == 0)
        return;
    const f32 half = 6.2831855f / ((f32)count * 2.0f);
    f32 start = RandomRange_l64f42c(0.0f, 6.2831855f);
    for (u64 i = 0; i < count; ++i) {
        UnkScatterMember_l64f42c* member = group->At(i);
        const f32 memberAngle = start + RandomRange_l64f42c(-half, half);
        const f32 distance = RandomRange_l64f42c(0.0f, 0.75f);
        member->radius = distance;
        member->phase = RandomRange_l64f42c(0.0f, 6.2831855f);
        Vector3 position(radius * distance, 0.0f, 0.0f);
        position = RotateVec3AboutZ(position, memberAngle);
        position.z = RandomRange_l64f42c(-25.0f, 0.0f);
        position.x = offset.x + position.x;
        position.y = offset.y + position.y;
        position.z = offset.z + position.z;
        member->position = position;
        member->field_0x6c = member->field_0x70 = self->tuning->field_0x468;
        fn_71007456fc(reinterpret_cast<UnkUnit2560Element*>(member), heading);
        start += half * 2.0f;
        member->field_0x170 = member->field_0x171 = heading;
        member->heading = heading;
    }
}
