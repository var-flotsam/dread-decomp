// Unit 2730: advances the frame timer and works out a progress factor from the length of the sound
// named by the object's path id. Names and layouts are placeholders.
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
    f32 scale;  // 0x4bc
};

struct UnkSoundOwner_l19a3d0 {
    u8 pad_0x0[0x58];
    UnkSoundInfo_l19a3d0* info;  // 0x58
};

struct UnkGameManagerScale_l19a3d0 {
    u8 pad_0x0[0x6a4];
    f32 time_scale;  // 0x6a4
};

f32 fn_7100108acc(UnkSoundMgr* mgr, CFilePathStrId* path);
void AdvanceFrameTimer(UnkGfxFrameSource* timer, f32 scale);

__attribute__((visibility("hidden"))) extern f32 g_unk_7172a0bca0;

f32 fn_710119a3d0(UnkSoundOwner_l19a3d0* self) {
    CFilePathStrId path(self->info->path);
    f32 length = fn_7100108acc(g_unk_7101d4d820, &path);
    f32 scale = self->info->scale;
    AdvanceFrameTimer(g_unk_7101d47328,
                      reinterpret_cast<UnkGameManagerScale_l19a3d0*>(g_unk_7101d47310)->time_scale);
    f32 frame = reinterpret_cast<UnkFrameTimer_l19a3d0*>(g_unk_7101d47328)->frame_time;
    f32 prev = g_unk_7172a0bca0;
    g_unk_7172a0bca0 = length;
    f32 step = length > 0 ? length - prev : frame;
    f32 ratio = (scale > 0 && length > 0) ? length / scale : 1.0f;
    f32 rest = length - scale;
    f32 clamped = !(rest < 0.0f) ? rest : 0.0f;
    if (rest <= 0.5f)
        return ratio * step;
    return clamped;
}
