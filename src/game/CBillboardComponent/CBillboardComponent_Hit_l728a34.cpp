// CBillboardComponent's unit (tools/tu_map.py): runs the billboard's callback on one of its
// entries and, when it answers 1 and the configuration names a sound, plays a random variant of
// it ("<name><n>.wav") at the given position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>
#include <stdlib.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StrIdInline;

struct UnkEntityWithSound;

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x70];
alignas(8) char unk_statics_1[0x70];
alignas(8) char unk_statics_2[0x70];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x150 bytes of statics between the sound desc's guard and the desc
void refl_UnkStaticsUse_7100728a34(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = &unk_statics_anchor;
}

struct UnkBillboardConfig_l728a34 {
    u8 pad_0x0[0x150];
    CStrId sound;           // 0x150
    s32 sound_variants;     // 0x158
    f32 min_distance;       // 0x15c
    f32 max_distance;       // 0x160
};

struct UnkBillboardEntry_l728a34 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x148 - 0x25];
};

struct UnkBillboardSource_l728a34 {
    u8 pad_0x0[0x6c];
    f32 position[3];  // 0x6c
};

struct UnkBillboard_l728a34 {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* entity;  // 0x30
    u8 pad_0x38[0x8];
    UnkBillboardConfig_l728a34* config;  // 0x40
    u8 pad_0x48[0x8];
    UnkBillboardEntry_l728a34* entries;  // 0x50
    u8 pad_0x58[0x30];
    void* context;  // 0x88
    s32 (*callback)(void* context, UnkBillboardEntry_l728a34* entry);  // 0x90
    u8 pad_0x98[0x78];
    s32 entry_count;  // 0x110

    // What the callback answers for the entry at `index`: 0 when the entry is not in use.
    s32 Ask(s32 index) {
        if (index < entry_count && entries[index].active)
            return callback(context, &entries[index]);
        return 0;
    }
};

// CLEANUP(steering): padding: the unit's unwritten 0x150 bytes of statics between the sound desc's guard and the desc
s32 fn_7100728a34(UnkBillboard_l728a34* self, s32 index, const UnkBillboardSource_l728a34* source) {
    auto* callback = self->callback;
    if (index < 0 || !callback)
        return 0;
    s32 result = self->Ask(index);
    if (result == 1) {
        const CStrId& sound = self->config->sound;
        if (sound.data != &g_string_pool->empty) {
            const char* prefix = sound.Text();
            s32 variants = self->config->sound_variants;
            s32 variant = variants ? (rand() & 0x7fff) % variants : 0;
            char path[0x100];
            sprintf(path, "%s%d.wav", prefix, variant);

            static UnkSoundDesc s_desc;
            s_desc.kind.field_0x0 = 0;
            s_desc.path = CFilePathStrId(StrIdInline(), path, true);
            s_desc.field_0x6d = true;
            s_desc.position[0] = source->position[0];
            s_desc.position[1] = source->position[1];
            s_desc.position[2] = source->position[2];
            s_desc.field_0x38 = 1.0f;
            const UnkBillboardConfig_l728a34* config = self->config;
            s_desc.field_0x3c = config->min_distance;
            s_desc.field_0x40 = config->max_distance;
            fn_7100d7c2f0(self->entity, reinterpret_cast<const u32*>(&s_desc), false, true, true);
        }
    }
    return result;
}
