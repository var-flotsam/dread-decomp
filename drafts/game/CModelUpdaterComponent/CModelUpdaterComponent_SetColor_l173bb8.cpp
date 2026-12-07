// CModelUpdaterComponent: forwards a message's colour (clamped non-negative) to the model's
// material parameter. Names and layouts are placeholders.
#include "game/UnkTU253.h"
#include "base/math/CVector4D.h"
#include "types.h"

using base::math::CVector4D;

struct UnkHashHolder_l173bb8 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkColorMsg_l173bb8 {
    u8 pad_0x0[0x10];
    UnkHashHolder_l173bb8* name;
    u8 pad_0x18[0x0];
    u32 field_0x18;
    u32 field_0x1c;
    CVector4D color;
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

static inline f32 UnkClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

static inline CVector4D UnkClampColor(const CVector4D* v) {
    CVector4D c;
    c.x = UnkClampPositive(v->x);
    c.y = UnkClampPositive(v->y);
    c.z = UnkClampPositive(v->z);
    c.w = UnkClampPositive(v->w);
    return c;
}

void fn_7101173bb8(UnkModelUpdater_l173bb8* self, UnkColorMsg_l173bb8* msg) {
    if (!self->holder)
        return;
    CVector4D c = UnkClampColor(&msg->color);
    const f32* values = &c.x;
    fn_71001c3040(self->holder->model, msg->name->hash, msg->field_0x18, values, msg->field_0x1c,
                  msg->field_0x34);
}
