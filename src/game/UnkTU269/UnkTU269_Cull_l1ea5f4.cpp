// Unit 269: collects the boxes of a pool that a view sees, with the distinct models they draw, then steps
// those models by the frame's time and updates the ones that need the view.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoxPool_l1ea5f4.h"
#include "game/UnkTU0.h"
#include "game/UnkTU211.h"
#include "types.h"

struct UnkView_l1ea5f4 {
    u8 pad_0x0[0xb4];
    u8 matrix[0x40];  // 0xb4
};

struct UnkFrameTimer_l1ea5f4 {
    u8 pad_0x0[0x30];
    f32 step;  // 0x30
};

// Whether the view sees a sphere.
bool fn_71001b9f68(const void* view, f32 x, f32 y, f32 z, f32 radius);
bool fn_71001932dc(UnkFlagOwner* self);
void fn_71001931dc(UnkFlagOwner* self, const void* matrix);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001ea5f4(UnkBoxPool_l1ea5f4* self, void* view) {
    if (self->locked)
        return;
    self->seen_count = 0;
    self->models.Clear();
    if (!self->enabled || self->box_count == 0)
        return;

    for (u32 i = 0; i < self->box_count; ++i) {
        UnkBoxEntry269* box = self->boxes[i];
        if (!fn_71001b9f68(view, box->sphere.pos.x, box->sphere.pos.y, box->sphere.pos.z, box->sphere.radius))
            continue;
        self->seen[self->seen_count] = box;
        ++self->seen_count;
        if (box->model)
            self->models.Add(box->model);
    }

    const f32 step = reinterpret_cast<const UnkFrameTimer_l1ea5f4*>(g_unk_7101d47328)->step;
    const u32 model_count = self->models.count;
    if (step > 0.001f && model_count != 0) {
        for (u32 i = 0; i < self->models.count; ++i) {
            UnkBoxModel269* model = self->models.models[i];
            fn_7100192f6c(reinterpret_cast<char*>(model->animation), step, false);
            UnkFlagOwner* animation = model->animation;
            if (animation && fn_71001932dc(animation))
                fn_71001931dc(animation, static_cast<UnkView_l1ea5f4*>(view)->matrix);
        }
    }
}
