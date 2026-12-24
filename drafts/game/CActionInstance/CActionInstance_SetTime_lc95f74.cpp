// Unit 2206 (CActionInstance): moves an action instance to a time: applies its segment's blend, fires the
// definition's entries the instance's mask allows, runs both event walks up to the new frame and restarts
// the instance once a one-shot action has ended. Inferred names, layouts and comments are unchecked unless marked.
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

struct UnkActionDef {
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
static_assert(__builtin_offsetof(UnkActionDef, entries) == 0x198, "");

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

// A stretch of the action's frames and the range of the blend parameter it covers.
struct UnkSegment_lc95f74 {
    f32 start;
    f32 end;
    f32 value;
    f32 length;
    u32 field_0x10;
    void* asset;  // 0x18
    u8 pad_0x20[0x8];

    // The blend parameter at `frame`, kept in the segment's range.
    f32 ValueAt(f32 frame) const {
        f32 low = value;
        f32 high = low + length;
        f32 v = low + length * ((frame - start) / (end - start));
        return v <= low ? low : (v >= high ? high : v);
    }
};

struct UnkSegmentList_lc95f74 {
    u8 pad_0x0[0x8];
    UnkSegment_lc95f74* entries;
    u32 count;
};
UnkSegment_lc95f74* fn_7100c959bc(UnkSegmentList_lc95f74* self, f32 frame);

struct UnkTransformer_lc95f74;
void fn_7100005dd4(UnkTransformer_lc95f74* self, f32 value);

struct UnkActionOwner_lc95f74 {
    u8 pad_0x0[0x18];
    UnkTransformer_lc95f74* transformer;  // 0x18
};

// How a segment is applied (bit 2 goes to the transformer).
struct UnkApplyFlags_lc95f74 {
    u32 bits;

    UnkApplyFlags_lc95f74() : bits(0) {}
    UnkApplyFlags_lc95f74(const UnkApplyFlags_lc95f74& other) : bits(other.bits) {}
};

struct UnkActionInstance_lc95f74 : UnkRefObj_b257a {
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(f32 time);  // sets the time and the frame

    UnkActionDef* def;  // 0x10
    u64 field_0x18;
    UnkActionOwner_lc95f74* owner;  // 0x20
    u8 pad_0x28[0x8];
    u8 events_a[0x30];  // 0x30
    f32 frame;          // 0x60
    f32 time;           // 0x64
    f32 wrapped;        // 0x68
    u8 pad_0x6c[0x4];
    u32 mask;  // 0x70
    u8 pad_0x74[0x4];
    u8 events_b[0x30];  // 0x78
    s32 field_0xa8;
    UnkSegmentList_lc95f74* segments;  // 0xb0
};
static_assert(__builtin_offsetof(UnkActionInstance_lc95f74, segments) == 0xb0, "");

void fn_7100c9619c(UnkActionInstance_lc95f74* self, UnkSegment_lc95f74* segment, const ActionBlendTime* blend,
                   UnkApplyFlags_lc95f74 flags);

struct UnkActionInstance_ovb0073;

// Fires the definition's entries whose layer the instance's mask allows.
inline void FireEntries(UnkActionInstance_lc95f74* self, f32 priority) {
    UnkActionDef* def = self->def;
    UnkActionEntry_lc976e4* end = def->entries + def->entry_count;
    for (UnkActionEntry_lc976e4* e = def->entries; e != end; ++e) {
        u32 bit = 1u << e->bit;
        if (self->mask & bit) {
            UnkEntryCall call;
            call.field_0x18 = 0;
            call.field_0x10 = self->field_0x18;
            call.entry = e;
            call.priority = priority;
            fn_7100c79950(e->id, reinterpret_cast<char*>(&call));
        }
    }
}

inline bool IsWithin(f32 value, f32 low, f32 high) {
    return low <= value && high >= value;
}

void fn_7100c95f74(UnkActionInstance_ovb0073* instance, bool from_start, bool to_end, f32 time) {
    UnkActionInstance_lc95f74* self = reinterpret_cast<UnkActionInstance_lc95f74*>(instance);
    self->vf_0x30(time);
    if (self->segments && self->segments->count) {
        UnkSegment_lc95f74* segment = fn_7100c959bc(self->segments, self->frame);
        fn_7100c9619c(self, segment, &g_action_blend_time_zero, UnkApplyFlags_lc95f74());
        if (UnkTransformer_lc95f74* transformer = self->owner->transformer)
            fn_7100005dd4(transformer, segment->ValueAt(self->frame));
    }
    FireEntries(self, self->frame);

    // Within 0.01 of the next whole frame counts as that frame.
    f32 frame = self->frame;
    f32 next = __builtin_ceilf(frame);
    f32 key = IsWithin(next, frame - 0.01f, frame + 0.01f) ? next : frame;
    if (!fn_7100068950(reinterpret_cast<UnkWalk_ovb0274*>(self->events_b), key, from_start, to_end, false) &&
        fn_7100068950(reinterpret_cast<UnkWalk_ovb0274*>(self->events_a), key, from_start, to_end, false))
        return;

    UnkActionDef* def = self->def;
    if (def->field_0x10 == 0 && def->field_0x14 != 1 && self->time >= def->field_0x28 && self->field_0xa8 == 0) {
        UnkRestartArgs_lc95f74 args;
        args.wrapped = self->wrapped;
        fn_7100c965a0(reinterpret_cast<UnkActionInstance_lc965a0*>(self),
                      reinterpret_cast<UnkActionInstance_lc965a0**>(&args.obj));
    }
}
