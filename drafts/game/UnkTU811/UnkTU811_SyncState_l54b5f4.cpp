// CEmmyAIComponent unit (UnkTU811): reads the emmy's current state name from the blackboard, maps it
// to a state number and, if it differs from the requested one, restarts the state timer and tells the
// component about the change. Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game/behaviortree/CEmmyPatrolAction.h"
#include "game/behaviortree/CEmmyPatrolSearchingAction.h"
#include "types.h"

using base::global::CStrId;

extern char g_unk_71726df1a0[];

struct UnkStateInfo_l54b5f4 {
    u8 pad_0x0[0x1c0];
    f32 duration;
};

struct UnkStateSourceVtbl_l54b5f4;
struct UnkStateSource_l54b5f4 {
    UnkStateSourceVtbl_l54b5f4* vtbl;
};
struct UnkStateSourceVtbl_l54b5f4 {
    void* pad_0x0[0xd8 / 8];
    UnkStateInfo_l54b5f4* (*GetInfo)(UnkStateSource_l54b5f4* self);
};

struct UnkStateTrack_l54b5f4 {
    UnkStateSource_l54b5f4* source;  // 0x0
    u8 pad_0x8[0x1c - 0x8];
    u32 state;      // 0x1c
    u32 requested;  // 0x20
    f32 time;       // 0x24
    u32 field_0x28;
    f32 field_0x2c;
    u32 field_0x30;
};

struct UnkStateTimes_l54b5f4 {
    f32 field_0x0;
    u8 pad_0x4[0x70 - 0x4];
    f32 field_0x70;
    u8 pad_0x74[0xe0 - 0x74];
    f32 field_0xe0;
    u8 pad_0xe4[0x114 - 0xe4];
    bool field_0x114;
    f32 field_0x118;
};

struct UnkEmmyAI_l54b5f4;
struct UnkEmmyAIVtbl_l54b5f4 {
    void* pad_0x0[0x7f8 / 8];
    void (*OnStateChanged)(UnkEmmyAI_l54b5f4* self, u32 requested, u32 state);
};

struct UnkEmmyAI_l54b5f4 {
    UnkEmmyAIVtbl_l54b5f4* vtbl;
    u8 pad_0x8[0x1260 - 0x8];
    CBlackboard blackboard;  // 0x1260
};

static UnkStateTrack_l54b5f4& Track(UnkEmmyAI_l54b5f4* self) {
    return *reinterpret_cast<UnkStateTrack_l54b5f4*>(reinterpret_cast<char*>(self) + 0x29ee0);
}
static UnkStateTimes_l54b5f4& Times(UnkEmmyAI_l54b5f4* self) {
    return *reinterpret_cast<UnkStateTimes_l54b5f4*>(reinterpret_cast<char*>(self) + 0x149b0);
}

inline const CStrId& StateKey_l54b5f4() {
    static UnkGameManagerIdTable s_table asm("g_unk_7101d552d0");
    return s_table.field_0x1b58;
}

static inline const CStrId& Id(char* g) { return *reinterpret_cast<const CStrId*>(g); }

void fn_710054b5f4(UnkEmmyAI_l54b5f4* self, f32 dt) {
    u32 requested = *reinterpret_cast<u32*>(reinterpret_cast<char*>(self) + 0x29efc);
    CStrId name;
    UnkStateTrack_l54b5f4& track = Track(self);
    CBlackboard::CSection* section = fn_7101047270(&self->blackboard, StateKey_l54b5f4());
    if (section)
        fn_710051d464(section, g_unk_71726e20a8, &name);

    if (name == Id(g_unk_71726df1a0))
        track.state = 2;
    else if (name == Id(g_unk_71726ded60))
        track.state = 1;
    else if (name == Id(g_unk_71726debd0))
        track.state = 3;
    else if (name == Id(g_unk_71726df038))
        track.state = 4;
    else if (name == g_empty_str_id)
        track.state = 0;

    u32 state = track.state;
    if (state == requested) {
        track.time += dt;
        return;
    }

    track.requested = requested;
    track.time = 0.0f;
    track.field_0x28 = 0;
    switch (requested) {
    case 1:
    case 4:
        if (state != 2)
            break;
    {
        UnkStateTimes_l54b5f4& times = Times(self);
        track.field_0x30 = 0;
        track.field_0x28 = 1;
        const f32& start = requested == 1 ? times.field_0x0 : times.field_0x70;
        times.field_0x114 = true;
        times.field_0x118 = start;
        track.field_0x2c = times.field_0xe0 - start;
        track.field_0x2c = track.field_0x2c / track.source->vtbl->GetInfo(track.source)->duration;
    }
        break;
    default:
        break;
    }
    fn_7100540dd0(reinterpret_cast<char*>(self));
    self->vtbl->OnStateChanged(self, track.requested, track.state);
}
