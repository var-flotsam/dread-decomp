// CSwarmControllerComponent's unit: every so often looks for the group nearest to a given one, on the same path and
// small enough to join it, and sets up the merge of the two (which fn_710074c180 then carries out).
// Inferred names, layouts and comments are unchecked unless marked.
#include <float.h>
#include <stdlib.h>

#include "types.h"

struct UnkSwarmController_ovb6;

// A place on a path: the path and the node on it.
struct UnkSwarmPlace_l74bf18 {
    u32 path;
    u32 node;
};

struct UnkSwarmGroup_l74bf18 {
    u8 pad_0x0[0x20];
    s32 index;    // 0x20
    bool active;  // 0x24
    u8 pad_0x25[0x7];
    f32 merge_delay;  // 0x2c
    u8 pad_0x30[0x14];
    f32 radius;  // 0x44
    u8 pad_0x48[0x8];
    UnkSwarmPlace_l74bf18 place;  // 0x50
    u8 pad_0x58[0xc];
    f32 distance;  // 0x64
    u8 pad_0x68[0x78];
    u32 size;  // 0xe0
    u8 pad_0xe4[0x64];

    UnkSwarmPlace_l74bf18 Place() const { return place; }
};
static_assert(sizeof(UnkSwarmGroup_l74bf18) == 0x148, "UnkSwarmGroup_l74bf18 layout");

struct UnkSwarmGroups_l74bf18 {
    u8 pad_0x0[0x50];
    UnkSwarmGroup_l74bf18* groups;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;     // 0x110
    u32 max_size;  // 0x114

    // Group i, or null past the end (compared as 64 bits, or as 32).
    UnkSwarmGroup_l74bf18* Get(s64 i) {
        if (i < count && groups)
            return &groups[i];
        return nullptr;
    }
    UnkSwarmGroup_l74bf18* Get32(s32 i) {
        if (i < count && groups)
            return &groups[i];
        return nullptr;
    }
};

struct UnkSwarmDef_l74bf18 {
    u8 pad_0x0[0x10];
    UnkSwarmGroups_l74bf18* groups;  // 0x10
};

struct UnkSwarmTunables_l74bf18 {
    u8 pad_0x0[0xe0];
    f32 min_merge_delay;  // 0xe0
    f32 max_merge_delay;  // 0xe4
};

struct UnkSwarmController_l74bf18 {
    u8 pad_0x0[0xe8];
    UnkSwarmDef_l74bf18* def;  // 0xe8
    u8 pad_0xf0[0xe0];
    bool merging;                        // 0x1d0
    s32 merge_from;                      // 0x1d4
    s32 merge_into;                      // 0x1d8
    f32 merge_time;                      // 0x1dc
    UnkSwarmTunables_l74bf18* tunables;  // 0x1e0

    UnkSwarmGroups_l74bf18* Groups() { return def ? def->groups : nullptr; }
};
static_assert(__builtin_offsetof(UnkSwarmController_l74bf18, tunables) == 0x1e0, "UnkSwarmController_l74bf18 layout");

struct UnkSwarmController_710074bc40;
struct UnkSwarmPathPos_710074bc40;

// How far it is along the path from one place to another, each given with its distance along the segment there.
f32 fn_710074bc40(UnkSwarmController_710074bc40* self, const UnkSwarmPathPos_710074bc40& a, f32 fa,
                  const UnkSwarmPathPos_710074bc40& b, f32 fb);

static inline f32 Between_l74bf18(UnkSwarmController_l74bf18* self, const UnkSwarmPlace_l74bf18& from, f32 from_distance,
                                  const UnkSwarmPlace_l74bf18& to, f32 to_distance) {
    return fn_710074bc40(reinterpret_cast<UnkSwarmController_710074bc40*>(self),
                         reinterpret_cast<const UnkSwarmPathPos_710074bc40&>(from), from_distance,
                         reinterpret_cast<const UnkSwarmPathPos_710074bc40&>(to), to_distance);
}

static inline f32 RandRange_l74bf18(f32 lo, f32 hi) {
    f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    return lo + (hi - lo) * r;
}

void fn_710074bf18(UnkSwarmController_ovb6* controller, s32 index, f32 dt) {
    auto* self = reinterpret_cast<UnkSwarmController_l74bf18*>(controller);
    if (self->merging)
        return;
    UnkSwarmGroup_l74bf18* group = self->Groups()->Get32(index);
    group->merge_delay -= dt;
    const f32 radius = group->radius;
    if (!(group->merge_delay < 0.0f && radius > 50.0f))
        return;
    group->merge_delay = RandRange_l74bf18(self->tunables->min_merge_delay, self->tunables->max_merge_delay);

    UnkSwarmGroup_l74bf18* nearest = nullptr;
    f32 nearest_distance = FLT_MAX;
    u32 nearest_size = 0xffffffff;
    bool forward = true;  // Whether the way from this group to the other is the shorter one.
    const u32 size = group->size;
    const s32 count = self->def->groups->count;
    for (s32 i = 0; i < count; ++i) {
        UnkSwarmGroups_l74bf18* groups = self->def->groups;
        UnkSwarmGroup_l74bf18* other = groups->Get(i);
        if (other == group || !other->active)
            continue;
        if (other->Place().path != group->Place().path)
            continue;
        const u32 other_size = other->size;
        if (other_size >= nearest_size || size > other_size || other_size + size > groups->max_size)
            continue;
        // The way there and the way back differ on a path that closes on itself.
        f32 there, back;
        {
            UnkSwarmPlace_l74bf18 ours = group->place;
            UnkSwarmPlace_l74bf18 theirs = other->place;
            there = Between_l74bf18(self, ours, group->distance, theirs, other->distance);
        }
        {
            UnkSwarmPlace_l74bf18 ours = group->place;
            const f32 our_distance = group->distance;
            UnkSwarmPlace_l74bf18 theirs = other->place;
            back = Between_l74bf18(self, theirs, other->distance, ours, our_distance);
        }
        if (there < nearest_distance || back < nearest_distance) {
            if (there <= back) {
                forward = true;
                nearest_distance = there;
            } else {
                forward = false;
                nearest_distance = back;
            }
            nearest_size = other_size;
            nearest = other;
        }
    }
    if (!nearest)
        return;
    self->merging = true;
    self->merge_time = 0.0f;
    if (forward) {
        self->merge_from = group->index;
        self->merge_into = nearest->index;
    } else {
        self->merge_from = nearest->index;
        self->merge_into = group->index;
    }
}
