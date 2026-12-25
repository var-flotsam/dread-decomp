// CAttackPreset (unit 446): the preset's value for a target, picked by the range band the team manager's
// distance falls in and by the request's flag; zero without a target or ranges.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

struct UnkTeamList_011a76ec;
f32 CTeamManager_FindMemberValue(const UnkTeamList_011a76ec* self, const void* target);

struct UnkPresetRanges_l3668e8 {
    u8 pad_0x0[0xbc];
    f32 near_distance;  // 0xbc
    f32 far_distance;   // 0xc0
};

struct UnkPresetAI_l3668e8 {
    u8 pad_0x0[0x1610];
    UnkPresetRanges_l3668e8* ranges;  // 0x1610
};

struct UnkPresetActor_l3668e8 {
    u8 pad_0x0[0x240];
    UnkPresetAI_l3668e8* ai;  // 0x240
};

struct UnkPresetTargetRef_l3668e8 {
    u8 pad_0x0[0x10];
    UnkPresetActor_l3668e8* actor;  // 0x10
};

struct UnkPresetRequest_l3668e8 {
    UnkPresetTargetRef_l3668e8* target;
    u8 pad_0x8[0x10];
    bool alt;  // 0x18
};

struct UnkAttackPreset_l3668e8 {
    u8 pad_0x0[0x2c];
    f32 near_value;      // 0x2c
    f32 mid_value;       // 0x30
    f32 far_value;       // 0x34
    f32 alt_near_value;  // 0x38
    f32 alt_mid_value;   // 0x3c
    f32 alt_far_value;   // 0x40
};

enum UnkRange_l3668e8 {
    UnkRange_l3668e8_None,
    UnkRange_l3668e8_Near,
    UnkRange_l3668e8_Mid,
    UnkRange_l3668e8_Far,
};

inline char* TeamManager_l3668e8() {
    char* instance = g_unk_71726b2398;
    if (!instance) {
        instance = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(instance);
        g_unk_71726b2398 = instance;
    }
    return instance;
}

f32 fn_71003668e8(const UnkAttackPreset_l3668e8* self, const UnkPresetRequest_l3668e8* request) {
    if (!request->target)
        return 0.0f;
    UnkPresetActor_l3668e8* actor = request->target->actor;
    if (!actor || !actor->ai)
        return 0.0f;
    const UnkPresetRanges_l3668e8* ranges = actor->ai->ranges;
    if (!ranges)
        return 0.0f;
    f32 distance = CTeamManager_FindMemberValue(
        reinterpret_cast<const UnkTeamList_011a76ec*>(TeamManager_l3668e8()), actor);
    // Which of the ranges the distance falls in; one with no distance set (0) is left out.
    UnkRange_l3668e8 range = UnkRange_l3668e8_None;
    const bool has_near = ranges->near_distance > 0.0f;
    if (distance <= ranges->near_distance && has_near) {
        range = UnkRange_l3668e8_Near;
    } else {
        const bool has_far = ranges->far_distance > 0.0f;
        if (distance >= ranges->far_distance && has_far)
            range = UnkRange_l3668e8_Far;
        else if (has_near || has_far)
            range = UnkRange_l3668e8_Mid;
    }
    if (range == UnkRange_l3668e8_None)
        return 0.0f;
    if (request->alt) {
        switch (range) {
        case UnkRange_l3668e8_Near:
            return self->alt_near_value;
        case UnkRange_l3668e8_Mid:
            return self->alt_mid_value;
        case UnkRange_l3668e8_Far:
            return self->alt_far_value;
        default:
            return 0.0f;
        }
    }
    switch (range) {
    case UnkRange_l3668e8_Near:
        return self->near_value;
    case UnkRange_l3668e8_Mid:
        return self->mid_value;
    case UnkRange_l3668e8_Far:
        return self->far_value;
    default:
        return 0.0f;
    }
}
