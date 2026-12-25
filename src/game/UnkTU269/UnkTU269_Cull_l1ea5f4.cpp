// Unit 269: collects the boxes of a pool that a view sees, with the distinct models they draw, then steps
// those models by the frame's time and updates the ones that need the view.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU0.h"
#include "game/UnkTU211.h"
#include "types.h"

using base::math::CVector3D;

struct UnkFlagOwner;

// A model shared by several boxes.
struct UnkBoxModel_l1ea5f4 {
    u8 pad_0x0[0x78];
    UnkFlagOwner* animation;  // 0x78
};

struct UnkBox_l1ea5f4 {
    UnkBoxModel_l1ea5f4* model;
    u8 pad_0x8[0x48];
    f32 radius;  // 0x50
    u8 pad_0x54[0xc];
    CVector3D center;  // 0x60
};

struct UnkView_l1ea5f4 {
    u8 pad_0x0[0xb4];
    u8 matrix[0x40];  // 0xb4
};

// The models of the boxes seen, each once.
struct UnkModelSet_l1ea5f4 {
    UnkBoxModel_l1ea5f4* models[100];
    u32 count;

    void Clear() {
        for (u32 i = 0; i < count; ++i)
            models[i] = nullptr;
        count = 0;
    }

    bool Contains(const UnkBoxModel_l1ea5f4* model) const {
        for (u32 i = 0; i < count; ++i)
            if (models[i] == model)
                return true;
        return false;
    }

    void Add(UnkBoxModel_l1ea5f4* model) {
        if (count < 99 && !Contains(model)) {
            models[count] = model;
            ++count;
        }
    }
};

struct UnkBoxPool_l1ea5f4 {
    u8 pad_0x0[0x8];
    bool enabled;  // 0x8
    u8 pad_0x9[0xa807];
    UnkBox_l1ea5f4* seen[0x100];   // 0xa810
    UnkBox_l1ea5f4* boxes[0x100];  // 0xb010
    u8 pad_0xb810[0x4];
    u32 seen_count;               // 0xb814
    u32 box_count;                // 0xb818
    bool locked;                  // 0xb81c: the lists stay as they are
    UnkModelSet_l1ea5f4 models;   // 0xb820
};
static_assert(__builtin_offsetof(UnkBoxPool_l1ea5f4, models) == 0xb820, "UnkBoxPool_l1ea5f4 layout");
static_assert(sizeof(UnkModelSet_l1ea5f4) == 0x328, "UnkModelSet_l1ea5f4 layout");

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
        UnkBox_l1ea5f4* box = self->boxes[i];
        if (!fn_71001b9f68(view, box->center.x, box->center.y, box->center.z, box->radius))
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
            UnkBoxModel_l1ea5f4* model = self->models.models[i];
            fn_7100192f6c(reinterpret_cast<char*>(model->animation), step, false);
            UnkFlagOwner* animation = model->animation;
            if (animation && fn_71001932dc(animation))
                fn_71001931dc(animation, static_cast<UnkView_l1ea5f4*>(view)->matrix);
        }
    }
}
