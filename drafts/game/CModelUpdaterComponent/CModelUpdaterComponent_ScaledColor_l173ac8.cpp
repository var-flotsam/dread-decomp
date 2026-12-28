// CModelUpdaterComponent: scales a message's colour by its intensity (alpha untouched), clamps it
// non-negative and forwards it, either per named slot or to the whole holder.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSlots.h"
#include "game/UnkTU127.h"
#include "types.h"

using base::color::CColor4F;

struct UnkHashHolder_l173ac8 {
    u8 pad_0x0[0x18];
    u32 slotCount;
    u8 pad_0x1c[0x14];
    u64 hash;
};

struct UnkColorMsg_l173ac8 {
    u8 pad_0x0[0x10];
    UnkHashHolder_l173ac8* name;
    u32 field_0x18;
    u32 field_0x1c;
    f32 r;
    f32 g;
    f32 b;
    f32 a;
    f32 intensity;
};

struct UnkModelHolder_l173ac8 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;
};

struct UnkModelUpdater_l173ac8 {
    u8 pad_0x0[0x50];
    UnkModelHolder_l173ac8* holder;
};

static inline f32 UnkClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

static inline CColor4F UnkScaledColor(const UnkColorMsg_l173ac8* msg) {
    f32 s = msg->intensity;
    return CColor4F(UnkClampPositive(s * msg->r), UnkClampPositive(msg->g * s),
                    UnkClampPositive(msg->b * s), UnkClampPositive(msg->a));
}

void fn_7101173ac8(UnkModelUpdater_l173ac8* self, UnkColorMsg_l173ac8* msg) {
    UnkModelHolder_l173ac8* holder = self->holder;
    if (!holder)
        return;
    u32 kind = msg->field_0x18;
    if (msg->name->slotCount == 0) {
        CColor4F c = UnkScaledColor(msg);
        fn_71001436f4((UnkStruct_71001436f4*)holder, kind, (const base::math::CVector4D*)&c,
                      msg->field_0x1c);
        return;
    }
    CColor4F c = UnkScaledColor(msg);
    fn_71001c28f8(holder->slots, msg->name->hash, kind, &c, msg->field_0x1c);
}
