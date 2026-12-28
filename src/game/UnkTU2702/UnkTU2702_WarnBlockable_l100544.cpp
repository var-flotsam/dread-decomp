// CAIComponent unit (tools/tu_map.py unit 2702): warns that a blockable attack is coming: plays the effect
// the owner's CCharClassTryToLaunchBlockableAttackWarningTrack names (or "blockableattackwarning") and the
// blockable-attack audio preset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/UnkPathIdsFromText.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CFXComponent.h"
#include "game/UnkAnimationComponent.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU2523.h"
#include "reflected/CCharClassTryToLaunchBlockableAttackWarningTrack.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkWorld;
struct UnkEntityWithSound;

struct UnkAIOwner_l100544 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x58];
    UnkWorld* fx;  // 0x280
};

struct UnkAITunables_l100544 {
    u8 pad_0x0[0x438];
    f32 warning_volume;  // 0x438
};

struct UnkAI_l100544 {
    u8 pad_0x0[0x30];
    UnkAIOwner_l100544* owner;  // 0x30
    u8 pad_0x38[0x1610 - 0x38];
    UnkAITunables_l100544* tunables;  // 0x1610
    u8 pad_0x1618[0x1451c - 0x1618];
    u32 field_0x1451c;
};

// An audio preset: its ids and the resource they resolve to. Unload() drops the resource before the
// ids go.
struct UnkPresetSound_l100544 {
    CStrId type;
    CFilePathStrId path;
    base::core::CAsset* resource;

    UnkPresetSound_l100544() : type(g_empty_str_id), path(g_empty_file_path_id), resource(nullptr) {}

    base::core::CAssetLink* Resource() { return reinterpret_cast<base::core::CAssetLink*>(this); }
    bool IsSet() const {
        return type.data != &g_string_pool->empty && path.data != &g_file_path_pool->empty;
    }
};

// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static void Unload(UnkPresetSound_l100544* sound) {
    fn_7100027044(sound->Resource());
    if (sound->resource && --sound->resource->ref_count == 0)
        fn_710001737c(sound->resource);
}

struct UnkSoundParams_l100544 {
    f32 volume;
    f32 field_0x4;
    bool field_0x8;
};

// Statics of this TU that aren't reconstructed: padding that puts the guarded statics below at
// their original offsets in the TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x8];
alignas(8) char unk_statics_8[0x8];
alignas(8) char unk_statics_9[0x8];
alignas(8) char unk_statics_10[0x8];
alignas(8) char unk_statics_11[0x8];
alignas(8) char unk_statics_12[0x8];
alignas(8) char unk_statics_13[0x8];
alignas(8) char unk_statics_14[0x8];
alignas(8) char unk_statics_15[0x8];
alignas(8) char unk_statics_16[0x8];
alignas(8) char unk_statics_17[0x8];
alignas(8) char unk_statics_18[0x8];
alignas(8) char unk_statics_19[0x8];
alignas(8) char unk_statics_20[0x8];
alignas(8) char unk_statics_21[0x28];
alignas(8) char unk_statics_22[0x28];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's other statics around the volume, the guards and the preset
void refl_UnkStaticsUse_7101100544(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = unk_statics_11;
    out[12] = unk_statics_12;
    out[13] = unk_statics_13;
    out[14] = unk_statics_14;
    out[15] = unk_statics_15;
    out[16] = unk_statics_16;
    out[17] = unk_statics_17;
    out[18] = unk_statics_18;
    out[19] = unk_statics_19;
    out[20] = unk_statics_20;
    out[21] = unk_statics_21;
    out[22] = unk_statics_22;
    out[23] = &unk_statics_anchor;
}

// The sound call (src/game/CEntity_2.cpp) as called here: its last argument is a flag.
using Play = base::snd::SoundHandle (*)(UnkEntityWithSound*, void*, void*, bool);

// CLEANUP(steering): padding: the unit's other statics around the volume, the guards and the preset
void fn_7101100544(UnkAI_l100544* self) {
    UnkAIOwner_l100544* owner = self->owner;
    UnkWorld* fx = owner->fx;
    UnkAnimationComponent* animation = owner->animation;
    if (fx && animation) {
        UnkTrackQuery query = {CCharClassTryToLaunchBlockableAttackWarningTrack::refl_GetClass(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);
        auto* record = static_cast<CCharClassTryToLaunchBlockableAttackWarningTrack*>(query.result);
        u64 effect = record && record->sFXName.data != &g_string_pool->empty
                         ? record->sFXName.data->Key()
                         : StringCrc64("blockableattackwarning", 22);
        fn_710114fe8c(fx, effect, 1, 1);
    }

    static f32 s_volume = self->tunables->warning_volume;
    UnkPresetSound_l100544 sound;
    if (!sound.IsSet()) {
        static CRntString s_preset("audiopreset:system/snd/presets/gui/blockable");
        fn_71000267f8(sound.Resource(), UnkPathIdsFromText(s_preset).ids);
    }
    if (sound.IsSet()) {
        UnkSoundParams_l100544 params;
        params.volume = s_volume;
        params.field_0x4 = -1.0f;
        params.field_0x8 = true;
        reinterpret_cast<Play>(&fn_7100d7c45c)(reinterpret_cast<UnkEntityWithSound*>(self->owner), &sound, &params, false);
    }
    self->field_0x1451c = 0;
    Unload(&sound);
}
