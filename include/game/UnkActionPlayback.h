#pragma once

// What the functions of CActionInstance's unit (tools/tu_map.py unit 2206) share: an action instance with its
// two event walks, the segments of its frames (each an animation or a blend space) and the transformer that
// plays them. Includes <memory>: a unit that calls its own copy of std::__throw_bad_function_call declares
// that before including this.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/core/CAsset.h"
#include "game/AnimTime.h"
#include "game/UnkWalkVisit.h"
#include "types.h"

struct UnkBlendStream13;
struct UnkSharedFnPointee;  // what a transformer plays: an animation or a blend space

using UnkPlayedPtr = std::shared_ptr<UnkSharedFnPointee>;

struct UnkPlaybackTransformer {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    // Plays the instance, blending to it over a time on the masked bones.
    virtual void vf_0x40(UnkPlayedPtr played, f32 blend_time, AnimTimeUnit unit, s64 bone_mask_id);
    u8 pad_0x8[0x19];
    bool field_0x21;
};

struct UnkPlaybackOwner {
    u8 pad_0x0[0x18];
    UnkPlaybackTransformer* transformer;  // 0x18
};

// A stretch of an action's frames, what it plays and the range of the blend parameter it covers.
struct UnkPlaybackSegment {
    f32 start;
    f32 end;
    f32 value;
    f32 length;
    u32 field_0x10;
    base::core::CAsset* asset;  // 0x18
    u8 pad_0x20[0x8];
};
static_assert(sizeof(UnkPlaybackSegment) == 0x28, "UnkPlaybackSegment placeholder layout");

struct UnkPlaybackSegmentList {
    u8 pad_0x0[0x8];
    UnkPlaybackSegment* entries;
    u32 count;
    u8 pad_0x14[0x1c];
    UnkWalkList_ovb0274 events;  // 0x30
};
static_assert(__builtin_offsetof(UnkPlaybackSegmentList, events) == 0x30, "UnkPlaybackSegmentList placeholder layout");

// How a segment is applied (bit 2 goes to the transformer).
struct UnkPlaybackFlags {
    u32 bits;

    UnkPlaybackFlags() : bits(0) {}
    UnkPlaybackFlags(const UnkPlaybackFlags& other) : bits(other.bits) {}
};

struct UnkPlaybackDef {
    u8 pad_0x0[0x18];
    AnimTimeUnit blend_unit;  // 0x18
    u8 pad_0x1c[0x10];
    f32 blend_time;  // 0x2c
    u8 pad_0x30[0x60];
    u32 field_0x90;  // 0x90
};
static_assert(__builtin_offsetof(UnkPlaybackDef, field_0x90) == 0x90, "UnkPlaybackDef placeholder layout");

extern ActionBlendTime g_unk_710164b978;  // a query's blend time before it is set

// Asks which segments an instance is to play next, and how to blend to them.
struct UnkSegmentsQuery {
    bool field_0x0;
    bool same_time;                   // the instance was started at the frame timer's time
    UnkPlaybackSegmentList* current;  // 0x8
    UnkPlaybackSegmentList* next;     // 0x10
    ActionBlendTime blend;            // 0x18

    explicit UnkSegmentsQuery(ActionBlendTime default_blend)
        : field_0x0(false), current(nullptr), next(nullptr), blend(default_blend) {}
};

struct UnkPlaybackInstance {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(f32 time);  // sets the time and the frame
    virtual void vf_0x38(UnkSegmentsQuery* query);
    s32 ref_count;                   // 0x8
    UnkPlaybackDef* def;             // 0x10
    void* field_0x18;
    UnkPlaybackOwner* owner;         // 0x20
    UnkBlendStream13* blend_values;  // 0x28
    UnkWalk_ovb0274 action_events;   // 0x30
    f32 frame;                       // 0x60
    f32 time;                        // 0x64
    f32 wrapped;                     // 0x68
    f32 start_time;                  // 0x6c
    u32 mask;                        // 0x70
    bool field_0x74[3];
    UnkWalk_ovb0274 segment_events;    // 0x78
    u32 field_0xa8;
    UnkPlaybackSegmentList* segments;  // 0xb0
    UnkPlaybackSegment* segment;       // 0xb8
    UnkPlayedPtr played;               // 0xc0
};
static_assert(__builtin_offsetof(UnkPlaybackInstance, segment_events) == 0x78, "UnkPlaybackInstance placeholder layout");
static_assert(__builtin_offsetof(UnkPlaybackInstance, played) == 0xc0, "UnkPlaybackInstance placeholder layout");

// The segment the frame lies in.
UnkPlaybackSegment* fn_7100c959bc(UnkPlaybackSegmentList* self, f32 frame);
// Makes the instance play the segment, if it does not yet.
void fn_7100c9619c(UnkPlaybackInstance* self, UnkPlaybackSegment* segment, const ActionBlendTime* blend,
                   UnkPlaybackFlags flags);
