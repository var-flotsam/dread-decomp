// CModelUpdaterComponent: passes a message's colour, clamped to be non-negative, to a parameter of
// the model.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/UnkTU253.h"
#include "types.h"

using base::math::CVector4D;

struct UnkName_l173bb8 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkColorMsg_l173bb8 {
    u8 pad_0x0[0x10];
    UnkName_l173bb8* name;
    u32 field_0x18;
    u32 field_0x1c;
    CVector4D color;
    u8 pad_0x30[0x4];
    f32 field_0x34;
};

static inline f32 UnkClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

struct UnkModelHolder_l173bb8 {
    u8 pad_0x0[0x138];
    void* model;

    void SetParameter(u64 hash, u32 index, const f32* value, u32 count, f32 f) {
        fn_71001c3040(model, hash, index, value, count, f);
    }
};

struct UnkModelUpdater_l173bb8 {
    u8 pad_0x0[0x50];
    UnkModelHolder_l173bb8* holder;
};

void fn_7101173bb8(UnkModelUpdater_l173bb8* self, const UnkColorMsg_l173bb8* msg) {
    UnkModelHolder_l173bb8* holder = self->holder;
    if (!holder)
        return;
    u64 hash = msg->name->hash;
    f32 r = msg->color.x, g = msg->color.y, b = msg->color.z, a = msg->color.w;
    f32 values[4] = {UnkClampPositive(r), UnkClampPositive(g), UnkClampPositive(b), UnkClampPositive(a)};
    holder->SetParameter(hash, msg->field_0x18, values, msg->field_0x1c, msg->field_0x34);
}
