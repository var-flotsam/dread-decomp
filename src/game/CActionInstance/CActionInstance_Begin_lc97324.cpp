// Unit 2206 (CActionInstance): starts an action instance on its owner: points its event walks at the action's and
// its first segments' lists, plays the segment under the start frame and tells the owner; an action that is over
// at once ends right away.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/timeline/TLayers.h"
#include "game/AnimTime.h"
#include "game/UnkActionPlayback.h"
#include "game/UnkTU0.h"
#include "types.h"

struct UnkEventDispatchA1;
struct UnkTrackAction_b50;
struct UnkTrackStart_b50;
struct UnkActionInstance_lc965a0;
struct UnkTrackData_l70dffc;
struct UnkActionAsset_l70dffc;

void fn_7100068678(UnkWalk_ovb0274* self);  // puts the walk's cursor on the list's first object
void fn_710006868c(UnkWalk_ovb0274* self, f32 frame);  // puts it on the first object from a frame on
bool fn_7100068950(UnkWalk_ovb0274* self, f32 key, bool fromStart, bool toEnd, bool skipFlagged);
void fn_7100068a40(UnkEventDispatchA1* self, bool exclusive);
void fn_7100005dd4(UnkPlaybackTransformer* transformer, f32 value);
void fn_710070d8a8(UnkTrackAction_b50* self, UnkTrackStart_b50* start);
void fn_7100c965a0(UnkActionInstance_lc965a0* self, UnkActionInstance_lc965a0** out);

struct UnkFrameTimer_l1080b4 {
    u8 pad_0x0[0x2c];
    f32 time;  // 0x2c
};

struct UnkRefObj_b257a {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
    void Release() {
        if (--ref_count == 0)
            vf_0x10();
    }
};

struct UnkContext_l70dffc {
    UnkTrackData_l70dffc* track;
    u64 field_0x8;
    u64 field_0x10;
};

// What the new instance is started with.
struct UnkStartArgs_l70dffc {
    UnkRefObj_b257a* obj;
    UnkActionAsset_l70dffc* action;  // 0x8
    u32 flags;                       // 0x10
    u32 layers;                      // 0x14
    s32 idx;                         // 0x18
    ActionBlendTime time;            // 0x20
    f32 start;                       // 0x30
    bool same_group;                 // 0x34

    UnkStartArgs_l70dffc()
        : obj(nullptr), action(nullptr), flags(0), layers(base::global::timeline::AllLayers().bits) {}
    ~UnkStartArgs_l70dffc() {
        if (obj)
            obj->Release();
    }
};

// One of an action's sets of segments, as its array holds them.
struct UnkSegmentSet_lc97324 : UnkPlaybackSegmentList {
    u8 pad_0x48[0x120 - sizeof(UnkPlaybackSegmentList)];
};
static_assert(sizeof(UnkSegmentSet_lc97324) == 0x120, "layout");

// An instance's action, as read here.
struct UnkAction_lc97324 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
    s32 field_0x14;
    u8 pad_0x18[0x10];
    f32 length;  // 0x28
    u8 pad_0x2c[0x54];
    UnkSegmentSet_lc97324* segment_sets;  // 0x80
    u8 pad_0x88[0x8];
    u32 segment_set_count;  // 0x90
    u8 pad_0x94[0x14];
    UnkWalkList_ovb0274 events;  // 0xa8
};
static_assert(__builtin_offsetof(UnkAction_lc97324, events) == 0xa8, "layout");

struct UnkOwnerEvents_lc97324 {
    u8 pad_0x0[0x174];
    bool active;  // 0x174
};

// The end of an instance: the reference its owner is handed, and the time that was left.
struct UnkEndArgs_lc97324 {
    UnkRefObj_b257a* obj;
    f32 rest;
    ~UnkEndArgs_lc97324() {
        if (obj)
            obj->Release();
    }
};

static inline UnkAction_lc97324* Action_lc97324(UnkPlaybackInstance* self) {
    return reinterpret_cast<UnkAction_lc97324*>(self->def);
}

// The layers the instance plays on, which its event walks take too (as whole words).
static inline void SetLayers_lc97324(UnkPlaybackInstance* self, u32 layers) {
    self->mask = layers;
    self->action_events.mask = layers;
    self->segment_events.mask = layers;
}

static inline void SwitchSegments_lc97324(UnkPlaybackInstance* self, UnkPlaybackSegmentList* next,
                                          const ActionBlendTime* blend, UnkPlaybackFlags flags) {
    self->segment_events.list = &next->events;
    self->segments = next;
    self->segment_events.args.token.value = self->field_0x18;
    self->segment_events.args.context = reinterpret_cast<u64>(self->owner);
    fn_7100068678(&self->segment_events);
    self->segment_events.active = self->action_events.active;
    if (self->segments->count)
        fn_7100c9619c(self, fn_7100c959bc(self->segments, self->frame), blend, flags);
}

static inline f32 Clamp_lc97324(f32 v, f32 lo, f32 hi) {
    return !(v <= lo) ? (v >= hi ? hi : v) : lo;
}

// The blend parameter's value at a frame of the segment.
static inline f32 ValueAt_lc97324(const UnkPlaybackSegment* segment, f32 frame) {
    const f32 lo = segment->value;
    const f32 hi = lo + segment->length;
    const f32 ratio = (frame - segment->start) / (segment->end - segment->start);
    return Clamp_lc97324(lo + segment->length * ratio, lo, hi);
}

// Whether the instance has played its action to the end and has no repeats left.
static inline bool IsOver_lc97324(UnkPlaybackInstance* self) {
    const UnkAction_lc97324* action = Action_lc97324(self);
    return action->field_0x10 == 0 && action->field_0x14 != 1 && self->time >= action->length &&
           self->field_0xa8 == 0;
}

static inline bool IsNear_lc97324(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

// The frame, or the next whole one when it is all but reached.
static inline f32 SnapFrame_lc97324(f32 frame) {
    const f32 next = ceilf(frame);
    return IsNear_lc97324(frame, next, 0.01f) ? next : frame;
}

void fn_7100c97324(UnkRefObj_b257a* instance, UnkContext_l70dffc* context, UnkStartArgs_l70dffc* args) {
    UnkPlaybackInstance* self = reinterpret_cast<UnkPlaybackInstance*>(instance);
    self->start_time = reinterpret_cast<UnkFrameTimer_l1080b4*>(g_unk_7101d47328)->time;
    self->owner = reinterpret_cast<UnkPlaybackOwner*>(context->track);
    self->field_0x18 = reinterpret_cast<void*>(context->field_0x8);
    self->blend_values = reinterpret_cast<UnkBlendStream13*>(context->field_0x10);
    self->def = reinterpret_cast<UnkPlaybackDef*>(args->action);
    SetLayers_lc97324(self, args->layers);
    self->action_events.list = &Action_lc97324(self)->events;
    self->action_events.args.token.value = self->field_0x18;
    self->action_events.args.context = reinterpret_cast<u64>(self->owner);
    fn_7100068678(&self->action_events);
    self->action_events.active = reinterpret_cast<UnkOwnerEvents_lc97324*>(self->owner)->active;
    self->vf_0x30(args->start);

    UnkSegmentsQuery query(g_unk_710164b978);
    query.field_0x0 = true;
    query.same_time = self->start_time == reinterpret_cast<UnkFrameTimer_l1080b4*>(g_unk_7101d47328)->time;
    query.blend = args->time;
    query.current = self->segments;
    self->vf_0x38(&query);
    if (!query.next && Action_lc97324(self)->segment_set_count) {
        const u32 index = args->idx == -1 ? 0 : args->idx;
        query.next = &Action_lc97324(self)->segment_sets[index];
    }
    if (query.next) {
        UnkPlaybackFlags flags;
        flags.bits = args->flags;
        SwitchSegments_lc97324(self, query.next, &query.blend, flags);
        UnkPlaybackTransformer* transformer = self->owner->transformer;
        if (transformer && self->segment)
            fn_7100005dd4(transformer, ValueAt_lc97324(self->segment, self->frame));
    }

    self->field_0x74[0] = (args->flags & 0x2000) && !IsOver_lc97324(self);
    self->field_0x74[1] = args->same_group & !(args->flags & 0x400);
    if (!self->field_0x74[0]) {
        fn_7100068a40(reinterpret_cast<UnkEventDispatchA1*>(&self->segment_events), self->field_0x74[1]);
        fn_7100068a40(reinterpret_cast<UnkEventDispatchA1*>(&self->action_events), self->field_0x74[1]);
    }
    const f32 frame = SnapFrame_lc97324(self->frame);
    if (args->flags & 0x4000) {
        fn_7100068950(&self->segment_events, frame, true, false, true);
        fn_7100068950(&self->action_events, frame, true, false, true);
    }
    fn_710006868c(&self->segment_events, frame);
    fn_710006868c(&self->action_events, frame);

    if (args->obj != instance) {
        ++instance->ref_count;
        if (args->obj)
            args->obj->Release();
        args->obj = instance;
    }
    fn_710070d8a8(reinterpret_cast<UnkTrackAction_b50*>(self->owner), reinterpret_cast<UnkTrackStart_b50*>(args));
    self->field_0x74[2] = false;
    if (IsOver_lc97324(self)) {
        UnkEndArgs_lc97324 end = {nullptr, self->wrapped};
        fn_7100c965a0(reinterpret_cast<UnkActionInstance_lc965a0*>(self),
                      reinterpret_cast<UnkActionInstance_lc965a0**>(&end));
    }
}
