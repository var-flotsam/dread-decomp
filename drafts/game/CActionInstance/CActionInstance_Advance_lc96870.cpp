// Unit 2206 (CActionInstance): advances an action instance by a time step: walks the events and segments it
// passes (stopping where an event changed the action), gathers the motion on the way and hands both on; an
// action that is over ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/UnkActionPlayback.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "types.h"

struct UnkEventDispatchA1;
struct UnkActionInstance_lc965a0;
struct UnkUnit1134Player_b68a4;
struct UnkMotionAction;
struct UnkBlendSpaceRead13;
struct UnkKeyCursor42;

void fn_7100068678(UnkWalk_ovb0274* self);  // puts the walk's cursor on the list's first object
void fn_710006868c(UnkWalk_ovb0274* self, f32 frame);  // puts it on the first object from a frame on
bool fn_71000686e0(UnkWalk_ovb0274* self, f32 key);  // visits up to a frame; true when a call changed the token
f32 fn_71000686b8(UnkKeyCursor42* self);  // the frame of the object visited last
void fn_7100068a40(UnkEventDispatchA1* self, bool exclusive);
void fn_7100005dd4(UnkPlaybackTransformer* transformer, f32 value);
void fn_7100007320(UnkBlendSpaceRead13* self, UnkBlendStream13* stream);
void fn_7100c965a0(UnkActionInstance_lc965a0* self, UnkActionInstance_lc965a0** out);
void fn_7100c97038(UnkPlaybackInstance* self);
void fn_7100c9714c(UnkMotionAction* self, void* target, const u32* flags, f32 from_ratio, f32 to_ratio);
f32 fn_7100b8af0c(f32 frames, const UnkAnimTiming* timing);  // frames to seconds
char* fn_7100c79950(u32 p0, char* p1);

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

struct UnkActionEntry_lc976e4 {
    u32 id;
    u32 bit;  // 0x4
    u8 pad_0x8[0x58];
};

struct UnkEntryCall {
    UnkActionEntry_lc976e4* entry;
    f32 priority;
    u64 field_0x10;
    u32 field_0x18;
};

// An instance's action, as read here.
struct UnkAction_lc96870 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
    s32 field_0x14;
    u8 pad_0x18[0x10];
    f32 length;  // 0x28
    u8 pad_0x2c[0x8];
    u32 motions;  // 0x34: which motions it has
    u8 pad_0x38[0x160];
    UnkActionEntry_lc976e4* entries;  // 0x198
    u32 entry_count;                  // 0x1a0
};
static_assert(__builtin_offsetof(UnkAction_lc96870, entries) == 0x198, "layout");

// A segment, with the one it leads to and how long the blend into it takes.
struct UnkSegment_lc96870 {
    u8 pad_0x0[0x14];
    f32 blend_time;  // 0x14
    u8 pad_0x18[0x8];
    UnkPlaybackSegment* next;  // 0x20
};

struct UnkOwner_lc96870 {
    u8 pad_0x0[0xa8];
    f32 time;  // 0xa8
    u8 pad_0xac[0xc9];
    bool loops;  // 0x175
};
static_assert(__builtin_offsetof(UnkOwner_lc96870, loops) == 0x175, "layout");

// The instance's two hooks around a step.
struct UnkStepHooks_lc96870 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void BeforeStep(f32 dt);  // 0x20
    virtual void AfterStep(f32 dt);   // 0x28
};

// The end of an instance: the reference its owner is handed, and the time that was left.
struct UnkEndArgs_lc96870 {
    UnkRefObj_b257a* obj;
    f32 rest;
    ~UnkEndArgs_lc96870() {
        if (obj)
            obj->Release();
    }
};

struct UnkMotion_lc96870 : UnkStruct_71007142e8 {
    UnkMotion_lc96870() { fn_71007142e8(this); }
};

static inline UnkAction_lc96870* Action_lc96870(UnkPlaybackInstance* self) {
    return reinterpret_cast<UnkAction_lc96870*>(self->def);
}

static inline f32 ToSeconds_lc96870(const UnkPlaybackDef* def, f32 frame) {
    return fn_7100b8af0c(frame, reinterpret_cast<const UnkAnimTiming*>(def));
}

static inline f32 ToFrames_lc96870(const UnkPlaybackDef* def, f32 seconds) {
    return fn_7100b8aff0(seconds, reinterpret_cast<const UnkAnimTiming*>(def));
}

// When the segment ends, or the whole action without one.
static inline f32 EndTime_lc96870(const UnkPlaybackDef* def, const UnkPlaybackSegment* segment) {
    return segment ? ToSeconds_lc96870(def, segment->end) : reinterpret_cast<const UnkAction_lc96870*>(def)->length;
}

static inline UnkPlaybackSegment* Following_lc96870(UnkPlaybackSegment* segment) {
    return reinterpret_cast<UnkSegment_lc96870*>(segment)->next;
}

static inline ActionBlendTime BlendOverAllBones_lc96870(AnimTime time) {
    return {kNoBoneMask, time};
}

static inline f32 Clamp_lc96870(f32 v, f32 lo, f32 hi) {
    return !(v <= lo) ? (v >= hi ? hi : v) : lo;
}

// The blend parameter's value at a frame of the segment.
static inline f32 ValueAt_lc96870(const UnkPlaybackSegment* segment, f32 frame) {
    const f32 lo = segment->value;
    const f32 hi = lo + segment->length;
    const f32 ratio = (frame - segment->start) / (segment->end - segment->start);
    return Clamp_lc96870(lo + segment->length * ratio, lo, hi);
}

// Whether the instance has played its action to the end and has no repeats left.
static inline bool IsOver_lc96870(UnkPlaybackInstance* self) {
    const UnkAction_lc96870* action = Action_lc96870(self);
    return action->field_0x10 == 0 && action->field_0x14 != 1 && self->time >= action->length &&
           self->field_0xa8 == 0;
}

// `value`, or `target` when it is all but there.
static inline f32 SnapTime_lc96870(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target ? target : value;
}

static inline bool IsNear_lc96870(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

// The frame, or the next whole one when it is all but reached.
static inline f32 SnapFrame_lc96870(f32 frame) {
    const f32 next = ceilf(frame);
    return IsNear_lc96870(frame, next, 0.01f) ? next : frame;
}

// The segment that comes after the current one; looping starts over at the first.
static inline UnkPlaybackSegment* NextSegment_lc96870(UnkPlaybackInstance* self, u32 laps) {
    const UnkPlaybackSegmentList* segments = self->segments;
    if (!segments || segments->count == 0)
        return nullptr;
    if (laps == 0 || segments->count == 1)
        return Following_lc96870(self->segment);
    return segments->entries;
}

static inline bool GoesOn_lc96870(f32 rest, bool ended) {
    return rest != 0.0f && !ended;
}

// Whether a step adds a motion: it moved, and the action has a motion of a kind that is wanted.
static inline bool AddsMotion_lc96870(u32 wanted, u32 has, f32 from, f32 to) {
    if ((wanted & 2) && (has & 1))
        return from != to;
    return from != to && (wanted & 4) && (has & 2);
}

void fn_7100c96870(UnkUnit1134Player_b68a4* player, f32 dt, void* out) {
    UnkPlaybackInstance* self = reinterpret_cast<UnkPlaybackInstance*>(player);
    if (self->field_0x74[0]) {
        fn_7100068a40(reinterpret_cast<UnkEventDispatchA1*>(&self->segment_events), self->field_0x74[1]);
        fn_7100068a40(reinterpret_cast<UnkEventDispatchA1*>(&self->action_events), self->field_0x74[1]);
        self->field_0x74[0] = false;
        self->field_0x74[1] = false;
    }
    reinterpret_cast<UnkStepHooks_lc96870*>(self)->BeforeStep(dt);
    fn_7100c97038(self);
    if (UnkBlendStream13* values = self->blend_values) {
        auto* played = reinterpret_cast<base::reflection::ReflectedObject*>(self->played.get());
        if (played && fn_710009d50c(played->refl_GetDynamicClass(), fn_71000062ac()))
            fn_7100007320(reinterpret_cast<UnkBlendSpaceRead13*>(played), values);
    }

    UnkMotion_lc96870 motion;
    f32 time = self->time + dt;
    const UnkPlaybackDef* def = self->def;
    if (reinterpret_cast<const UnkAction_lc96870*>(def)->field_0x14 != 1)
        time = SnapTime_lc96870(time, reinterpret_cast<const UnkAction_lc96870*>(def)->length);
    f32 rest = SnapTime_lc96870(time - self->time, 0.0f);
    bool changed = false;  // an event changed the action
    bool ended = false;
    if (rest != 0.0f) do {
        bool repeated = false;
        f32 end = EndTime_lc96870(def, self->segment);
        f32 reached = time;
        bool looped = false;
        UnkPlaybackSegment* next = nullptr;
        if (reached >= end) {
            if (self->field_0xa8) {
                reached = ToSeconds_lc96870(self->def, self->segment->start);
                const s32 left = static_cast<s32>(self->field_0xa8) - 1;
                if (left >= 0)
                    self->field_0xa8 = left;
                repeated = true;
            } else {
                u32 laps = 0;  // how often it went back to the start
                if (self->segment && Following_lc96870(self->segment)) {
                    reached = end;
                } else {
                    const UnkAction_lc96870* action = Action_lc96870(self);
                    if (action->field_0x14 == 1 || reinterpret_cast<UnkOwner_lc96870*>(self->owner)->loops) {
                        laps = 1;
                        reached = 0.0f;
                        ended = false;
                    } else {
                        reached = action->length;
                        ended = true;
                    }
                    end = action->length;
                }
                next = NextSegment_lc96870(self, laps);
                looped = laps != 0;
            }
        } else {
            end = reached;
        }

        const f32 from = ToFrames_lc96870(self->def, self->time);
        f32 last;  // the frame up to which the events are visited
        f32 to = ToFrames_lc96870(self->def, end);
        last = SnapFrame_lc96870(to);
        if (fn_71000686e0(&self->segment_events, last)) {
            to = fn_71000686b8(reinterpret_cast<UnkKeyCursor42*>(&self->segment_events));
            end = ToSeconds_lc96870(self->def, to);
            last = to;
            changed = true;
        }
        if (fn_71000686e0(&self->action_events, last)) {
            to = fn_71000686b8(reinterpret_cast<UnkKeyCursor42*>(&self->action_events));
            end = ToSeconds_lc96870(self->def, to);
            changed = true;
        } else if (!changed) {
            if (looped) {
                fn_7100068678(&self->segment_events);
                fn_7100068678(&self->action_events);
            } else if (repeated) {
                fn_710006868c(&self->segment_events, self->segment->start);
                fn_710006868c(&self->action_events, self->segment->start);
            }
        }
        const u32 wanted = UnkFlagsAll_71007142e8().bits;
        if (AddsMotion_lc96870(wanted, Action_lc96870(self)->motions, from, to) && self->played) {
            const f32 from_value = ValueAt_lc96870(self->segment, from);
            if (from_value != 1.0f) {
                const f32 to_value = ValueAt_lc96870(self->segment, to);
                UnkMotion_lc96870 sampled;
                const UnkFlags_71007142e8 all = UnkFlagsAll_71007142e8();
                fn_7100c9714c(reinterpret_cast<UnkMotionAction*>(self), &sampled, &all.bits, from_value, to_value);
                fn_7100714808(&motion, reinterpret_cast<UnkStruct_71007142e8_ovb0257*>(&sampled), 1);
            }
        }

        const f32 before = self->time;
        self->time = reached;
        rest = SnapTime_lc96870(rest - (end - before), 0.0f);
        time = reached + rest;
        ended = ended || changed;
        if (next && !changed) {
            const ActionBlendTime blend = BlendOverAllBones_lc96870(
                {reinterpret_cast<UnkSegment_lc96870*>(next)->blend_time, kAnimTimeSeconds});
            fn_7100c9619c(self, next, &blend, UnkPlaybackFlags());
        }
        def = self->def;
    } while (GoesOn_lc96870(rest, ended));

    self->frame = ToFrames_lc96870(def, self->time);
    self->wrapped = rest;
    UnkPlaybackTransformer* transformer = self->owner->transformer;
    if (transformer && self->segment && !changed)
        fn_7100005dd4(transformer, ValueAt_lc96870(self->segment, self->frame));
    fn_7100714808(out, reinterpret_cast<UnkStruct_71007142e8_ovb0257*>(&motion), 1);
    UnkOwner_lc96870* owner = reinterpret_cast<UnkOwner_lc96870*>(self->owner);
    owner->time = self->time;

    const UnkAction_lc96870* action = Action_lc96870(self);
    const f32 frame = self->frame;
    for (UnkActionEntry_lc976e4 *entry = action->entries, *end = entry + action->entry_count; entry != end; ++entry) {
        const u32 bit = 1u << entry->bit;
        if (self->mask & bit) {
            UnkEntryCall call;
            call.field_0x18 = 0;
            call.field_0x10 = reinterpret_cast<u64>(self->field_0x18);
            call.entry = entry;
            call.priority = frame;
            fn_7100c79950(entry->id, reinterpret_cast<char*>(&call));
        }
    }

    if (!changed) {
        reinterpret_cast<UnkStepHooks_lc96870*>(self)->AfterStep(dt);
        if (IsOver_lc96870(self)) {
            UnkEndArgs_lc96870 args = {nullptr, self->wrapped};
            fn_7100c965a0(reinterpret_cast<UnkActionInstance_lc965a0*>(self),
                          reinterpret_cast<UnkActionInstance_lc965a0**>(&args));
        }
    }
}
