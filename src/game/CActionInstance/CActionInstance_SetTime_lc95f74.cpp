// Unit 2206 (CActionInstance): moves an action instance to a time: applies its segment's blend, fires the
// definition's entries the instance's mask allows, runs both event walks up to the new frame and restarts
// the instance once a one-shot action has ended. Names and layouts are placeholders.
#include <math.h>

#include "game/UnkActionPlayback.h"
#include "game/UnkTU1730.h"
#include "game/UnkWalkVisit.h"
#include "types.h"

bool fn_7100068950(UnkWalk_ovb0274* self, f32 key, bool fromStart, bool toEnd, bool skipFlagged);
char* fn_7100c79950(u32 p0, char* p1);

struct UnkActionInstance_lc965a0;
void fn_7100c965a0(UnkActionInstance_lc965a0* self, UnkActionInstance_lc965a0** out);

struct UnkActionEntry_lc976e4 {
    u32 id;
    u32 bit;  // 0x4
    u8 pad_0x8[0x58];
};

struct UnkActionDef_lc95f74 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
    s32 field_0x14;
    u8 pad_0x18[0xc];
    s32 field_0x24;
    f32 field_0x28;
    u8 pad_0x2c[0x16c];
    UnkActionEntry_lc976e4* entries;  // 0x198
    u32 entry_count;          // 0x1a0
};
static_assert(__builtin_offsetof(UnkActionDef_lc95f74, entries) == 0x198, "");

struct UnkEntryCall {
    UnkActionEntry_lc976e4* entry;
    f32 priority;
    u64 field_0x10;
    u32 field_0x18;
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

// What a restart hands on: the instance and how far past the end it was.
struct UnkRestartArgs_lc95f74 {
    UnkRefObj_b257a* obj;
    f32 wrapped;

    UnkRestartArgs_lc95f74() : obj(nullptr) {}
    ~UnkRestartArgs_lc95f74() {
        if (obj)
            obj->Release();
    }
};

void fn_7100005dd4(UnkPlaybackTransformer* transformer, f32 value);

static inline f32 Clamp_lc95f74(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (v >= hi ? hi : v);
}

// The blend parameter's value at a frame of the segment, kept in the segment's range.
static inline f32 ValueAt_lc95f74(const UnkPlaybackSegment* segment, f32 frame) {
    const f32 lo = segment->value;
    const f32 hi = lo + segment->length;
    const f32 ratio = (frame - segment->start) / (segment->end - segment->start);
    return Clamp_lc95f74(lo + segment->length * ratio, lo, hi);
}

static inline UnkActionDef_lc95f74* Def_lc95f74(const UnkPlaybackInstance* self) {
    return reinterpret_cast<UnkActionDef_lc95f74*>(self->def);
}

struct UnkActionInstance_ovb0073;

// Fires the definition's entries whose layer the instance's mask allows.
static inline void FireEntries_lc95f74(UnkPlaybackInstance* self, f32 priority) {
    UnkActionDef_lc95f74* def = Def_lc95f74(self);
    UnkActionEntry_lc976e4* end = def->entries + def->entry_count;
    for (UnkActionEntry_lc976e4* e = def->entries; e != end; ++e) {
        u32 bit = 1u << e->bit;
        if (self->mask & bit) {
            UnkEntryCall call;
            call.field_0x18 = 0;
            call.field_0x10 = reinterpret_cast<u64>(self->field_0x18);
            call.entry = e;
            call.priority = priority;
            fn_7100c79950(e->id, reinterpret_cast<char*>(&call));
        }
    }
}

static inline bool IsNear_lc95f74(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

// The frame, or the next whole one when it is all but reached.
static inline f32 SnapFrame_lc95f74(f32 frame) {
    const f32 next = ceilf(frame);
    return IsNear_lc95f74(frame, next, 0.01f) ? next : frame;
}

void fn_7100c95f74(UnkActionInstance_ovb0073* instance, bool from_start, bool to_end, f32 time) {
    UnkPlaybackInstance* self = reinterpret_cast<UnkPlaybackInstance*>(instance);
    self->vf_0x30(time);
    if (self->segments && self->segments->count) {
        UnkPlaybackSegment* segment = fn_7100c959bc(self->segments, self->frame);
        fn_7100c9619c(self, segment, &g_action_blend_time_zero, UnkPlaybackFlags());
        if (UnkPlaybackTransformer* transformer = self->owner->transformer)
            fn_7100005dd4(transformer, ValueAt_lc95f74(segment, self->frame));
    }
    FireEntries_lc95f74(self, self->frame);

    const f32 key = SnapFrame_lc95f74(self->frame);
    if (!fn_7100068950(&self->segment_events, key, from_start, to_end, false) &&
        fn_7100068950(&self->action_events, key, from_start, to_end, false))
        return;

    UnkActionDef_lc95f74* def = Def_lc95f74(self);
    if (def->field_0x10 == 0 && def->field_0x14 != 1 && self->time >= def->field_0x28 && self->field_0xa8 == 0) {
        UnkRestartArgs_lc95f74 args;
        args.wrapped = self->wrapped;
        fn_7100c965a0(reinterpret_cast<UnkActionInstance_lc965a0*>(self),
                      reinterpret_cast<UnkActionInstance_lc965a0**>(&args.obj));
    }
}
