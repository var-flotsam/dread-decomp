// CCharClassPlayEnvironmentStreamEvent's unit (tools/tu_map.py): playing the event. A sound
// description (group 5) takes the event's stream path (+0x10), volume (+0xc), loop flag (+0x18) and
// the word at +0x1c, and goes to the sound system (g_unk_7101d4d820, fn_7100108620).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkRumbleStrId_ovb0083.h"
#include "game/UnkStreamRequestPath.h"
#include "game/UnkTU23.h"
#include "types.h"

using base::global::CStrId;

using UnkPathMember_ovb0138 = base::UnkStrIdMemberOf<g_file_path_pool>;

// What the sound system plays (the shape of UnkSoundDesc_ovb0074 in
// src/base/snd/CSoundSystem/CSoundSystem_Groups_ovb0074.cpp).
struct UnkStreamDesc_ovb0138 {
    s32 group;
    UnkStreamRequestPath path;                   // 0x8
    UnkRumbleStrId_ovb0083<g_string_pool> name;  // 0x10
    s32 loop_count;                              // 0x18
    u32 field_0x1c;
    u32 field_0x20;
    u32 variant;                 // 0x24
    u32 field_0x28;
    f32 volume;                  // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkStreamDesc_ovb0138()
        : group(0), path(base::global::CStrId::Empty()), name(base::global::CStrId::Empty().data),
          loop_count(1), field_0x1c(0), field_0x20(0xffffffff), variant(0), volume(1.0f), field_0x30(0.0f),
          field_0x34(0.0f), field_0x38(-1.0f) {}
};

struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundDesc_ovb0074;
struct UnkPlayingRef_ovb0074;
struct UnkSoundMgr;

struct UnkPlayEnvironmentStreamEvent_ovb0138 {
    u8 pad_0x0[0xc];
    f32 volume;                   // 0xc
    UnkPathMember_ovb0138 path;  // 0x10
    bool bLoop;  // 0x18
    f32 fFadeInTime;
};

void fn_7100cca4b8(UnkPlayEnvironmentStreamEvent_ovb0138* self) {
    UnkStreamDesc_ovb0138 desc;
    desc.group = 5;
    desc.path = self->path;
    desc.volume = self->volume;
    desc.loop_count = self->bLoop ? -1 : 1;
    desc.field_0x30 = self->fFadeInTime;
    CSoundSystem_PlayOrRestartSound(reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820), reinterpret_cast<UnkSoundDesc_ovb0074*>(&desc));
}
