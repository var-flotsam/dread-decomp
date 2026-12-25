// CPlayerInfo's unit (tools/tu_map.py unit 2592): flags one tracked source's entry on or off; when the "any
// entry on" state flips, fades the sound groups and switches the player's audio mode and timeline to match.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/snd/CSoundSystem.h"
#include "game/CAudioComponent.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkGameManager.h"
#include "game/UnkSoundHandle_b46a1.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkFlagList_A6_b72;

void fn_7100108b90(char* self, u32 id, const UnkSoundHandle_b46a1& handle, f32 value);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);

__attribute__((visibility("hidden"))) extern u32 g_unk_71729db954;  // the sound groups to fade

#pragma pack(push, 4)
struct UnkFlagItem_lf0dea4 {
    WeakHandle* handle;
    u32 value;
    bool field_0xc;
    bool active;  // 0xd

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
};
#pragma pack(pop)
static_assert(sizeof(UnkFlagItem_lf0dea4) == 0x10, "layout");

using UnkFlagItems_lf0dea4 = base::UnkCountedArray<UnkFlagItem_lf0dea4, 4>;

struct UnkPlayerInfo_lf0dea4 {
    u8 pad_0x0[0x84];
    u32 level;  // 0x84
    u32 mode;   // 0x88
    bool field_0x8c;
    u8 any_active;    // 0x8d
    bool alternate;  // 0x8e
    u8 pad_0x8f;
    UnkFlagItems_lf0dea4 items;  // 0x90
};
static_assert(__builtin_offsetof(UnkPlayerInfo_lf0dea4, items) == 0x90, "layout");

struct UnkAudio_lf0dea4 {
    u8 pad_0x0[0x158];
    u32 mode;
};

struct UnkPlayer_lf0dea4 {
    u8 pad_0x0[0x2b8];
    UnkAudio_lf0dea4* audio;
};

static inline UnkFlagItem_lf0dea4* Find(UnkFlagItems_lf0dea4& items, void* source) {
    UnkFlagItem_lf0dea4* it = items.begin();
    for (UnkFlagItem_lf0dea4* end = items.end(); it != end; ++it) {
        if (it->Target() == source)
            break;
    }
    return it;
}

static inline void FadeActorGroups(UnkAudio_lf0dea4* audio, UnkFlags_7101176ea8 groups, s32 level, f32 time) {
    fn_710071f634(reinterpret_cast<UnkAudioComponent_ovb0015*>(audio), &groups.value, level, time);
}

static inline void PlayOnGroups(UnkSoundMgr* sound, u32 id, UnkFlags_7101176ea8 groups, f32 time) {
    fn_7100108b90(reinterpret_cast<char*>(sound), id, reinterpret_cast<const UnkSoundHandle_b46a1&>(groups), time);
}

static inline void MuteGroups(UnkSoundMgr* sound, UnkFlags_7101176ea8 groups, f32 time) {
    fn_7100108be8(sound, &groups.value, time);
}

static inline void FadeGroups(UnkSoundMgr* sound, UnkFlags_7101176ea8 groups, u32 level, f32 time) {
    fn_7100108c2c(sound, &groups.value, level, time);
}

void fn_7100f0dea4(UnkFlagList_A6_b72* list, void* source, bool active, u32 sound_id) {
    UnkPlayerInfo_lf0dea4* self = reinterpret_cast<UnkPlayerInfo_lf0dea4*>(list);
    Find(self->items, source)->active = active;

    u8 was_active = self->any_active;
    u8 any_active = was_active;
    if (active) {
        self->any_active = any_active = true;
    } else {
        for (UnkFlagItem_lf0dea4 *it = self->items.begin(), *end = self->items.end(); it != end; ++it) {
            self->any_active = any_active = it->active;
            if (any_active)
                break;
        }
    }
    if (was_active == any_active)
        return;

    u64 action;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    UnkAudio_lf0dea4* audio = reinterpret_cast<UnkPlayer_lf0dea4*>(player)->audio;
    if (self->any_active) {
        PlayOnGroups(g_unk_7101d4d820, sound_id, 1, 0.2f);
        FadeGroups(g_unk_7101d4d820, g_unk_71729db954, self->level, 0.2f);
        audio->mode = self->alternate ? 10 : 9;
        action = self->mode == 2 ? 0x676bf1ad67090543 : 0x94fe08d74615fef5;
        fn_7100d7c828(reinterpret_cast<UnkActor*>(player), &action, false);
    } else {
        MuteGroups(g_unk_7101d4d820, 1, 0.2f);
        FadeGroups(g_unk_7101d4d820, g_unk_71729db954, 0, 0.2f);
        audio->mode = self->alternate ? 12 : 11;
        action = self->mode == 2 ? 0x676bf1ad67090543 : 0x94fe08d74615fef5;
        fn_7100d7c94c(reinterpret_cast<UnkActor*>(player), &action);
    }
    FadeActorGroups(audio, g_unk_71729db954, active ? self->level : 0, 0.2f);
}
