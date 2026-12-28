// CCreditsMode::CTunableCredits unit: starts the credits for a mode name. Loads the credits text, resets the
// state, sets up the camera and the music, and sets flags for INGAME / MAINMENU.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMask.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2725.h"
#include "game/UnkTU2733.h"
#include "game/malloc.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_7172a0b6a0;
void fn_7101184c9c(void* self);
void fn_71011849c8(CCameraComponent* self);

struct UnkWeakRef_l184708 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* object;  // 0x10
};

struct UnkCredits_l184708 {
    u8 pad_0x0[0x3a];
    u8 field_0x3a;
    u8 pad_0x3b;
    u8 field_0x3c;
    u8 pad_0x3d[0x13];
    u32 field_0x50;
    u32 field_0x54;
    u64 field_0x58;
    u8 pad_0x60[0x20];
    u32 field_0x80;
    u32 field_0x84;
    u32 field_0x88;
    u8 pad_0x8c[0xa70 - 0x8c];
    UnkWeakRef_l184708* field_0xa70;
    u8 pad_0xa78[9];
    u8 field_0xa81;
};
static_assert(__builtin_offsetof(UnkCredits_l184708, field_0xa81) == 0xa81, "UnkCredits_l184708 layout");

void fn_7101184708(UnkCredits_l184708* self, base::global::CRntString* mode) {
    fn_7100132aa0(true);
    reinterpret_cast<void (*)(char*, void*)>(fn_71011867ec)(reinterpret_cast<char*>(self), mode);

    f32 zero = 0.0f;
    fn_7100219294(g_unk_7101d47300, 0x1bfe5fabd24ae2a0, &zero, 2);
    fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172a0b6a0);

    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    fn_710119cb44(language, "system/localization/credits.txt", true);

    UnkWeakRef_l184708* ref = self->field_0xa70;
    self->field_0x3a = 0;
    self->field_0x3c = true;
    self->field_0x84 = 0;
    if (ref && ref->object)
        fn_71011cdce8(ref->object, false);
    self->field_0x50 = 0;
    self->field_0x54 = 0x11;
    self->field_0x58 = 0;
    self->field_0x80 = 0;
    self->field_0x88 = 0;

    UnkGameManager* manager = g_unk_7101d47310;
    CCameraComponent* holder = fn_7100defcec(manager);
    if (holder)
        fn_71011849c8(holder);
    else
        fn_7100df5e50(manager, "MainCamera");
    fn_7101184c9c(self);

    void* music = g_unk_71726bc560;
    if (!music) {
        music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(0xc), UnkMaskOf<UnkMusicMaskTag>::All(), 0.3f);

    base::math::Vector3 a(0.0f, 0.0f, 0.0f);
    base::math::Vector3 b(0.0f, 0.0f, 0.0f);
    fn_7101053968(&manager->field_0x1040, &a, &b, 1.0f, 1.0f, 0.0f);

    self->field_0x54 |= 0x10;
    if (CRntString_EqualsCString(mode, "INGAME"))
        self->field_0x54 |= 0x20;
    else
        CRntString_EqualsCString(mode, "MAINMENU");
    if (self->field_0xa81) {
        u32 flags = self->field_0x54 | 0x20;
        self->field_0xa81 = 0;
        self->field_0x54 = flags;
    }
}
