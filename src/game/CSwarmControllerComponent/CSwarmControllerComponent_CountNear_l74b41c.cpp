// CSwarmControllerComponent's unit: counts the live members of the active groups that lie within a
// distance of a point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU1159.h"
#include "game/UnkVec3Result.h"
#include "types.h"

struct UnkGroup_l74b41c {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x93];
    UnkUnit2560Element** members;  // 0xb8
    u32 count;                      // 0xc0
    u8 pad_0xc4[0x84];
};
static_assert(sizeof(UnkGroup_l74b41c) == 0x148, "layout");

struct UnkGroups_l74b41c {
    u8 pad_0x0[0x50];
    UnkGroup_l74b41c* groups;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110

    // Whether there is a group i.
    bool Has(s64 i) const { return i < count && groups; }
};

struct UnkGroupsOwner_l74b41c {
    u8 pad_0x0[0x10];
    UnkGroups_l74b41c* groups;  // 0x10
};

struct UnkSwarmCount_l74b41c {
    u8 pad_0x0[0xe8];
    UnkGroupsOwner_l74b41c* def;  // 0xe8
};

// The squared distance along one axis.
static inline f32 SquaredStep(f32 from, f32 to) {
    f32 step = to - from;
    return step * step;
}

// The squared distance from a member to a point.
static inline f32 MemberDistSq(UnkUnit2560Element* member, const base::math::CVector3D* point) {
    UnkVec3Result position = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
    return SquaredStep(position.x, point->x) + SquaredStep(position.y, point->y) +
           SquaredStep(position.z, point->z);
}

struct UnkSwarmController_A3_b72;

u32 fn_710074b41c(UnkSwarmController_A3_b72* controller, const base::math::CVector3D* point, f32 radius) {
    auto* self = reinterpret_cast<UnkSwarmCount_l74b41c*>(controller);
    f32 distance_sq = radius * radius;
    u32 total = 0;
    for (s32 i = 0; i < self->def->groups->count; ++i) {
        UnkGroups_l74b41c* groups = self->def->groups;
        if (groups->Has(i) && groups->groups[i].active) {
            UnkGroup_l74b41c* group = &groups->groups[i];
            for (u64 j = 0; j < group->count; ++j) {
                UnkUnit2560Element* member = group->members[j];
                if (member && fn_7100744e1c(member) && MemberDistSq(member, point) < distance_sq)
                    ++total;
            }
        }
    }
    return total;
}
