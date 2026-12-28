// Unit 2596: when neither effect state is busy, hides the end screen's display objects, stops its video and
// shows the next of its named sprites (state 0x10 with a fade started), or goes on to state 0x40 when there is
// none left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkGuiS7.h"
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
using base::math::Vector3;

struct UnkVideoManager;

static inline UnkVideoManager* VideoManager() {
    UnkVideoManager* m = g_unk_7101d47320;
    if (!m) {
        m = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(m);
        g_unk_7101d47320 = m;
    }
    return m;
}

struct UnkEndScreen_lf16e10 {
    u8 pad_0x0[0x5c];
    u32 state;  // 0x5c
    u32 next;   // 0x60: the next sprite to show
    u8 pad_0x64[4];
    const char* names[3];             // 0x68
    UnkGuiDisplayObject* objects[4];  // 0x80
    u8 pad_0xa0[0xa44 - 0xa0];
    f32 timer;  // 0xa44
};
static_assert(__builtin_offsetof(UnkEndScreen_lf16e10, objects) == 0x80, "layout");
static_assert(__builtin_offsetof(UnkEndScreen_lf16e10, timer) == 0xa44, "layout");

struct UnkEndColor_lf16e10 {
    f32 r, g, b, a;
};

struct UnkRewardsMode_b0242;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100f16e10(UnkRewardsMode_b0242* mode) {
    UnkEndScreen_lf16e10* self = reinterpret_cast<UnkEndScreen_lf16e10*>(mode);
    void* effects = g_unk_7101d47310->field_0x1040;
    if (fn_7101053a98(effects) || fn_7101053a7c(effects))
        return;

    for (s32 i = 0; i < 4; i++)
        fn_71011cdc30(self->objects[i], false);
    for (s32 i = 0; i < 7; i++)
        fn_71011cdc30(static_cast<UnkGuiDisplayObject*>(g_unk_71729dc270[i]), false);
    fn_7100f15ce0(0);
    if (fn_7100f00a24(VideoManager(), 0x4e))
        fn_7100f011c4(VideoManager(), 0x4e);

    if (self->next > 2 || !self->names[self->next]) {
        self->state = 0x40;
    } else {
        const char* name = self->names[self->next];
        UnkGuiDisplayObject* sprite = self->objects[3];
        fn_71011f8bdc(static_cast<UnkGuiSprite*>(sprite), CStrId(name, true));
        self->next++;
        fn_71011cdc30(sprite, true);
        {
            UnkEndColor_lf16e10 white;
            white.r = 1.0f;
            white.g = 1.0f;
            white.b = 1.0f;
            white.a = 1.0f;
            unk_gui::fn_71011cfc24(sprite, reinterpret_cast<const unk_gui::UnkColor&>(white), true);
        }
        Vector3 from(0.0f, 0.0f, 0.0f);
        Vector3 to(0.0f, 0.0f, 0.0f);
        fn_7101053968(effects, &from, &to, 0.5f, 1.0f, 0.0f);
        self->state = 0x10;
    }
    self->timer = 0.0f;
}
