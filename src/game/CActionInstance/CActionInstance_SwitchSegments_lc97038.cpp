// Unit 2206 (CActionInstance): asks an action instance which segments to play next; when they differ from
// the current ones, moves the segment event walk to theirs and plays the one the frame lies in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActionPlayback.h"
#include "game/UnkTU0.h"
#include "types.h"

struct UnkFrameTimer_l1080b4 {
    u8 pad_0x0[0x2c];
    f32 time;  // 0x2c
};

void fn_7100068678(UnkWalk_ovb0274* self);  // puts the walk's cursor on the list's first object

inline ActionBlendTime BlendOverAllBones(AnimTime time) {
    return {kNoBoneMask, time};
}

inline void PlaySegmentAtFrame(UnkPlaybackInstance* self, const ActionBlendTime* blend) {
    if (self->segments->count)
        fn_7100c9619c(self, fn_7100c959bc(self->segments, self->frame), blend, UnkPlaybackFlags());
}

void fn_7100c97038(UnkPlaybackInstance* self) {
    UnkPlaybackDef* def = self->def;
    if (!def->field_0x90)
        return;
    UnkSegmentsQuery query(g_unk_710164b978);
    // An instance that starts at this very time has no blend time of its own.
    query.same_time = self->start_time == reinterpret_cast<UnkFrameTimer_l1080b4*>(g_unk_7101d47328)->time;
    query.blend = BlendOverAllBones({query.same_time ? -1.0f : def->blend_time, def->blend_unit});
    query.current = self->segments;
    self->vf_0x38(&query);
    UnkPlaybackSegmentList* next = query.next;
    if (next && next != self->segments) {
        self->segment_events.list = &next->events;
        self->segments = next;
        self->segment_events.args.token.value = self->field_0x18;
        self->segment_events.args.context = reinterpret_cast<u64>(self->owner);
        fn_7100068678(&self->segment_events);
        self->segment_events.active = self->action_events.active;
        PlaySegmentAtFrame(self, &query.blend);
    }
}
