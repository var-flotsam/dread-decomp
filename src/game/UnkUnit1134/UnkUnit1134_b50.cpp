// Unit 1134 of tools/tu_map.py (no class name; the track actions of game/UnkAnimationComponent.h).
// fn_710070d8a8 notifies the listener, then takes and clears +0x160. With flag 0x100 and a nonnegative
// time it calls fn_710070d970. With an instance and its definition, zero stays zero and positive time is
// capped at action length minus 0.016666668 seconds. Otherwise (flag clear or time not nonnegative)
// it copies the request's +0x30 to +0xa8.
// On both paths fn_71007145f0 ORs zero into +0x94, leaving it unchanged.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1134.h"
#include "game/UnkTrackAction_b50.h"
#include "types.h"

struct UnkTrackClip_b50 {
    u8 pad_0x0[0x28];
    f32 length;
};

struct UnkTrackDef_b50 {
    u8 pad_0x0[0x10];
    UnkTrackClip_b50* clip;
};

struct UnkTrackStart_b50 {
    UnkTrackDef_b50* def;
    u8 pad_0x8[0x8];
    u32 flags;  // 0x10
    u8 pad_0x14[0x1c];
    u32 field_0x30;
};

struct UnkTrackEvent_b50 {
    u32 flags;
    void* action;
    UnkTrackDef_b50* def;
};

struct UnkTrackListener_b50 {
    virtual void vf_0x0(UnkTrackEvent_b50* event);
};

void fn_71007145f0(void* self, const u32* value);

void fn_710070d8a8(UnkTrackAction_b50* self, UnkTrackStart_b50* start) {
    if (UnkTrackListener_b50* listener = self->listener) {
        UnkTrackEvent_b50 event;
        event.action = self;
        event.def = start->def;
        event.flags = start->flags;
        listener->vf_0x0(&event);
    }
    f32 time = self->start_time;
    self->start_time = 0.0f;
    u32 apply = start->flags & 0x100;
    if (!(time >= 0.0f) || apply == 0) {
        self->field_0xa8 = start->field_0x30;
    } else {
        if (UnkTrackDef_b50* def = start->def) {
            if (UnkTrackClip_b50* clip = def->clip) {
                f32 last = clip->length + -0.016666668f;
                time = !(time <= 0.0f) ? (last <= time ? last : time) : 0.0f;
            }
        }
        fn_710070d970(self, time);
    }
    u32 zero = 0;
    fn_71007145f0(&self->field_0x38, &zero);
}
