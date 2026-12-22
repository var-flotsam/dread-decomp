// Unit 2545: a results panel opens: it starts the effect player, mutes sound groups, fades the music and
// rumble, and shows the total time and a count in its labels. Names and layouts are placeholders.
#include <stdio.h>

#include "base/global/timeline/CEvent.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleChannels.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/CVector.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkHms.h"
#include "game/UnkMask.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU58.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

struct UnkWideStr_0x20;

void fn_7100108afc(UnkSoundMgr* manager, u32 kind, f32 time, f32 delay);
const u64* fn_7100ddb6b0(u32 kind, bool alternate);

struct UnkResultsText_ldd6328 {
    UnkGuiText text;
    explicit UnkResultsText_ldd6328(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    ~UnkResultsText_ldd6328() { fn_7100066e44(this); }
};

struct UnkResultsPanel_ldd6328 {
    u8 pad_0x0[0xb0];
    f32 field_0xb0;
    u8 pad_0xb4[0x14];
    f32 field_0xc8;
    u32 field_0xcc;
    u32 field_0xd0;
    f32 field_0xd4;
    u8 pad_0xd8[8];
    bool field_0xe0;
    u8 pad_0xe1[0x4f];
    UnkGuiDisplayObject* field_0x130;
    u8 pad_0x138[8];
    UnkGuiDisplayObject* field_0x140;
    UnkGuiDisplayObject* field_0x148;
};
static_assert(__builtin_offsetof(UnkResultsPanel_ldd6328, field_0x148) == 0x148, "layout");

inline const UnkMask& UnkMaskNone4() {
    static UnkMask s asm("g_unk_71727bdf70");
    return s;
}
inline const UnkMask& UnkMaskAll4() {
    static UnkMask s asm("g_unk_71727bdf60")(~UnkMaskNone4().bits & 0xf);
    return s;
}
inline const UnkMask& UnkMutedNone_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab30");
    return s;
}
inline const UnkMask& UnkMutedAll_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab50")(~UnkMutedNone_ldd6328().bits & 0xff);
    return s;
}

static const u32 kMaxSeconds = 359999;  // 99:59:59

struct UnkSoundId_ldd6328 {
    u32 id;
    UnkSoundId_ldd6328(u32 value) : id(value) {}
    UnkSoundId_ldd6328(const UnkSoundId_ldd6328& other) : id(other.id) {}
};

static inline void FadeSound(UnkSoundMgr* manager, UnkSoundId_ldd6328 sound, f32 time) {
    fn_710010825c(manager, &sound.id, time);
}

static inline void FadeToBlack(UnkGameManager* manager, f32 delay, f32 duration, f32 alpha) {
    base::math::CVector3D color;
    color.x = 0.0f;
    color.y = 0.0f;
    color.z = 0.0f;
    fn_7101053c14(manager->field_0x1040, &color, delay, duration, alpha);
}

void fn_7100dd6328(UnkResultsPanel_ldd6328* self) {
    self->field_0xb0 = 0.0f;
    FadeToBlack(g_unk_7101d47310, 0.0f, 0.0f, 1.0f);

    void* music = g_unk_71726bc560;
    if (!music) {
        music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMaskAll4(), UnkMaskOf<UnkMusicMaskTag>::All(), 0.1f);

    UnkSoundSystemMasks_ovb0074* sounds = reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(g_unk_7101d4d820);
    alignas(8) u32 muted = UnkMutedAll_ldd6328().bits;
    CSoundSystem_SetGroupsMuted(sounds, true, &muted);

    base::input::UnkRumbleManager* rumble = g_unk_7101d47348;
    if (!rumble) {
        rumble = static_cast<base::input::UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(rumble);
        g_unk_7101d47348 = rumble;
    }
    alignas(8) u32 channels = UnkRumbleChannelsAll().bits;
    fn_7100074f94(rumble, &channels);

    fn_7100108b1c(g_unk_7101d4d820);
    FadeSound(g_unk_7101d4d820, 0xef, 0.1f);
    fn_7100108afc(g_unk_7101d4d820, 0, 0.1f, 0.0f);

    music = g_unk_71726bc560;
    if (!music) {
        music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    fn_7100fdb9e0(static_cast<UnkMgr_0xf18*>(music), 1, 1, -1.0f, 0.0f);

    u32 seconds = self->field_0xe0 ? self->field_0xc8 : self->field_0xd4;
    char buf[0x80];
    UnkHms hms;
    fn_7100081040(seconds < kMaxSeconds ? seconds : kMaxSeconds, &hms);
    sprintf(buf, "%02u:%02u:%02u", hms.hours, hms.minutes, hms.seconds);
    {
        UnkResultsText_ldd6328 text(buf);
        fn_71011cdce8(self->field_0x148, false);
        fn_71011cdc30(self->field_0x148, false);
        fn_71011ec468(self->field_0x148, text.text, false);
        fn_71011cdce8(self->field_0x148, true);
        fn_71011cdc30(self->field_0x148, true);
    }

    if (self->field_0xe0) {
        u32 count = self->field_0xcc;
        sprintf(buf, "%u", count == 0 ? 0 : count - 1);
        UnkResultsText_ldd6328 text(buf);
        fn_71011cdce8(self->field_0x140, false);
        fn_71011cdc30(self->field_0x140, false);
        fn_71011ec468(self->field_0x140, text.text, false);
        fn_71011cdce8(self->field_0x140, true);
        fn_71011cdc30(self->field_0x140, true);
    }

    if (self->field_0x130) {
        fn_71011cdce8(self->field_0x130, false);
        fn_71011cdc30(self->field_0x130, false);
        fn_71011ecfbc(self->field_0x130,
                      reinterpret_cast<const char32_t*>(fn_7100ddb6b0(self->field_0xd0, false)));
        fn_71011cdce8(self->field_0x130, true);
        fn_71011cdc30(self->field_0x130, true);
    }
}
