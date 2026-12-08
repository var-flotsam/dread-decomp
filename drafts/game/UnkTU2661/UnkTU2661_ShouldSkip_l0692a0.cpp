// Unit 2661 (CCutscene::CTunableCutscene): decides whether the cutscene's take has played out (or may be
// cut), from the cutscene manager, the mode flags and the take's timing. Names and layouts are placeholders.
#include "types.h"
#include "base/global/CFilePathStrId.h"
#include "game/CBossAIComponent.h"
#include "game/UnkModeFlags.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"

using base::global::CFilePathStrId;

// The game's completion count (src/game/UnkTU2553); called here on the game manager.
s32 fn_7100de9ae4(UnkGameManager* manager);

struct UnkTakeOwner {
    u8 pad_0x0[0x1f8];
    void* field_0x1f8;
};

struct UnkTunableCutscene {
    u8 pad_0x0[0x6c];
    f32 field_0x6c;
    u8 pad_0x70[0x4];
    bool field_0x74;
    u8 pad_0x75[0x118 - 0x75];
    f32 field_0x118;
    u8 pad_0x11c[0x2f8 - 0x11c];
    UnkTakeOwner* field_0x2f8;
    u8 pad_0x300[0x10];
    CFilePathStrId field_0x310;
    u8 pad_0x318[0x4b0 - 0x318];
    s32 field_0x4b0;
    u8 pad_0x4b4[0x4];
    s32 field_0x4b8;
    f32 field_0x4bc;
    u8 pad_0x4c0[0x4];
    f32 field_0x4c4;
};
static_assert(__builtin_offsetof(UnkTunableCutscene, field_0x310) == 0x310, "field_0x310");
static_assert(__builtin_offsetof(UnkTunableCutscene, field_0x4c4) == 0x4c4, "field_0x4c4");

struct UnkCutscenePlayer {
    u8 pad_0x0[0xb10];
    u8 field_0xb10;
};

bool fn_7100dcdd0c(UnkModeFlags* flags, UnkTunableCutscene* cutscene);

static inline bool IsNear(f32 value, f32 target) {
    return value + 0.001f >= target && value - 0.001f <= target;
}

bool fn_71010692a0(UnkTunableCutscene* self, bool force) {
    UnkCutscenePlayer* player = static_cast<UnkCutscenePlayer*>(g_unk_7101d47330);
    bool done = false;
    if (force || self->field_0x4b0 == 2) {
        if (self->field_0x74) {
            CFilePathStrId path(self->field_0x310);
            done = fn_71011986e0(player, &path) || fn_7100de9ae4(g_unk_7101d47310) ||
                   player->field_0xb10 != 0;
        } else {
            done = player->field_0xb10 != 0;
        }
        if (force || self->field_0x4b0 == 2) {
            if (g_unk_71726bc570->field_0xb8)
                done = fn_7100dcdd0c(g_unk_71726bc570, self);
        }
    }

    if (!force) {
        f32 time = self->field_0x118 * (f32)self->field_0x4b8 - self->field_0x4bc;
        if (time - self->field_0x4c4 > 0.03333f) {
            f32 end = self->field_0x6c;
            done = done & (IsNear(end, -1.0f) || time > end + end * 0.1f);
        } else {
            done = done && !IsNear(time, 0.0f) && self->field_0x2f8->field_0x1f8 != nullptr;
        }
    }
    return done;
}
