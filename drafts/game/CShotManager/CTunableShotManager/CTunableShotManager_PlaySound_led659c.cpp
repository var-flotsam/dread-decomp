// CShotManager::CTunableShotManager unit: plays one of the manager's sound presets and, in mode 3, keeps
// the handle (other modes fade the kept sounds out first).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdint>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/sound/CSoundManager.h"
#include "reflected/sound/CAudioPreset.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::reflection::ReflectedObject;
using base::snd::SoundHandle;

// A reference to a preset: its id, its file and the loaded object.
struct UnkShotPresetRef_led659c {
    CStrId id;
    CFilePathStrId path;
    ReflectedObject* object;
};

// The part of an audio preset read here.
struct UnkShotAudioPreset_led659c {
    u8 pad_0x0[0x57c];
    f32 field_0x57c;
};

// A kept sound.
struct UnkShotSound_led659c {
    SoundHandle handle;

    explicit UnkShotSound_led659c(const SoundHandle& h) : handle(h) {}
    UnkShotSound_led659c(const UnkShotSound_led659c& other) : handle(other.handle) {}
};

// The play settings of mode 3.
struct UnkShotSoundParams_led659c {
    f32 field_0x0;
    f32 field_0x4;
    bool field_0x8;

    UnkShotSoundParams_led659c(f32 a, f32 b, bool c) : field_0x0(a), field_0x4(b), field_0x8(c) {}
};

struct UnkTunableShotManager_led659c {
    u8 pad_0x0[0x6c8];
    UnkShotPresetRef_led659c presets[15][8];  // 0x6c8
    f32 field_0x1208;
    base::global::CRntVector<UnkShotSound_led659c> sounds;  // 0x1210
};
static_assert(__builtin_offsetof(UnkTunableShotManager_led659c, field_0x1208) == 0x1208, "layout");
static_assert(__builtin_offsetof(UnkTunableShotManager_led659c, sounds) == 0x1210, "layout");

using UnkPlayAtFn_led659c = SoundHandle (*)(UnkEntityWithSound*, const void*, void*, void*, u32);

// Statics of this TU that aren't reconstructed: padding that puts the settings static at its original
// offset in the TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0xc];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_7100ed659c(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the 12 bytes of statics between the guard and the settings static
SoundHandle fn_7100ed659c(UnkTunableShotManager_led659c* self, void* source, u32 group, u32 index, u32 mode) {
    UnkShotPresetRef_led659c& ref = self->presets[group][index];
    SoundHandle handle;
    if (ref.id.data == &g_string_pool->empty || ref.path.data == &g_file_path_pool->empty) {
        handle.ref = nullptr;
        handle.serial = -1;
    } else {
        ReflectedObject* object = ref.object;
        UnkShotAudioPreset_led659c* preset = nullptr;
        if (object && fn_710009d50c(object->refl_GetDynamicClass(), sound::CAudioPreset::refl_GetClass()))
            preset = reinterpret_cast<UnkShotAudioPreset_led659c*>(object);
        const UnkShotSoundParams_led659c* params = nullptr;
        if (mode == 3) {
            if (self->field_0x1208 > 1e-5f)
                return SoundHandle{nullptr, -1};
            static UnkShotSoundParams_led659c s_params(1.4f, -1.0f, true);
            params = &s_params;
        } else {
            self->field_0x1208 = preset->field_0x57c;
            if (self->sounds.count != 0) {
                UnkShotSound_led659c* kept = self->sounds.data;
                UnkShotSound_led659c* const end = kept + self->sounds.count;
                do {
                    if (UnkSound* sound = kept->handle.Get())
                        fn_7100105a80(sound, 0.2f, 0.0f);
                    ++kept;
                } while (kept != end);
            }
            self->sounds.Clear();
        }
        void* settings = const_cast<UnkShotSoundParams_led659c*>(params);
        if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310))
            handle = reinterpret_cast<UnkPlayAtFn_led659c>(&fn_7100d7c42c)(
                reinterpret_cast<UnkEntityWithSound*>(player), &ref, source, settings, mode);
        else
            handle = fn_7101024b28(g_unk_7101d47318, &ref, source, settings, mode);
    }
    if (mode == 3 && handle.Get())
        self->sounds.EmplaceBack(UnkShotSound_led659c(SoundHandle{handle.ref, handle.serial}));
    return handle;
}
