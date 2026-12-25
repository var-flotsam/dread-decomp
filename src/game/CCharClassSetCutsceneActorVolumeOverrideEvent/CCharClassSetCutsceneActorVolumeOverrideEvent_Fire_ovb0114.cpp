// CCharClassSetCutsceneActorVolumeOverrideEvent's unit (tools/tu_map.py): the event's fire. The sound group's
// id (+0x20, the id table's default at +0xd90 when empty) picks a bit (fn_7100106820 of its text), and
// the cutscene manager (g_unk_7101d47330) gets the actor's name (+0x10), that bit mask, the volume (+0x18) and the
// fade time (+0x1c) through fn_7101199ac4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU102.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::global::CStrId;

// A string id's data as this event reads it: its text and a use count.
struct UnkVolumeIdData_ovb0114 {
    u8 pad_0x0[0x10];
    const char* text;  // 0x10
    u8 pad_0x18[0x2c];
    union {
        s32 uses;  // 0x44 (a union member: no type-based alias info, so the id is read again after it)
    };
};

// Sets the named actor's volume for the sound groups in `mask`.
static inline void SetVolume(void* target, u32 mask, f32 a, f32 b) {
    void* cutscenes = g_unk_7101d47330;
    alignas(8) u32 bits = mask;
    fn_7101199ac4(cutscenes, target, &bits, a, b);
}

struct UnkVolumeOverrideEvent_ovb0114 {
    u8 pad_0x0[0x10];
    u8 actor_name[0x8];  // 0x10
    f32 fVolume;
    f32 fFadeTime;
    CStrId sSoundGroupId;  // 0x20
};

void CCharClassSetCutsceneActorVolumeOverrideEvent_ApplyVolumeOverride(UnkVolumeOverrideEvent_ovb0114* self) {
    const CStrId* id = &self->sSoundGroupId;
    if (id->data == &g_string_pool->empty)
        id = &GameManagerIdTable().field_0xd90;
    ++reinterpret_cast<UnkVolumeIdData_ovb0114*>(id->data)->uses;
    const char* text = reinterpret_cast<UnkVolumeIdData_ovb0114*>(id->data)->text;
    u32 bit = fn_7100106820(text ? text : g_empty_text);
    SetVolume(self->actor_name, 1u << bit, self->fVolume, self->fFadeTime);
}
