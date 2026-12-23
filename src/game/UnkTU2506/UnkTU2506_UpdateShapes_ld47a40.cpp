// Unit 2506: updates the shapes of every collision group and of the loose list, running the pair
// test for each layer the shape's mask selects. Names and layouts are placeholders.
#include "game/UnkGameManager.h"
#include "game/UnkScenarioSub.h"
#include "game/UnkTU2510.h"
#include "types.h"

struct UnkTU2506World_ld4787c;
struct UnkRefContainer;

struct UnkBounds_ld47a40 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;

    UnkBounds_ld47a40(const UnkBounds_ld47a40& o) : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};

struct UnkShape_ld47a40 {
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
    virtual u32 vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();

    u8 pad_0x8[0x38];
    UnkBounds_ld47a40 bounds;        // 0x40
    UnkBounds_ld47a40 swept_bounds;  // 0x50
    bool dirty;                      // 0x60
    u8 pad_0x61[0x8];
    bool use_bounds;                 // 0x69
    bool enabled;                    // 0x6a
};

struct UnkShapeRecord_ld47a40 {
    u8 pad_0x0[0x10];
    UnkShape_ld47a40* shape;
};

// Walks a list of record slots, skipping the empty ones.
struct UnkRecordIter_ld47a40 {
    UnkShapeRecord_ld47a40** it;
    UnkShapeRecord_ld47a40** last;

    // Moves to the first filled slot from the current one; false once past the end.
    bool FindLive() {
        while (it != last) {
            if (*it)
                return true;
            ++it;
        }
        return false;
    }
};

#pragma pack(push, 4)
struct UnkRecordList_ld47a40 {
    UnkShapeRecord_ld47a40** data;
    u32 count;

    UnkRecordIter_ld47a40 Records() const { return UnkRecordIter_ld47a40{data, data + count}; }
};

struct UnkShapeGroup_ld47a40 {
    u8 pad_0x0[0x10];
    UnkRecordList_ld47a40 records;  // 0x10
    u8 pad_0x1c[0x1c];
    bool iterating;                 // 0x38
    u8 pad_0x39[0x3];
    u32 iteration_depth;            // 0x3c
    u8 pad_0x40[0x50];
};
static_assert(sizeof(UnkShapeGroup_ld47a40) == 0x90, "layout");

struct UnkTracker_ld47a40 {
    u8 pad_0x0[0x58];
    bool pending;                  // 0x58
    u8 pad_0x59[0x37];
    UnkRecordList_ld47a40 loose;   // 0x90
    u8 pad_0x9c[0x1c];
    u32 group_count;               // 0xb8
    u8 storage[0x90];              // 0xbc, group_count groups

    UnkShapeGroup_ld47a40* begin() { return reinterpret_cast<UnkShapeGroup_ld47a40*>(storage); }
    UnkShapeGroup_ld47a40* end() { return begin() + group_count; }
};
static_assert(__builtin_offsetof(UnkTracker_ld47a40, storage) == 0xbc, "layout");
#pragma pack(pop)

struct UnkWorld_ld47a40 {
    u8 pad_0x0[0xa0];
    u32* values;       // 0xa0
    u32* layers;       // 0xa8
    u32 pair_count;    // 0xb0
    u8 pad_0xb4[0x14];
    u8 refs[0x78];     // 0xc8
    bool updating;     // 0x140
};
static_assert(__builtin_offsetof(UnkWorld_ld47a40, updating) == 0x140, "layout");

void fn_7100d4a418(UnkRefContainer* self);
void fn_7100c78914(UnkShapeGroup_ld47a40* group);
void fn_7100d497b0(UnkWorld_ld47a40* self, UnkTracker_ld47a40* tracker, UnkShape_ld47a40* shape, u32 flags,
                   u32 layers, u32 value, const UnkBounds_ld47a40* bounds, f32 time);
void fn_7100d49508(UnkWorld_ld47a40* self, f32 time);

static inline void UpdateShape(UnkWorld_ld47a40* self, UnkTracker_ld47a40* tracker, UnkShape_ld47a40* shape,
                               f32 time) {
    if (!shape || !shape->enabled)
        return;
    if (shape->dirty)
        shape->vf_0x98();
    const UnkBounds_ld47a40 bounds(shape->use_bounds ? shape->bounds : shape->swept_bounds);
    const u32* value = self->values;
    for (const u32* layer = self->layers; value != self->values + self->pair_count; ++value, ++layer) {
        const u32 mask = *layer;
        const u32 pair = *value;
        if (shape->vf_0x58() & mask)
            fn_7100d497b0(self, tracker, shape, 0, mask, pair, &bounds, time);
    }
}

void fn_7100d47a40(UnkTU2506World_ld4787c* world) {
    UnkWorld_ld47a40* self = reinterpret_cast<UnkWorld_ld47a40*>(world);
    self->updating = true;
    if (UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608) {
        if (UnkTracker_ld47a40* tracker = static_cast<UnkTracker_ld47a40*>(sub->field_0x820)) {
            fn_7100d4a418(reinterpret_cast<UnkRefContainer*>(self->refs));
            const f32 time = g_unk_7101d47310->field_0x2444;

            for (UnkShapeGroup_ld47a40& group : *tracker) {
                group.iterating = true;
                ++group.iteration_depth;
                for (UnkRecordIter_ld47a40 it = group.records.Records(); it.FindLive(); ++it.it)
                    UpdateShape(self, tracker, (*it.it)->shape, time);
                fn_7100c78914(&group);
            }

            const bool pending = tracker->pending;
            tracker->pending = false;
            for (UnkRecordIter_ld47a40 it = tracker->loose.Records(); it.FindLive(); ++it.it)
                UpdateShape(self, tracker, (*it.it)->shape, time);
            tracker->pending = pending;
            if (pending)
                fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(tracker));

            fn_7100d49508(self, time);
        }
    }
    self->updating = false;
}
