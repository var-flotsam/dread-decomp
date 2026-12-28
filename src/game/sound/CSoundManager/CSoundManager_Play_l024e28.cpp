// sound::CSoundManager's unit (tools/tu_map.py): plays the audio preset a sound source names, once the
// manager accepts it (fn_710102423c), and registers the playing sound (fn_71010244a8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2647.h"
#include "game/sound/CSoundManager.h"
// Needs CSoundManager.h to declare the last parameter u32 (it says bool); include it once it does.
struct UnkDropTarget;
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkSoundDef;

struct UnkAudioPreset_b0038;

// The audio preset a sound source refers to (sound::CAudioPreset).
struct UnkAudioPreset_l024e28 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x56c];
    u32 field_0x574;
    u8 pad_0x578[0x30];
    f32 field_0x5a8;
};
static_assert(__builtin_offsetof(UnkAudioPreset_l024e28, field_0x5a8) == 0x5a8, "layout");

// A sound source: its name, its file and the preset it was resolved to.
struct UnkSoundSource_l024e28 {
    CStrId id;
    CFilePathStrId path;
    UnkAudioPreset_l024e28* preset;
};

struct UnkSoundManager_l024e28 {
    u8 pad_0x0[0x90];
    u32 field_0x90;
};

// The index to play with: the one given, else the manager's default.
inline u32 PlayIndex_l024e28(const UnkSoundManager_l024e28& manager, u32 index) {
    return index ? index : manager.field_0x90;
}

// The sound a handle names while it is still the one the handle was made for.
inline UnkSound* GetSoundObject_l024e28(const base::snd::SoundHandle* handle) {
    if (handle->ref && handle->serial != -1 && handle->ref->serial == handle->serial)
        return handle->ref->object;
    return nullptr;
}

base::snd::SoundHandle CSoundManager_PlayPresetFromIdPath(UnkDropTarget* self, const UnkStrIdPathPair* ids, void* a, u32 b) {
    const UnkSoundSource_l024e28* source = reinterpret_cast<const UnkSoundSource_l024e28*>(ids);
    UnkAudioPreset_l024e28* preset = nullptr;
    if (source->id.data != &g_string_pool->empty && source->path.data != &g_file_path_pool->empty) {
        preset = source->preset;
        if (preset && !fn_710009d50c(preset->refl_GetDynamicClass(), fn_710102df18()))
            preset = nullptr;
    }
    if (!fn_710102423c(self, reinterpret_cast<UnkAudioPreset_b0038*>(preset)))
        return g_unk_7108b6c460;

    u32 index = PlayIndex_l024e28(*reinterpret_cast<UnkSoundManager_l024e28*>(self), b);
    UnkInlineSoundDesc sound;
    fn_7101037bc0(reinterpret_cast<UnkSoundDef*>(preset), &sound, static_cast<f32*>(a), index);

    base::snd::SoundHandle handle;
    if (sound.path.data == &g_file_path_pool->empty && preset->field_0x5a8 > 0.0f) {
        handle = g_unk_7108b6c460;
    } else {
        if (preset->field_0x574)
            handle = g_unk_7108b6c460;
        else
            handle = fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(&sound));
        if (GetSoundObject_l024e28(&handle))
            fn_71010244a8(self, handle);
    }
    return handle;
}
