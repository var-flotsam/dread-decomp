// Unit 1134 of tools/tu_map.py (the track actions of game/UnkAnimationComponent.h). fn_710070da74 starts a
// track action from an event: it resets the motion or plays the stop mode per the track's flags, takes the
// track's name, drops the player at +0x28 and tells the listener. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkMotionRule.h"
#include "game/UnkTU1141.h"
#include "types.h"

using base::global::CStrId;

struct UnkPlayer_b42;

struct UnkRefObj_l70da74 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
    void Release() {
        if (--ref_count == 0)
            vf_0x10();
    }
};

struct UnkTrackDef_l70da74 {
    u8 pad_0x0[0x14];
    s32 field_0x14;
    u8 pad_0x18[0x1c];
    u32 loop : 1;  // 0x34
    u32 hold : 1;
    CStrId name;  // 0x38
};

struct UnkTrackEntry_l70da74 {
    u8 pad_0x0[0x10];
    UnkTrackDef_l70da74* def;  // 0x10
};

struct UnkTrackEvent_l70da74 {
    UnkTrackEntry_l70da74* entry;
    u32 flags;  // 0x8
    bool flag;  // 0xc
};

struct UnkTrackCall_l70da74 {
    void* action;
    UnkTrackEntry_l70da74* entry;
    bool flag;
};

struct UnkTrackListener_l70da74 {
    virtual void vf_0x0(UnkTrackCall_l70da74* call);
    virtual void vf_0x8(UnkTrackCall_l70da74* call);
};

struct UnkTrackAction_l70da74 {
    void** vtable;
    u64 field_0x8;
    UnkTrackListener_l70da74* listener;  // 0x10
    u64 field_0x18;
    u64 field_0x20;
    UnkRefObj_l70da74* player;  // 0x28
    CStrId name;  // 0x30
    u8 motion[0x70];  // 0x38
    f32 field_0xa8;
};

f32 fn_7100c95f34(UnkPlayer_b42*);
void fn_710070dc8c(UnkTrackAction_l70da74* self, const u32* mode, bool flag);

void fn_710070da74(UnkTrackAction_l70da74* self, UnkTrackEvent_l70da74* event) {
    UnkTrackDef_l70da74* def = event->entry->def;
    if ((!event->flag && def->loop) || def->hold) {
        if (event->flags & 1) {
            UnkFlags_71007142e8 all = UnkFlagsAll_71007142e8();
            fn_7100714eb4(self->motion, &all.bits);
            self->field_0xa8 = fn_7100c95f34(reinterpret_cast<UnkPlayer_b42*>(event->entry));
        } else if (def->field_0x14 == 1 || !def->hold) {
            self->field_0xa8 = fn_7100c95f34(reinterpret_cast<UnkPlayer_b42*>(event->entry));
        } else if (!(event->flags & 2)) {
            u32 mode = 4;
            fn_710070dc8c(self, &mode, true);
        }
    }
    self->name = event->entry->def->name;
    if (self->player) {
        self->player->Release();
        self->player = nullptr;
    }
    if (self->listener) {
        UnkTrackCall_l70da74 call = {self, event->entry, event->flag};
        self->listener->vf_0x8(&call);
    }
}
