#pragma once

// CSoundSystem: functions and globals of this translation unit that other files use (tools/tu_map.py unit 103,
// 0x7100106b64-0x7100108ea4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkSoundSystem_b65a1;
struct UnkSoundSettings_ovb0074;
struct UnkSoundSystemMasks_ovb0074;
struct UnkSoundRef_A5_b76;
struct UnkHandle;
struct UnkHandle_7100fdd2b4;
struct UnkMgr;
struct UnkPathNode_CEntity_2;
struct UnkPlayingHandle_ovb0074;
struct UnkSoundDesc_ovb0074;
namespace base::snd { struct SoundHandle; }
struct UnkSoundMgr;
struct UnkSoundRequest_b50;
struct UnkSoundSystemPlayView_ovb0074;
bool fn_710010808c(UnkSoundMgr* self, UnkPathNode_CEntity_2* node);  // Takes a path; true when it did.
void fn_7100108094(UnkSoundMgr* self, UnkPathNode_CEntity_2* node);  // Releases a path.
void fn_710010806c(UnkSoundMgr* self, f32 amount);
base::snd::SoundHandle fn_71001080b0(UnkSoundMgr* mgr, const UnkSoundRequest_b50* request);
UnkPlayingHandle_ovb0074 CSoundSystem_PlayOrRestartSound(UnkSoundSystemPlayView_ovb0074* self, UnkSoundDesc_ovb0074* desc);
void fn_7100108a98(UnkSoundMgr* mgr, u64 handle, bool flag, f32 value);
void fn_7100108b0c(UnkSoundMgr* self, u32 kind, f32 time);
void fn_7100108a84(UnkMgr*, UnkHandle_7100fdd2b4*, f32);
void fn_7100108abc(UnkMgr*, UnkHandle_7100fdd2b4*, f32, f32);
void fn_7100108ae8(UnkSoundMgr* mgr, u32 kind, f32 time, f32 delay, bool flag);
bool fn_7100107b74(UnkSoundMgr* self, const base::global::CFilePathStrId* path);
void fn_710010807c(UnkSoundMgr* mgr, const base::math::CVector3D* pos, const base::math::CVector3D* a, const base::math::CVector3D* b);
UnkSoundRef_A5_b76 fn_7100108aa4(UnkSoundMgr* self, const base::global::CFilePathStrId* path, bool flag);
s32 fn_7100108c24(UnkSoundMgr* self, u32 group);
void fn_7100108c2c(UnkSoundMgr* self, const u32* mask, u32 v, f32 f);
void fn_7100108464(UnkSoundSystemMasks_ovb0074* self, bool on, const u32* mask);
extern UnkSoundSettings_ovb0074 g_tunable_sound_system;
void CSoundSystem_SetGroupsMuted(UnkSoundSystemMasks_ovb0074* self, bool on, const u32* mask);
void fn_7100108c94(UnkSoundMgr* self, const base::global::CFilePathStrId* path);
void fn_7100108b34(UnkSoundMgr* self, u32 group, bool on, f32 fade);
void fn_7100108030(UnkSoundSystem_b65a1* self, bool a, bool b);
void fn_7100108b1c(UnkSoundMgr* manager);
void fn_710010825c(UnkSoundMgr* manager, const u32* id, f32 time);
void fn_7100108afc(UnkSoundMgr* manager, u32 kind, f32 time, f32 delay);
void fn_7100108084(UnkSoundMgr* mgr, const base::math::CVector3D* pos, const base::math::CVector3D* a, const base::math::CVector3D* b);
