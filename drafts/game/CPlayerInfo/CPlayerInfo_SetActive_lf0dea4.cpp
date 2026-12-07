// CPlayerInfo's unit: flags one tracked entry on or off; when the "any entry on" state flips, fades the
// sound groups and switches the player's audio mode and timeline to match. Names and layouts are
// placeholders.
#include "base/snd/CSoundSystem.h"
#include "game/UnkGameManager.h"
#include "game/UnkSoundHandle_b46a1.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkAudioComponent_ovb0015;

void fn_7100108b90(char* self, u32 id, const UnkSoundHandle_b46a1& handle, f32 value);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);
void fn_710071f634(UnkAudioComponent_ovb0015* self, const u32* groups, s32 level, f32 time);

__attribute__((visibility("hidden"))) extern u32 g_unk_71729db954;

struct UnkEntryTarget_lf0dea4 {
    u8 pad_0x0[0x10];
    u64 id;
};

#pragma pack(push, 4)
struct UnkEntry_lf0dea4 {
    UnkEntryTarget_lf0dea4* target;
    u8 pad_0x8[5];
    bool active;
    u8 pad_0xe[2];

    u64 Id() const { return target ? target->id : 0; }
};

struct UnkPlayerInfo_lf0dea4 {
    u8 pad_0x0[0x84];
    s32 level;
    s32 mode;
    u8 pad_0x8c;
    bool anyActive;
    bool alt;
    u8 pad_0x8f;
    u32 count;
    UnkEntry_lf0dea4 entries[1];

    UnkEntry_lf0dea4* begin() { return entries; }
    UnkEntry_lf0dea4* end() { return entries + count; }
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkPlayerInfo_lf0dea4, entries) == 0x94, "entries");

struct UnkPlayerView_lf0dea4 {
    u8 pad_0x0[0x2b8];
    UnkAudioComponent_ovb0015* audio;
};

struct UnkAudioView_lf0dea4 {
    u8 pad_0x0[0x158];
    s32 mode;
};

void fn_7100f0dea4(UnkPlayerInfo_lf0dea4* self, u64 id, bool active, u32 soundId) {
    UnkEntry_lf0dea4* it = self->begin();
    UnkEntry_lf0dea4* last = self->end();
    for (; it != last; ++it) {
        if (it->Id() == id)
            break;
    }
    it->active = active;

    bool wasActive = self->anyActive;
    if (active) {
        self->anyActive = true;
    } else {
        for (UnkEntry_lf0dea4* entry = self->begin(), *stop = self->end(); entry != stop; ++entry) {
            if ((self->anyActive = entry->active))
                break;
        }
    }
    if (wasActive == self->anyActive)
        return;

    u64 key;
    alignas(8) u32 onA;
    alignas(8) u32 maskA;
    alignas(8) u32 onB;
    alignas(8) u32 maskB;
    alignas(8) u32 groups;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    UnkAudioComponent_ovb0015* audio = reinterpret_cast<UnkPlayerView_lf0dea4*>(player)->audio;
    UnkAudioView_lf0dea4* audioView = reinterpret_cast<UnkAudioView_lf0dea4*>(audio);
    if (self->anyActive) {
        onA = 1;
        fn_7100108b90(reinterpret_cast<char*>(g_unk_7101d4d820), soundId,
                      *reinterpret_cast<const UnkSoundHandle_b46a1*>(&onA), 0.2f);
        maskA = g_unk_71729db954;
        fn_7100108c2c(g_unk_7101d4d820, &maskA, self->level, 0.2f);
        audioView->mode = self->alt ? 10 : 9;
        key = self->mode == 2 ? 0x676bf1ad67090543 : 0x94fe08d74615fef5;
        fn_7100d7c828(reinterpret_cast<UnkActor*>(player), &key, false);
    } else {
        onB = 1;
        fn_7100108be8(g_unk_7101d4d820, &onB, 0.2f);
        maskB = g_unk_71729db954;
        fn_7100108c2c(g_unk_7101d4d820, &maskB, 0, 0.2f);
        audioView->mode = self->alt ? 12 : 11;
        key = self->mode == 2 ? 0x676bf1ad67090543 : 0x94fe08d74615fef5;
        fn_7100d7c94c(reinterpret_cast<UnkActor*>(player), &key);
    }
    groups = g_unk_71729db954;
    fn_710071f634(audio, &groups, active ? self->level : 0, 0.2f);
}
