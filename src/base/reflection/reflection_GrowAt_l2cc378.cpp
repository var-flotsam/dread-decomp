// Unit 395 (base::reflection): the element at an index of an array of 16-byte records, growing the array up
// to it with default records: CRntVector::GrowAt written out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkArrayFill.h"
#include "types.h"

// Four numbers; the last three are -1 when they are not set.
struct UnkRecord_l2cc378 {
    f32 field_0x0 = 0.0f;
    f32 field_0x4 = -1.0f;
    f32 field_0x8 = -1.0f;
    f32 field_0xc = -1.0f;

    ~UnkRecord_l2cc378() {}
};
static_assert(sizeof(UnkRecord_l2cc378) == 0x10, "layout");

UnkRecord_l2cc378* fn_71002cc378(base::global::CRntVector<UnkRecord_l2cc378>* self, u32 index) {
    if (self->grow_on_access && self->count <= index) {
        // First to the next multiple of the step, then to exactly index + 1 records.
        u32 cap = self->capacity;
        if (cap <= index && self->step != 0) {
            u32 grown = (index / self->step + 1) * self->step;
            if (cap < grown) {
                self->Reserve(grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            self->Reserve(n);
        FillTo(self, n);
    }
    return &self->data[index];
}
