// sound::CMusicManager::CTunableMusicManager's unit: restarts every active request, either straight on the
// sound system (its first path) or by sending it again under the full music mask. Names and layouts are
// placeholders (shared with CTunableMusicManager_Requests_ovb0019.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/CSoundSystem.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkEntryArray_b0019.h"
#include "game/UnkMask.h"
#include "game/UnkMusicEntry_b0019.h"
#include "game/UnkMusicMgr_b0019.h"
#include "game/UnkTU23.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

struct UnkSoundMgr;
struct UnkMgr_0xf18;
struct UnkRequest_7100fd16ec;

void fn_7100108a8c(UnkSoundMgr* mgr, u64 handle, bool flag, f32 value);

// The head of a request: its own fade time sits at +0xc.
struct UnkMusicEntryHead_fd8404 {
    u8 pad_0x0[0xc];
    f32 fade_time;  // 0xc
};

static inline f32 FadeTimeOf(UnkMusicEntry_b0019& e) {
    return reinterpret_cast<UnkMusicEntryHead_fd8404*>(&e)->fade_time;
}

// Restarts every request with paths over `time` (a negative time takes each request's own); `direct` plays
// the first path on the sound system instead of sending the request again.
void fn_7100fd8404(void* manager, bool direct, f32 time) {
    UnkMusicMgr_b0019* self = static_cast<UnkMusicMgr_b0019*>(manager);
    for (u64 i = 0; i < self->slot_count; ++i) {
        if (self->entries[i].paths.count == 0)
            continue;
        f32 fade = time < 0.0f ? FadeTimeOf(self->entries[i]) : time;
        if (direct) {
            fn_7100108a8c(g_unk_7101d4d820, (u64)&PathAt(self->entries[i].paths, 0), true, fade);
        } else {
            fn_7100fd7c3c(reinterpret_cast<UnkMgr_0xf18*>(self), i,
                          reinterpret_cast<UnkRequest_7100fd16ec*>(&self->entries[i]), time, UnkMask(2),
                          UnkMaskOf<UnkMusicMaskTag>::All());
        }
    }
}
