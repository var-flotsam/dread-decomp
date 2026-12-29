// From unit 250 of tools/tu_map.py (0x71001bcbec-0x71001bd6ec, initialiser fn_71001bd660, no class
// hint): the per-frame source that src/game/UnkFrameMetrics.cpp reads (the object at +0x18 of its
// owner): a frame count, a 16-bit count and per-frame vectors with bounds checks.
// Holds fn_71001bcdf0 (takes a resource and reads its per-frame data), fn_71001bd628 and
// fn_71001bd5a8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkFrameSource.h"
#include "game/UnkTU224.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::math::CVector2D;

struct UnkFrameData {
    u8 pad_0x0[0x28];
    u64 field_0x28;
};

// The frame data's counts and one frame's values.
u32 fn_71001ab3bc(void* data);
u32 fn_71001ab35c(void* data);
u32 fn_71001ab37c(void* data);
u16 fn_71001ab39c(void* data);
s32 fn_71001ab44c(void* data);
void ReadSevenU16RecordFieldsAtIndex(void* data, u32 frame, u16* a, u16* b, u16* c, u16* d, s16* e, s16* f, u16* g);

// The arrays' element accessors (growing the array past its end).

// Takes `resource` (counted) and, when it is of kind 4, reads its frame data: the counts, and per
// frame two pairs of 16-bit values, a pair scaled by the counts at +0x90 and +0x94, a signed pair
// and one more value; the 16-bit count at +0x9c ends up the tallest extent.
// NON_MATCHING(minor): register allocation only: where the frame's top is the new highest, its
// height is loaded into w8 and copied to w9 (the original loads w9 and copies it to w8).
void fn_71001bcdf0(UnkFrameSource* self, UnkFrameResource* resource) {
    if (self->field_0x80) {
        self->field_0x98 = 0;
        self->field_0xd0.count = 0;
        self->field_0xa8.count = 0;
        self->field_0xf8.count = 0;
        self->field_0x120.count = 0;
    }
    if (self->field_0x78 != resource) {
        if (resource)
            ++resource->ref_count;
        UnkFrameResource* old = self->field_0x78;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        self->field_0x78 = resource;
    }
    if (!resource || resource->field_0x78 != 4)
        return;
    self->field_0x80 = resource->field_0x70;
    self->field_0x98 = fn_71001ab3bc(self->field_0x80);
    self->field_0x88 = static_cast<UnkFrameData*>(self->field_0x80)->field_0x28;
    self->field_0x90 = fn_71001ab35c(self->field_0x80);
    self->field_0x94 = fn_71001ab37c(self->field_0x80);
    self->field_0xa0 = fn_71001ab39c(self->field_0x80);
    self->field_0xa2 = fn_71001ab39c(self->field_0x80);
    self->field_0xa8.Resize(self->field_0x98);
    self->field_0xd0.Resize(self->field_0x98);
    self->field_0xf8.Resize(self->field_0x98);
    self->field_0x120.Resize(self->field_0x98);
    self->field_0x9c = 0;
    self->field_0x9e = 0;
    for (u32 i = 0; i < self->field_0x98; ++i) {
        u16 a = 0;
        u16 b = 0;
        u16 c = 0;
        u16 d = 0;
        s16 e = 0;
        s16 f = 0;
        u16 g = 0;
        ReadSevenU16RecordFieldsAtIndex(self->field_0x80, i, &a, &b, &c, &d, &e, &f, &g);
        if (i == 0) {
            self->field_0x9e = f;
            self->field_0x9c = d;
        } else {
            s16 extent;
            if (f > self->field_0x9e) {
                self->field_0x9e = f;
                extent = d;
            } else {
                extent = self->field_0x9e - f + d;
            }
            if (self->field_0x9c < extent)
                self->field_0x9c = extent;
        }
        *fn_710019cf9c(&self->field_0xa8, i) = UnkFramePair(c, d);
        *fn_710019cf9c(&self->field_0xd0, i) =
            UnkFramePair((f32)a / (f32)self->field_0x90, (f32)b / (f32)self->field_0x94);
        *fn_710019cf9c(&self->field_0xf8, i) = UnkFramePair(e, f);
        *fn_71000d4a50(&self->field_0x120, i) = g;
    }
    if (fn_71001ab44c(self->field_0x80) > 0)
        self->field_0x9c = fn_71001ab44c(self->field_0x80);
}

// The 16-bit count at +0x9c.
f32 fn_71001bd628(UnkFrameSource* self) {
    return self->field_0x9c;
}

// The vector at +0xa8 for `frame`; (0, the 16-bit count) past the last frame.
void fn_71001bd5a8(UnkFrameSource* self, u32 frame, CVector2D* out) {
    out->x = 0.0f;
    out->y = self->field_0x9c;
    if (frame < self->field_0x98) {
        const UnkFramePair& v = self->field_0xa8[frame];
        out->x = v.x;
        out->y = v.y;
    }
}
