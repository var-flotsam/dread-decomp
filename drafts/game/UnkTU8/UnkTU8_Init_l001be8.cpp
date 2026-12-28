// Unit 8 of tools/tu_map.py (no name hint): sets up the unit's first global, a palette of packed RGBA
// colours (one of them a darkened copy of another) followed by its default settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkColor4f {
    f32 r, g, b, a;
};

struct UnkColorBytes4f {
    f32 r, g, b, a;
};

u32 fn_7100002c40(const UnkColor4f* c);
UnkColorBytes4f fn_7100002c00(u32 packed);

struct UnkTU8First {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    u8 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
    u32 field_0x5c;
    u32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    u8 field_0x74;
    f32 field_0x78;
    f32 field_0x7c;
    f32 field_0x80;
    f32 field_0x84;
    f32 field_0x88;
};
static_assert(__builtin_offsetof(UnkTU8First, field_0x88) == 0x88, "layout");

inline UnkColor4f MakeColor(f32 r, f32 g, f32 b, f32 a) {
    UnkColor4f c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}

// Unpacks four bytes (r lowest) into a float colour, each channel scaled by 1/255.
inline UnkColor4f ColorFromPacked(u32 packed) {
    const f32 scale = 1.0f / 255.0f;
    UnkColor4f c;
    c.r = (f32)(packed & 0xff) * scale;
    c.g = (f32)((packed >> 8) & 0xff) * scale;
    c.b = (f32)((packed >> 16) & 0xff) * scale;
    c.a = (f32)(packed >> 24) * scale;
    return c;
}

// Moves one channel by delta, kept within [0, 1].
inline void ShiftChannel(f32& channel, f32 delta) {
    channel += delta;
    if (channel < 0.0f) {
        channel = 0.0f;
    } else if (channel > 1.0f) {
        channel = 1.0f;
    }
}

void fn_7100001be8(UnkTU8First* self) {
    self->field_0x38 = 0.0f;
    self->field_0x3c = 6.0f;
    self->field_0x40 = 0.0f;
    self->field_0x44 = 0.0f;
    self->field_0x50 = 0;
    self->field_0x48 = 1.0f;
    self->field_0x4c = 2.5f;
    self->field_0x6c = 0.0f;
    self->field_0x70 = 0.0f;
    self->field_0x64 = 0.0f;
    self->field_0x68 = 0.0f;
    self->field_0x78 = 0.0f;
    self->field_0x7c = 0.0f;
    self->field_0x80 = 0.0f;
    self->field_0x84 = 0.0f;

    {
        UnkColor4f base = MakeColor(0.267f, 0.282f, 0.396f, 1.0f);
        UnkColor4f light = MakeColor(0.925f, 0.945f, 0.957f, 1.0f);
        UnkColor4f shadow = MakeColor(0.09f, 0.106f, 0.157f, 0.0f);
        self->field_0x14 = self->field_0x18 = self->field_0x1c = fn_7100002c40(&base);
        self->field_0x24 = fn_7100002c40(&light);
        self->field_0x20 = fn_7100002c40(&shadow);
    }
    {
        UnkColor4f dark;
        UnkColor4f first = MakeColor(0.161f, 0.188f, 0.204f, 1.0f);
        UnkColor4f second = MakeColor(0.239f, 0.259f, 0.275f, 1.0f);
        UnkColor4f third = MakeColor(0.549f, 0.565f, 0.576f, 0.784f);

        UnkColorBytes4f shadow = fn_7100002c00(self->field_0x20);
        dark.r = shadow.r;
        dark.g = shadow.g;
        dark.b = shadow.b;
        dark.a = shadow.a;
        ShiftChannel(dark.r, -0.0225f);
        ShiftChannel(dark.g, -0.0225f);
        ShiftChannel(dark.b, -0.0225f);
        dark = ColorFromPacked(fn_7100002c40(&dark));

        self->field_0x0 = fn_7100002c40(&first);
        self->field_0x4 = self->field_0x8 = fn_7100002c40(&second);
        self->field_0x10 = fn_7100002c40(&third);
        self->field_0xc = fn_7100002c40(&dark);
    }
    {
        UnkColor4f accent = MakeColor(166.0f / 255.0f, 0.0f, 11.0f / 255.0f, 1.0f);
        UnkColor4f highlight = MakeColor(206.0f / 255.0f, 40.0f / 255.0f, 51.0f / 255.0f, 1.0f);
        self->field_0x28 = fn_7100002c40(&accent);
        self->field_0x2c = fn_7100002c40(&highlight);
    }

    self->field_0x54 = 0;
    self->field_0x58 = 1;
    self->field_0x5c = 2;
    self->field_0x60 = 3;
    self->field_0x64 = 0.0f;
    self->field_0x68 = 0.0f;
    self->field_0x6c = 0.0f;
    self->field_0x70 = 0.0f;
    self->field_0x30 = self->field_0x20;
    self->field_0x34 = self->field_0x24;
    self->field_0x78 = 1.0f;
    self->field_0x7c = 1.0f;
    self->field_0x80 = 1.0f;
    self->field_0x84 = 1.0f;
    self->field_0x74 = 0;
    self->field_0x88 = 8.0f;
}
