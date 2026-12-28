// Unit 2661 (CCutscene::CTunableCutscene): whether the cutscene may be skipped: by what the player has seen
// (or the active mode), and, unless forced, by the take's timing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/math/IsNear.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2661.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::global::CFilePathStrId;

// The game's completion count (src/game/UnkTU2553); called on the game manager, which it does not read.
s32 fn_7100de9ae4(UnkGameManager* manager);

struct UnkTakeOwner_l0692a0 {
    u8 pad_0x0[0x1f8];
    void* field_0x1f8;
};

struct UnkTunableCutscene_l0692a0 {
    u8 pad_0x0[0x6c];
    f32 field_0x6c;
    u8 pad_0x70[0x4];
    bool field_0x74;
    u8 pad_0x75[0x118 - 0x75];
    f32 field_0x118;
    u8 pad_0x11c[0x2f8 - 0x11c];
    UnkTakeOwner_l0692a0* field_0x2f8;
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
static_assert(__builtin_offsetof(UnkTunableCutscene_l0692a0, field_0x310) == 0x310, "field_0x310");
static_assert(__builtin_offsetof(UnkTunableCutscene_l0692a0, field_0x4c4) == 0x4c4, "field_0x4c4");

struct UnkCutscenePlayer_l0692a0 {
    u8 pad_0x0[0xb10];
    u8 field_0xb10;
};

struct UnkSurvivalConfiguration_dcdd0c;
struct UnkSurvivalObject_dcdd0c;
bool fn_7100dcdd0c(UnkSurvivalConfiguration_dcdd0c* self, UnkSurvivalObject_dcdd0c* object);

bool fn_71010692a0(UnkAccessPointTarget_ovb0085* target, bool force) {
    UnkTunableCutscene_l0692a0* self = reinterpret_cast<UnkTunableCutscene_l0692a0*>(target);
    UnkCutscenePlayer_l0692a0* player = static_cast<UnkCutscenePlayer_l0692a0*>(g_unk_7101d47330);
    bool done = false;
    if (force || self->field_0x4b0 == 2) {
        if (self->field_0x74) {
            CFilePathStrId path(self->field_0x310);
            done = fn_71011986e0(player, &path) || fn_7100de9ae4(g_unk_7101d47310) || player->field_0xb10 != 0;
        } else {
            done = player->field_0xb10 != 0;
        }
        if ((force || self->field_0x4b0 == 2) && g_unk_71726bc570->field_0xb8)
            done = fn_7100dcdd0c(reinterpret_cast<UnkSurvivalConfiguration_dcdd0c*>(g_unk_71726bc570),
                                 reinterpret_cast<UnkSurvivalObject_dcdd0c*>(self));
    }
    if (!force) {
        f32 time = self->field_0x118 * (f32)self->field_0x4b8 - self->field_0x4bc;
        if (time - self->field_0x4c4 > 0.03333f) {
            // Past the first frame: the take has no end time, or is well past it.
            done &= IsNear(self->field_0x6c, -1.0f) || time > self->field_0x6c + self->field_0x6c * 0.1f;
        } else {
            done = done && !IsNear(time, 0.0f) && self->field_0x2f8->field_0x1f8 != nullptr;
        }
    }
    return done;
}
