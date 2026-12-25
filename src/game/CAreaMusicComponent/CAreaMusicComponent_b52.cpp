// Unit 1142 (tools/tu_map.py; hint CAreaMusicComponent): after the base step, unless the owner's flag at
// +0x1b5 is set, asks the music manager (g_unk_71726bc560, created on first use, game/sound/CMusicManager.h)
// for fn_7100fd7b44 with the values 10 and 8 and the component's fade time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CAreaSoundComponent.h"
#include "game/CBossAIComponent.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"
#include "game/UnkMask.h"

struct UnkAreaMusicOwner {
    u8 unk_0x0[0x1b5];
    u8 field_0x1b5;
};
struct UnkAreaMusicComponent {
    u8 unk_0x0[0x30];
    UnkAreaMusicOwner* field_0x30;
    u8 unk_0x38[0xad8 - 0x38];
    f32 fExitFadeOut;
};

void CAreaMusicComponent_SendExitFadeOutToMusicManager(UnkAreaMusicComponent* self, void* arg) {
    fn_7100718388(self, arg);
    if (self->field_0x30->field_0x1b5) return;
    void* instance = g_unk_71726bc560;
    if (!instance) {
        instance = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(instance);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(instance);
    }
    f32 time = self->fExitFadeOut;
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(instance), UnkMask(10), UnkMask(8), time);
}
