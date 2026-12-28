// CHeatableShieldComponent unit: unless the entry's sound still plays, has the owner entity play the
// shield's sound path with fixed parameters and keeps the handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

// The shield sound path, set up by another function of the unit.
static CFilePathStrId g_unk_7172729398;

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x70];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's three 8-byte statics and its other 0x70-byte sound parameters
void refl_UnkStaticsUse_710086bd4c(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = &unk_statics_anchor;
}

struct UnkSoundRefView_l86bd4c {
    void* sound;
    s64 serial;
};

static inline bool Playing(const base::snd::SoundHandle& handle) {
    const UnkSoundRefView_l86bd4c* ref = reinterpret_cast<const UnkSoundRefView_l86bd4c*>(handle.ref);
    return ref && ref->serial == handle.serial && handle.serial != -1 && ref->sound;
}

struct UnkHeatableShield_l86bd4c {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* owner;  // 0x30
};

struct UnkHeatableShieldEntry_l86bd4c {
    u8 pad_0x0[0xb8];
    base::snd::SoundHandle sound;  // 0xb8
};

// CLEANUP(steering): padding: the unit's three 8-byte statics and its other 0x70-byte sound parameters
void fn_710086bd4c(UnkHeatableShield_l86bd4c* self, UnkHeatableShieldEntry_l86bd4c* entry) {
    if (Playing(entry->sound))
        return;
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = g_unk_7172729398;
    s_desc.field_0x38 = 1.0f;
    s_desc.field_0x3c = 500.0f;
    s_desc.field_0x40 = 1500.0f;
    s_desc.field_0x44 = 1.4f;
    s_desc.field_0x6c = false;
    s_desc.field_0x6d = true;
    entry->sound = fn_7100d7c374(self->owner, &s_desc, &base::global::CStrId::Empty(), false, true, true);
}
