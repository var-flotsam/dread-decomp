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
    CColor4F color;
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

inline f32 UnkClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

inline CColor4F UnkNonNegative(const CColor4F& color) {
    CColor4F out;
    out.r = UnkClampPositive(color.r);
    out.g = UnkClampPositive(color.g);
    out.b = UnkClampPositive(color.b);
    out.a = UnkClampPositive(color.a);
    return out;
}

inline CColor4F UnkScaledColor(const UnkColorMsg_l173ac8* msg) {
    return UnkNonNegative(CColor4F(msg->color.r * msg->intensity, msg->color.g * msg->intensity,
                                   msg->color.b * msg->intensity, msg->color.a));
}

inline void UnkSendToSlot(UnkModelHolder_l173ac8* holder, u64 hash, u32 kind, const CColor4F& color,
                          u32 mode) {
    fn_71001c28f8(holder->slots, hash, kind, &color, mode);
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
    UnkSendToSlot(holder, msg->name->hash, kind, UnkScaledColor(msg), msg->field_0x1c);
}
