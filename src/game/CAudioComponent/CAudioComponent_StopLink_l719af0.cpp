// CAudioComponent (tools/tu_map.py unit 1148): stops the link of a sound handle and, when no other link uses
// its audio preset, starts the preset's release ramp in the component's preset table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAssetLink.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CAudioComponent.h"
#include "reflected/base/core/CAsset.h"
#include "types.h"

using base::core::CAsset;

struct UnkAudioComponent_ovb0015;
struct UnkAudioLink_ovb0015;
UnkAudioLink_ovb0015* CAudioComponent_FindLinkBySoundHandle(UnkAudioComponent_ovb0015* self, const base::snd::SoundHandle* handle);

// An audio preset's two release parameters.
struct UnkAudioPreset_l719af0 : CAsset {
    u8 pad_0x58[0x55c];
    f32 field_0x5b4;
    u8 pad_0x5b8[0x8];
    f32 field_0x5c0;
};
static_assert(__builtin_offsetof(UnkAudioPreset_l719af0, field_0x5c0) == 0x5c0, "layout");

struct UnkAudioLink_l719af0 {
    base::snd::SoundHandle handle;  // 0x0
    u8 pad_0x10[0x80];
    base::core::CAssetLink asset;  // 0x90
    bool field_0xa8;
    bool stopped;  // 0xa9
    u8 pad_0xaa[0x6];
};
static_assert(sizeof(UnkAudioLink_l719af0) == 0xb0, "layout");

// One preset's state in the component's table.
struct UnkPresetState_l719af0 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
};

// Values and keys in two arrays sharing one count.
struct UnkPresetTable_l719af0 {
    UnkPresetState_l719af0* values;  // 0x0
    CAsset** keys;                   // 0x8
    u32 count;                       // 0x10

    UnkPresetState_l719af0* Find(CAsset* key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }
};

struct UnkAudioComponent_l719af0 {
    u8 pad_0x0[0x70];
    base::global::CRntVector<UnkAudioLink_l719af0> links;  // 0x70
    UnkPresetTable_l719af0 presets;                        // 0x98

    // How many links use the asset's resource.
    u32 CountUsers(const base::core::CAssetLink& asset) const {
        if (links.count == 0)
            return 0;
        u32 users = 0;
        for (const UnkAudioLink_l719af0& link : links) {
            if (link.asset.resource == asset.resource)
                ++users;
        }
        return users;
    }
};
static_assert(__builtin_offsetof(UnkAudioComponent_l719af0, presets) == 0x98, "layout");

// Starts the release ramp of the link's preset when no other link uses that preset.
static inline void ReleasePreset(UnkAudioComponent_l719af0* self, UnkAudioLink_l719af0* link) {
    if (self->CountUsers(link->asset) > 1)
        return;
    CAsset* resource = link->asset.resource;
    UnkPresetState_l719af0* state = self->presets.Find(resource);
    if (state == &self->presets.values[self->presets.count] || !(state->field_0xc < 1.0f))
        return;
    if (link->asset.ids.id.data == &g_string_pool->empty || link->asset.ids.path.data == &g_file_path_pool->empty ||
        !resource)
        return;
    if (!fn_710009d50c(resource->refl_GetDynamicClass(), fn_710102df18()) || !(state->field_0xc < 1.0f))
        return;
    UnkAudioPreset_l719af0* preset = static_cast<UnkAudioPreset_l719af0*>(resource);
    f32 start = state->field_0x4;
    f32 remaining = (1.0f - start) / (1.0f - preset->field_0x5b4);
    f32 level = preset->field_0x5c0 * remaining;
    state->field_0x8 = start;
    state->field_0xc = 1.0f;
    state->field_0x14 = 0.0f;
    state->field_0x10 = level;
}

void fn_7100719af0(UnkAudioComponent_l719af0* self, base::snd::SoundHandle handle, f32 a, f32 b) {
    base::snd::SoundHandle key = handle;
    UnkAudioLink_l719af0* link = reinterpret_cast<UnkAudioLink_l719af0*>(CAudioComponent_FindLinkBySoundHandle(
        reinterpret_cast<UnkAudioComponent_ovb0015*>(self), &key));
    if (!link)
        return;
    if (link->handle.Get())
        fn_7100719894(self, handle, a, b);
    link->field_0xa8 = true;
    ReleasePreset(self, link);
    link->stopped = true;
}
