// CEmmyAIComponent unit (UnkTU811): reads the E.M.M.I.'s state id from the blackboard, maps it to a
// state number and, when that changed, restarts the state timer and tells the component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game/behaviortree/CEmmyPatrolAction.h"
#include "game/behaviortree/CEmmyPatrolSearchingAction.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

using base::global::CStrId;

struct UnkAnimInfo_l54b5f4 {
    u8 pad_0x0[0x1c0];
    f32 duration;
};

struct UnkAnimSource_l54b5f4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual UnkAnimInfo_l54b5f4* GetInfo();
};

struct UnkStateTrack_l54b5f4 {
    UnkAnimSource_l54b5f4* source;  // 0x0
    u8 pad_0x8[0x1c - 0x8];
    u32 state;     // 0x1c
    u32 previous;  // 0x20
    f32 time;      // 0x24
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
    void (*OnStateChanged)(UnkEmmyAI_l54b5f4* self, u32 previous, u32 state);
};

struct UnkEmmyAI_l54b5f4 {
    UnkEmmyAIVtbl_l54b5f4* vtbl;
    u8 pad_0x8[0x1260 - 0x8];
    CBlackboard blackboard;  // 0x1260
    u8 pad_after_blackboard[0x149b0 - 0x1260 - sizeof(CBlackboard)];
    UnkStateTimes_l54b5f4 times;  // 0x149b0
    u8 pad_after_times[0x29ee0 - 0x149b0 - sizeof(UnkStateTimes_l54b5f4)];
    UnkStateTrack_l54b5f4 track;  // 0x29ee0
};

static inline const CStrId& Id(const char* storage) { return *reinterpret_cast<const CStrId*>(storage); }

void fn_710054b5f4(UnkEmmyAI_l54b5f4* self, f32 dt) {
    const u32 previous = self->track.state;
    CStrId name;
    UnkStateTrack_l54b5f4& track = self->track;
    if (CBlackboard::CSection* section = fn_7101047270(&self->blackboard, GameManagerIdTable().field_0x1b58))
        fn_710051d464(section, g_unk_71726e20a8, &name);

    if (name.data == Id(g_unk_71726df1a0).data)
        track.state = 2;
    else if (name.data == Id(g_unk_71726ded60).data)
        track.state = 1;
    else if (name.data == Id(g_unk_71726debd0).data)
        track.state = 3;
    else if (name.data == Id(g_unk_71726df038).data)
        track.state = 4;
    else if (name.data == g_empty_str_id.data)
        track.state = 0;

    if (track.state == previous) {
        track.time += dt;
        return;
    }

    track.previous = previous;
    track.time = 0.0f;
    track.field_0x28 = 0;
    if ((previous == 4 || previous == 1) && track.state == 2) {
        UnkStateTimes_l54b5f4& times = self->times;
        track.field_0x30 = 0;
        track.field_0x28 = 1;
        const f32 start = previous == 1 ? times.field_0x0 : times.field_0x70;
        times.field_0x114 = true;
        times.field_0x118 = start;
        track.field_0x2c = times.field_0xe0 - start;
        track.field_0x2c /= track.source->GetInfo()->duration;
    }
    fn_7100540dd0(reinterpret_cast<char*>(self));
    self->vtbl->OnStateChanged(self, track.previous, track.state);
}
