// Unit 2730: the time step that keeps a cutscene with its sound: advances the frame timer and works out the
// step from how far the sound has played.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkFrameTimer_l19a3d0 {
    u8 pad_0x0[0x30];
    f32 frame_time;  // 0x30
};

struct UnkSoundInfo_l19a3d0 {
    u8 pad_0x0[0x318];
    CFilePathStrId path;  // 0x318
    u8 pad_0x320[0x4bc - 0x320];
    f32 duration;  // 0x4bc
};

struct UnkSoundOwner_l19a3d0 {
    u8 pad_0x0[0x58];
    UnkSoundInfo_l19a3d0* info;  // 0x58
};

struct UnkGameManagerScale_l19a3d0 {
    u8 pad_0x0[0x6a4];
    f32 time_scale;  // 0x6a4
};

struct UnkFrameTimer;
char* fn_7100108acc(char* p0, char* p1);
void AdvanceFrameTimer(UnkFrameTimer* timer, f32 scale);

__attribute__((visibility("hidden"))) extern f32 g_unk_7172a0bca0;

// How far the sound under `path` has played. The callee is only lifted so far, without its float result.
static inline f32 PlayedTime(UnkSoundMgr* sounds, CFilePathStrId* path) {
    return reinterpret_cast<f32 (*)(UnkSoundMgr*, CFilePathStrId*)>(fn_7100108acc)(sounds, path);
}

f32 fn_710119a3d0(void* root) {
    UnkSoundOwner_l19a3d0* self = static_cast<UnkSoundOwner_l19a3d0*>(root);
    CFilePathStrId path(self->info->path);
    f32 played = PlayedTime(g_unk_7101d4d820, &path);
    f32 duration = self->info->duration;
    AdvanceFrameTimer(reinterpret_cast<UnkFrameTimer*>(g_unk_7101d47328),
                      reinterpret_cast<UnkGameManagerScale_l19a3d0*>(g_unk_7101d47310)->time_scale);
    f32 step = reinterpret_cast<UnkFrameTimer_l19a3d0*>(g_unk_7101d47328)->frame_time;
    if (played > 0)
        step = played - g_unk_7172a0bca0;
    g_unk_7172a0bca0 = played;
    f32 rest = played - duration;
    if (rest > 0.5f)
        return !(rest < 0.0f) ? rest : 0.0f;
    f32 ratio = (duration > 0 && played > 0) ? played / duration : 1.0f;
    return ratio * step;
}
