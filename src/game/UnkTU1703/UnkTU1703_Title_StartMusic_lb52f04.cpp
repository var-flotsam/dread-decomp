// Unit 1703 (title screen of src/game/UnkUnit1703/UnkUnit1703_TitleLabels_b49.cpp): on entering, the video
// manager (g_unk_7101d47320) gets the draw key -0x87, stops the videos 0x49 and 0x4a and plays 0x48 (the
// title backgrounds of src/tables/video_map_7100ef378c.cpp), the old sound (+0x30) fades out, a new sound
// (group 7, volume 1.4) is started and kept there, the main menu's sound is started (11.0) and the state is
// cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/UnkGameManager.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2727.h"
#include "game/UnkTitleScreenA.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;

using UnkPathMember_lb52f04 = base::UnkStrIdMemberOf<g_file_path_pool>;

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

// Tells the playing sound to fade out and forgets it.
static inline void FadeOut(base::snd::SoundHandle* handle) {
    base::snd::SoundSlot* ref = handle->ref;
    if (ref && ref->serial == handle->serial && handle->serial != -1 && ref->object) {
        fn_7100105a80(ref->object, 0.2f, 0.0f);
        *handle = g_unk_7108b6c460;
    }
}

struct UnkStreamPath_lb52f04 {
    base::global::StringPoolEntry* data;

    explicit UnkStreamPath_lb52f04(const CStrId& id) {
        StringPoolEntry* entry = id.data;
        ++entry->reads;
        fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(this), entry->string, true);
    }
    ~UnkStreamPath_lb52f04() { reinterpret_cast<UnkPathMember_lb52f04*>(this)->~UnkPathMember_lb52f04(); }
    void operator=(const UnkPathMember_lb52f04& other) { *reinterpret_cast<UnkPathMember_lb52f04*>(this) = other; }
};

struct UnkStreamName_lb52f04 {
    base::global::StringPoolEntry* data;

    explicit UnkStreamName_lb52f04(const CStrId& id) : data(id.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkStreamName_lb52f04() {
        using base::UnkStrIdMember;
        reinterpret_cast<UnkStrIdMember*>(this)->~UnkStrIdMember();
    }
};

struct UnkTitleSoundDesc_lb52f04 {
    s32 group;
    UnkStreamPath_lb52f04 path;  // 0x8
    UnkStreamName_lb52f04 name;  // 0x10
    s32 direction;               // 0x18
    u32 field_0x1c;
    u32 field_0x20;
    u32 variant;                 // 0x24
    u32 field_0x28;
    f32 volume;                  // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkTitleSoundDesc_lb52f04()
        : group(0), path(base::global::CStrId::Empty()), name(base::global::CStrId::Empty()),
          direction(1), field_0x1c(0), field_0x20(0xffffffff), variant(0), volume(1.0f), field_0x30(0.0f),
          field_0x34(0.0f), field_0x38(-1.0f) {}
};

struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundDesc_ovb0074;
__attribute__((visibility("hidden"))) extern UnkPathMember_lb52f04 g_unk_7172764748;

struct UnkMenuSoundOwner_l191198;

void fn_7100b52f04(void* screen) {
    UnkTitleScreenA* self = static_cast<UnkTitleScreenA*>(screen);
    if (!fn_7100f00778(VideoManager()))
        return;
    if (fn_7100f00778(VideoManager()))
        fn_7100f003e8(VideoManager(), -0x87);
    FadeOut(&self->sound);
    UnkTitleSoundDesc_lb52f04 desc;
    desc.group = 7;
    desc.path = g_unk_7172764748;
    desc.volume = 1.4f;
    desc.field_0x30 = 0.0f;
    desc.direction = 1;
    UnkPlayingHandle_ovb0074 playing = CSoundSystem_PlayOrRestartSound(
        reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
        reinterpret_cast<UnkSoundDesc_ovb0074*>(&desc));
    self->sound.ref = reinterpret_cast<base::snd::SoundSlot*>(playing.ref);
    self->sound.serial = playing.serial;
    fn_7100f011c4(VideoManager(), 0x49);
    fn_7100f011c4(VideoManager(), 0x4a);
    fn_7100f01838(VideoManager(), 0x48);
    void* menu = fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU"));
    if (menu)
        fn_7101191198(static_cast<UnkMenuSoundOwner_l191198*>(menu), 11.0f);
    self->state = 0;
}
