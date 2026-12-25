// Unit 1159: advances a sprite-sheet animation by dt and writes the cell and size into the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBBElement_b218.h"
#include "types.h"

struct UnkSpriteAnim {
    u64 field_0x0;
    u32 field_0x8;  // frame count
    u32 field_0xc;  // first frame
    u32 field_0x10;
    bool field_0x14;  // loops
    u8 pad_0x15[3];
    s32 field_0x18;
    s32 field_0x1c;
    f32 field_0x20;  // frame rate scale
};

struct UnkSpriteTarget {
    u8 pad_0x0[0x20];
    u8 field_0x20;
    u8 field_0x21;
    u8 field_0x22;
    u8 field_0x23;
};

struct UnkSpritePlayer;
typedef bool (*UnkSpriteEndFn)(void* ctx, UnkSpritePlayer* player, UnkSpriteAnim* anim);

struct UnkSpritePlayer {
    u8 pad_0x0[0x18];
    UnkSpriteTarget* field_0x18;
    u8 pad_0x20[0x30];
    UnkSpriteAnim* field_0x50;  // default animation
    UnkSpriteAnim* field_0x58;  // current animation
    f32 field_0x60;             // time
    f32 field_0x64;             // speed
    u8 pad_0x68[4];
    f32 field_0x6c;
    f32 field_0x70;
    u8 pad_0x74[0x44];
    f32 field_0xb8;
    u8 pad_0xbc[0x20];
    u32 field_0xdc;  // columns
    u32 field_0xe0;  // rows
    u8 pad_0xe4[4];
    void* field_0xe8;
    UnkSpriteEndFn field_0xf0;
};

static inline bool IsNearlyOne(f32 v) {
    return v - 0.001f <= 1.0f && v + 0.001f >= 1.0f;
}

// The element's sprite-animation members, which UnkBBElement_b218.h does not name yet.
void fn_7100744fb0(UnkBBElement_b218* element, f32 dt) {
    UnkSpritePlayer* self = reinterpret_cast<UnkSpritePlayer*>(element);
    UnkSpriteAnim* anim = self->field_0x58;
    if (anim == nullptr)
        return;

    f32 width = (f32)anim->field_0x18;
    f32 height = (f32)anim->field_0x1c;
    if (!(IsNearlyOne(self->field_0x6c) && IsNearlyOne(self->field_0x70))) {
        width = width * self->field_0x6c;
        height = height * self->field_0x70;
    }
    f32 scale = self->field_0xb8;
    if (!IsNearlyOne(scale)) {
        width = width * scale;
        height = height * scale;
    }
    self->field_0x18->field_0x22 = (s32)width;
    self->field_0x18->field_0x23 = (s32)height;

    anim = self->field_0x58;
    self->field_0x60 += anim->field_0x20 * dt * self->field_0x64;
    f32 duration = (f32)anim->field_0x8 / 30.0f;
    if (!anim->field_0x14) {
        if (self->field_0x60 > duration) {
            self->field_0x60 = duration;
            if (self->field_0xf0 == nullptr || !self->field_0xf0(self->field_0xe8, self, anim)) {
                UnkSpriteAnim* next = self->field_0x50;
                if (next != nullptr) {
                    UnkSpriteAnim* cur = self->field_0x58;
                    if (cur == nullptr || cur->field_0x0 != next->field_0x0) {
                        self->field_0x58 = next;
                        self->field_0x60 = 0.0f;
                    }
                }
            }
        }
    } else {
        while (self->field_0x60 > duration)
            self->field_0x60 -= duration;
    }

    u32 frame = (u32)(self->field_0x60 * 30.0f);
    anim = self->field_0x58;
    u32 count = anim->field_0x8;
    self->field_0x18->field_0x20 = (frame < count ? frame : count - 1) + anim->field_0xc;
    self->field_0x18->field_0x21 = self->field_0x58->field_0x10;

    while (self->field_0x18->field_0x20 >= self->field_0xdc) {
        self->field_0x18->field_0x20 -= self->field_0xdc;
        self->field_0x18->field_0x21++;
        if (self->field_0x18->field_0x21 >= self->field_0xe0)
            self->field_0x18->field_0x21 = 0;
    }
}
