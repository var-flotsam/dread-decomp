// Unit 107 (0x710010d604-0x7100110c54, no reliable name; the 2D shapes of src/engine/SystemStartup.cpp): the boxes of a
// kd-tree builder (the box is in src/game_s7/fn_710010e470.cpp). fn_710010e364 sets the number of boxes in their array
// (constructing the new ones with fn_710010d604) and fn_710010ddc4 reads the array from a file: a count, then for each
// box a word and four floats.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntFile.h"
#include "game/UnkBoxVector_b0236.h"
#include "game/UnkTU107.h"
#include "types.h"

struct UnkRect_b0236 {
    f32 min_x, min_y, max_x, max_y;
    UnkRect_b0236(f32 a, f32 b, f32 c, f32 d) : min_x(a), min_y(b), max_x(c), max_y(d) {}
};

void fn_710010d640(UnkBox_b0236* box, u32 word, const UnkRect_b0236& rect);

// Sets the number of boxes: grows the array if needed and constructs the new ones.
void ResizeBoxVector(UnkBoxVector_b0236* self, u32 n) {
    self->Reserve(n);
    for (u32 i = self->count; i < n; ++i)
        fn_710010d604(&self->data[i]);
    self->count = n;
}

// Reads the boxes from a file.
bool ReadWordAndRectArrayFromFile(UnkBoxVector_b0236* self, base::global::CRntFile* file) {
    s32 n;
    CRntFile_Read(file, &n, 4, 1);
    self->Reserve(n);
    if (n >= 1) {
        for (s32 i = 0; i < n; ++i) {
            u32 word;
            f32 a, b, c, d;
            CRntFile_Read(file, &word, 4, 1);
            CRntFile_Read(file, &a, 4, 1);
            CRntFile_Read(file, &b, 4, 1);
            CRntFile_Read(file, &c, 4, 1);
            CRntFile_Read(file, &d, 4, 1);
            ResizeBoxVector(self, self->count + 1);
            u32 count = self->count;
            UnkBox_b0236* end = &self->data[count];
            UnkBox_b0236* last = count ? end - 1 : end;
            fn_710010d640(last, word, UnkRect_b0236(a, b, c, d));
        }
    }
    return true;
}
