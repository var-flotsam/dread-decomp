// Unit 2596: when neither effect state is busy, hides the screen's display objects, picks the sprite
// named for the current index (state 0x10 with an effect started) or falls to state 0x40.
// Names and layouts are placeholders.
#include "../../../src/game_s7/UnkGuiS7.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2596.h"
#include "game/UnkTU2656.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_0x128;

static inline UnkStruct_0x128* Music() {
    UnkStruct_0x128* m = g_unk_7101d47320;
    if (!m) {
        m = static_cast<UnkStruct_0x128*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(m);
        g_unk_7101d47320 = m;
    }
    return m;
}

struct UnkScreenReset_lf16e10 {
    u8 pad_0x0[0x5c];
    u32 state;  // 0x5c
    u32 index;  // 0x60
    u8 pad_0x64[4];
    const char* names[3];  // 0x68
    UnkGuiDisplayObject* objs[4];  // 0x80
    u8 pad_0xa0[0xa44 - 0xa0];
    s32 field_0xa44;
};
static_assert(__builtin_offsetof(UnkScreenReset_lf16e10, objs) == 0x80, "layout");
static_assert(__builtin_offsetof(UnkScreenReset_lf16e10, field_0xa44) == 0xa44, "layout");

struct UnkColorF_lf16e10 {
    f32 r, g, b, a;
};

void fn_7100f16e10(UnkScreenReset_lf16e10* self) {
    void* fx = &g_unk_7101d47310->field_0x1040;
    if (fn_7101053a98(fx))
        return;
    if (fn_7101053a7c(fx))
        return;
    for (int i = 0; i < 4; i++)
        fn_71011cdc30(self->objs[i], false);
    UnkGuiDisplayObject** others = reinterpret_cast<UnkGuiDisplayObject**>(g_unk_71729dc270);
    for (int i = 0; i < 7; i++)
        fn_71011cdc30(others[i], false);
    fn_7100f15ce0(0);
    if (fn_7100f00a24(Music(), 0x4e))
        fn_7100f011c4(Music(), 0x4e);
    const char* name = nullptr;
    if (self->index <= 2)
        name = self->names[self->index];
    if (name) {
        UnkGuiDisplayObject* obj = self->objs[3];
        fn_71011f8bdc(static_cast<UnkGuiSprite*>(obj), CStrId(name, true));
        self->index = self->index + 1;
        fn_71011cdc30(obj, true);
        UnkColorF_lf16e10 color = {1.0f, 1.0f, 1.0f, 1.0f};
        unk_gui::fn_71011cfc24(obj, reinterpret_cast<const unk_gui::UnkColor&>(color), true);
        base::math::Vector3 a;
        a.x = 0;
        a.y = 0;
        a.z = 0;
        base::math::Vector3 b;
        b.x = 0;
        b.y = 0;
        b.z = 0;
        fn_7101053968(fx, &a, &b, 0.5f, 1.0f, 0.0f);
        self->state = 0x10;
    } else {
        self->state = 0x40;
    }
    self->field_0xa44 = 0;
}
