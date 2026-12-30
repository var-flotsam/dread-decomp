// Unit 2506: updates the shapes of every collision group and of the loose list, running the pair
// test for each layer the shape's mask selects.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBounds_ld47a40.h"
#include "game/UnkGameManager.h"
#include "game/UnkScenarioSub.h"
#include "game/UnkShapeGroups_ld47a40.h"
#include "game/UnkShapeRecord_ld47a40.h"
#include "game/UnkTU2178.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "types.h"

struct UnkTU2506World_ld4787c;
struct UnkRefContainer;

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
void fn_7100d49508(UnkWorld_ld47a40* self, f32 time);

static inline void UpdateShape(UnkWorld_ld47a40* self, UnkShapeGroups_ld47a40* groups, UnkShape_ld47a40* shape,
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
            fn_7100d497b0(self, reinterpret_cast<UnkTracker_ld47a40*>(groups), time, shape, 0, mask, pair,
                          &bounds);
    }
}

void fn_7100d47a40(UnkTU2506World_ld4787c* world) {
    UnkWorld_ld47a40* self = reinterpret_cast<UnkWorld_ld47a40*>(world);
    self->updating = true;
    if (UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608) {
        if (UnkShapeGroups_ld47a40* groups = static_cast<UnkShapeGroups_ld47a40*>(sub->field_0x820)) {
            fn_7100d4a418(reinterpret_cast<UnkRefContainer*>(self->refs));
            const f32 time = g_unk_7101d47310->field_0x2444;

            for (UnkShapeGroup_ld47a40& group : *groups) {
                group.field_0x38 = true;
                ++group.field_0x3c;
                for (UnkRecordIter_ld47a40 it = group.field_0x10.Records(); it.FindLive(); ++it.it)
                    UpdateShape(self, groups, (*it.it)->shape, time);
                fn_7100c78914(&group);
            }

            const bool pending = groups->field_0x58;
            groups->field_0x58 = false;
            // The array at +0x90, outside the groups.
            for (UnkRecordIter_ld47a40 it = groups->field_0x90.Records(); it.FindLive(); ++it.it)
                UpdateShape(self, groups, (*it.it)->shape, time);
            groups->field_0x58 = pending;
            if (pending)
                fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(groups));

            fn_7100d49508(self, time);
        }
    }
    self->updating = false;
}
