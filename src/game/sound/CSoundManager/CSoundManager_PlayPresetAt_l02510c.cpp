// sound::CSoundManager's unit (tools/tu_map.py): plays the audio preset a sound source names at a given
// position, once the manager accepts it (fn_710102423c), and registers the playing sound (fn_71010244a8).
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
struct UnkDropTarget;
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkSoundDef;
struct UnkAudioPreset_b0038;

struct UnkAudioPreset_l02510c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x56c];
    u32 field_0x574;
    u8 pad_0x578[0x30];
    f32 field_0x5a8;
};
static_assert(__builtin_offsetof(UnkAudioPreset_l02510c, field_0x5a8) == 0x5a8, "layout");

struct UnkSoundSource_l02510c {
    CStrId id;
    CFilePathStrId path;
    UnkAudioPreset_l02510c* preset;
};

struct UnkSoundManager_l02510c {
    u8 pad_0x0[0x90];
    u32 field_0x90;
};

inline u32 PlayIndex_l02510c(const UnkSoundManager_l02510c& manager, u32 index) {
    return index ? index : manager.field_0x90;
}

inline UnkSound* GetSoundObject_l02510c(const base::snd::SoundHandle* handle) {
    if (handle->ref && handle->serial != -1 && handle->ref->serial == handle->serial)
        return handle->ref->object;
    return nullptr;
}

base::snd::SoundHandle fn_710102510c(UnkDropTarget* self, const UnkStrIdPathPair* ids, const f32* position, void* scales, u32 b) {
    const UnkSoundSource_l02510c* source = reinterpret_cast<const UnkSoundSource_l02510c*>(ids);
    UnkAudioPreset_l02510c* preset = nullptr;
    if (source->id.data != &g_string_pool->empty && source->path.data != &g_file_path_pool->empty) {
        preset = source->preset;
        if (preset && !fn_710009d50c(preset->refl_GetDynamicClass(), fn_710102df18()))
            preset = nullptr;
    }
    if (!fn_710102423c(self, reinterpret_cast<UnkAudioPreset_b0038*>(preset)))
        return g_unk_7108b6c460;

    u32 index = PlayIndex_l02510c(*reinterpret_cast<UnkSoundManager_l02510c*>(self), b);
    UnkInlineSoundDesc sound;
    fn_7101037bc0(reinterpret_cast<UnkSoundDef*>(preset), &sound, static_cast<f32*>(scales), index);

    base::snd::SoundHandle handle;
    if (sound.path.data == &g_file_path_pool->empty && preset->field_0x5a8 > 0.0f) {
        handle = g_unk_7108b6c460;
    } else {
        sound.position[0] = position[0];
        sound.position[1] = position[1];
        sound.position[2] = position[2];
        if (preset->field_0x574)
            handle = fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(&sound));
        else
            handle = g_unk_7108b6c460;
        if (GetSoundObject_l02510c(&handle))
            fn_71010244a8(self, handle);
    }
    return handle;
}
