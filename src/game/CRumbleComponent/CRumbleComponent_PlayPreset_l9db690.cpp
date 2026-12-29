// CRumbleComponent's unit (tools/tu_map.py): plays the rumble of an audio preset at a position,
// filling the rumble's parameters from the preset (fn_71009dae9c) and starting it, named or not.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdint>

#include "base/UnkNoArg.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleDesc.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CRumbleComponent.h"
#include "game/UnkHandle.h"
#include "game/UnkHyperBeamEffectHandle.h"
#include "game/UnkRumbleOffset.h"
#include "game/UnkTU50.h"
#include "reflected/sound/CAudioPreset.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct CRumbleComponent;
struct UnkHyperBeamEffectDesc;
struct UnkSoundDef;
struct UnkRumbleDesc_l9dae9c;

// The part of an audio preset the rumble reads.
struct UnkAudioPreset_l9db690 {
    u8 pad_0x0[0x60];
    CStrId name;  // 0x60
    u8 pad_0x68[0x55d];
    bool named;  // 0x5c5
    bool flag_a;  // 0x5c6
    bool flag_b;  // 0x5c7
};

// A reference to a preset: its id, its file and the loaded object.
struct UnkPresetRef_l9db690 {
    CStrId id;
    CFilePathStrId path;
    ReflectedObject* object;
};

UnkHandle fn_71009db690(CRumbleComponent* self, void* a, void* b, void* c, u32 index) {
    const UnkPresetRef_l9db690* ref = static_cast<const UnkPresetRef_l9db690*>(a);
    f32* scales = static_cast<f32*>(c);
    UnkRumbleDesc desc;
    if (ref->id.data == &g_string_pool->empty || ref->path.data == &g_file_path_pool->empty)
        return g_unk_7101d586c0;
    ReflectedObject* object = ref->object;
    if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), sound::CAudioPreset::refl_GetClass()))
        return g_unk_7101d586c0;
    UnkAudioPreset_l9db690* preset = reinterpret_cast<UnkAudioPreset_l9db690*>(object);

    // fn_71009dae9c does not read its first argument (src/game/CRumbleComponent/).
    using FillFn = void (*)(UnkNoArg, UnkAudioPreset_l9db690*, f32*, u32, UnkRumbleDesc*);
    reinterpret_cast<FillFn>(&fn_71009dae9c)(UnkNoArg(), preset, scales, index, &desc);
    desc.offset = *static_cast<const UnkRumbleOffset*>(b);
    if (preset->named) {
        UnkHyperBeamEffectHandle handle =
            fn_71009da8f4(self, reinterpret_cast<const UnkHyperBeamEffectDesc*>(&desc), &preset->name,
                          preset->flag_a, preset->flag_b, false);
        return reinterpret_cast<const UnkHandle&>(handle);
    }
    return fn_71009dacbc(self, reinterpret_cast<const UnkRumbleParams*>(&desc), preset->flag_a, preset->flag_b, false);
}
