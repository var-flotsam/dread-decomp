// CModelUpdaterComponent: forwards a message's colour (clamped non-negative) to the model's
// material parameter. Names and layouts are placeholders.
#include "game/UnkTU253.h"
#include "types.h"

struct UnkHashHolder_l173bb8 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkColorMsg_l173bb8 {
    u8 pad_0x0[0x10];
    UnkHashHolder_l173bb8* name;
    u32 field_0x18;
    u32 field_0x1c;
    f32 r;
    f32 g;
    f32 b;
    f32 a;
    u8 pad_0x30[0x4];
    f32 field_0x34;
};

struct UnkModelHolder_l173bb8 {
    u8 pad_0x0[0x138];
    void* model;
};

struct UnkModelUpdater_l173bb8 {
    u8 pad_0x0[0x50];
    UnkModelHolder_l173bb8* holder;
};

static inline f32 NonNegative(f32 x) { return x <= 0.0f ? 0.0f : x; }

void fn_7101173bb8(UnkModelUpdater_l173bb8* self, UnkColorMsg_l173bb8* msg) {
    if (!self->holder)
        return;
    f32 r = msg->r, g = msg->g, b = msg->b, a = msg->a;
    u64 hash = msg->name->hash;
    u32 index = msg->field_0x18;
    f32 values[4] = {NonNegative(r), NonNegative(g), NonNegative(b), NonNegative(a)};
    fn_71001c3040(self->holder->model, hash, index, values, msg->field_0x1c, msg->field_0x34);
}
