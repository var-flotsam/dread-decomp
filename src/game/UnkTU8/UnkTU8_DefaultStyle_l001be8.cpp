// Unit 8 of tools/tu_map.py (no name hint): sets up the unit's first global, a palette of packed RGBA colours (one
// of them a darkened copy of another) followed by its default settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "types.h"

struct UnkColor4f {
    f32 r, g, b, a;
};

struct UnkColorBytes4f {
    f32 r, g, b, a;
};

u32 fn_7100002c40(const UnkColor4f* c);
UnkColorBytes4f fn_7100002c00(u32 packed);

static inline UnkColor4f MakeColor(f32 r, f32 g, f32 b, f32 a) {
    UnkColor4f c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}

// Sets a colour from four packed bytes (r lowest), each channel scaled by 1/255.
static inline void SetFromPacked(UnkColor4f& c, u32 packed) {
    const f32 scale = 1.0f / 255.0f;
    c.r = (f32)(packed & 0xff) * scale;
    c.g = (f32)((packed >> 8) & 0xff) * scale;
    c.b = (f32)((packed >> 16) & 0xff) * scale;
    c.a = (f32)(packed >> 24) * scale;
}

// Moves one channel by delta, kept within [0, 1].
static inline void ShiftChannel(f32& channel, f32 delta) {
    channel += delta;
    if (channel < 0.0f)
        channel = 0.0f;
    else if (channel > 1.0f)
        channel = 1.0f;
}

struct UnkTU8Vec2 {
    f32 x, y;
    UnkTU8Vec2() : x(0.0f), y(0.0f) {}
    UnkTU8Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
};

struct UnkTU8Vec4 {
    f32 x, y, z, w;
    UnkTU8Vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    UnkTU8Vec4(f32 x_, f32 y_, f32 z_, f32 w_) : x(x_), y(y_), z(z_), w(w_) {}
};

struct UnkTU8First {
    u32 colors[14];
    UnkTU8Vec2 field_0x38;
    UnkTU8Vec2 field_0x40;
    f32 field_0x48;
    f32 field_0x4c;
    bool field_0x50;
    u32 field_0x54[4];
    UnkTU8Vec4 field_0x64;
    bool field_0x74;
    UnkTU8Vec4 field_0x78;
    f32 field_0x88;

    UnkTU8First() {
        field_0x38 = UnkTU8Vec2(0.0f, 6.0f);
        field_0x40 = UnkTU8Vec2(0.0f, 0.0f);
        field_0x48 = 1.0f;
        field_0x4c = 2.5f;
        field_0x50 = false;
    }
};
static_assert(sizeof(UnkTU8First) == 0x8c, "UnkTU8First");

void fn_7100001be8(UnkTU8First* self) {
    new (self) UnkTU8First;
    {
        UnkColor4f base = MakeColor(0.267f, 0.282f, 0.396f, 1.0f);
        UnkColor4f light = MakeColor(0.925f, 0.945f, 0.957f, 1.0f);
        UnkColor4f shadow = MakeColor(0.09f, 0.106f, 0.157f, 0.0f);
        self->colors[7] = self->colors[6] = self->colors[5] = fn_7100002c40(&base);
        self->colors[9] = fn_7100002c40(&light);
        self->colors[8] = fn_7100002c40(&shadow);
    }
    {
        UnkColor4f dark;
        UnkColor4f first = MakeColor(0.161f, 0.188f, 0.204f, 1.0f);
        UnkColor4f second = MakeColor(0.239f, 0.259f, 0.275f, 1.0f);
        UnkColor4f third = MakeColor(0.549f, 0.565f, 0.576f, 0.784f);

        UnkColorBytes4f shadow = fn_7100002c00(self->colors[8]);
        dark = MakeColor(shadow.r, shadow.g, shadow.b, shadow.a);
        ShiftChannel(dark.r, -0.0225f);
        ShiftChannel(dark.g, -0.0225f);
        ShiftChannel(dark.b, -0.0225f);
        SetFromPacked(dark, fn_7100002c40(&dark));

        self->colors[0] = fn_7100002c40(&first);
        self->colors[1] = self->colors[2] = fn_7100002c40(&second);
        self->colors[4] = fn_7100002c40(&third);
        self->colors[3] = fn_7100002c40(&dark);
    }
    {
        UnkColor4f accent;
        UnkColor4f highlight;
        SetFromPacked(accent, 0xff0b00a6);
        SetFromPacked(highlight, 0xff3328ce);
        self->colors[10] = fn_7100002c40(&accent);
        self->colors[11] = fn_7100002c40(&highlight);
    }
    self->colors[12] = self->colors[8];
    self->colors[13] = self->colors[9];

    self->field_0x54[0] = 0;
    self->field_0x54[1] = 1;
    self->field_0x54[2] = 2;
    self->field_0x54[3] = 3;
    self->field_0x64 = UnkTU8Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    self->field_0x74 = false;
    self->field_0x78 = UnkTU8Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    self->field_0x88 = 8.0f;
}
