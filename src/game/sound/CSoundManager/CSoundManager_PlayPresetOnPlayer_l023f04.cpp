// sound::CSoundManager's unit (tools/tu_map.py): plays the audio preset a sound source names on an
// entity (the player), once the manager accepts it (fn_710102423c), and registers the playing sound.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2647.h"
#include "game/sound/CSoundManager.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkSoundDef;
struct UnkAudioPreset_b0038;

base::snd::SoundHandle fn_7100d7c3b0(UnkEntityWithSound* self, const u32* params, bool a, bool b, bool c);

struct UnkAudioPreset_l023f04 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x58];
    u8 field_0x60;
    u8 pad_0x61[0x513];
    u32 field_0x574;
    u8 pad_0x578[0x30];
    f32 field_0x5a8;
    u8 pad_0x5ac[0x19];
    bool field_0x5c5;
    bool field_0x5c6;
    bool field_0x5c7;
    bool field_0x5c8;
};
static_assert(__builtin_offsetof(UnkAudioPreset_l023f04, field_0x5c8) == 0x5c8, "layout");

struct UnkSoundSource_l023f04 {
    CStrId id;
    CFilePathStrId path;
    UnkAudioPreset_l023f04* preset;
};

struct UnkSoundManager_l023f04 {
    u8 pad_0x0[0x90];
    u32 field_0x90;
};

inline u32 PlayIndex_l023f04(const UnkSoundManager_l023f04& manager, u32 index) {
    return index ? index : manager.field_0x90;
}

inline UnkSound* GetSoundObject_l023f04(const base::snd::SoundHandle* handle) {
    if (handle->ref && handle->serial != -1 && handle->ref->serial == handle->serial)
        return handle->ref->object;
    return nullptr;
}

base::snd::SoundHandle fn_7101023f04(UnkDropTarget* self, void* ids, UnkDropPlayer_ovb0208* player, void* scales, u32 b) {
    const UnkSoundSource_l023f04* source = static_cast<const UnkSoundSource_l023f04*>(ids);
    UnkEntityWithSound* entity = reinterpret_cast<UnkEntityWithSound*>(player);
    UnkAudioPreset_l023f04* preset = nullptr;
    if (source->id.data != &g_string_pool->empty && source->path.data != &g_file_path_pool->empty) {
        preset = source->preset;
        if (preset && !fn_710009d50c(preset->refl_GetDynamicClass(), fn_710102df18()))
            preset = nullptr;
    }
    bool accepted = fn_710102423c(self, reinterpret_cast<UnkAudioPreset_b0038*>(preset));
    if (!entity || !accepted)
        return g_unk_7108b6c460;

    u32 index = PlayIndex_l023f04(*reinterpret_cast<UnkSoundManager_l023f04*>(self), b);
    UnkInlineSoundDesc sound;
    fn_7101037bc0(reinterpret_cast<UnkSoundDef*>(preset), &sound, static_cast<f32*>(scales), index);

    base::snd::SoundHandle handle;
    if (sound.path.data == &g_file_path_pool->empty && preset->field_0x5a8 > 0.0f) {
        handle = g_unk_7108b6c460;
    } else {
        const u32* params = reinterpret_cast<const u32*>(&sound);
        if (preset->field_0x574) {
            if (preset->field_0x5c5)
                handle = fn_7100d7c374(entity, &sound, &preset->field_0x60, preset->field_0x5c6, preset->field_0x5c7,
                                       preset->field_0x5c8);
            else
                handle = fn_7100d7c2f0(entity, params, preset->field_0x5c6, preset->field_0x5c7, preset->field_0x5c8);
        } else {
            handle = fn_7100d7c3b0(entity, params, preset->field_0x5c6, preset->field_0x5c7, preset->field_0x5c8);
        }
        if (GetSoundObject_l023f04(&handle))
            fn_71010244a8(self, handle);
    }
    return handle;
}
