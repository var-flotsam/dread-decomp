// CAudioComponent (tools/tu_map.py unit 1148): stops the first live sound link that plays an event's audio preset,
// fading out its sound or, when that is gone, the sound slots with its name. When no other link uses the preset,
// the preset's release ramp starts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAssetLink.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAudioComponent.h"
#include "game/UnkAudioElementArray_710071f878.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU50.h"
#include "reflected/base/core/CAsset.h"
#include "types.h"

using base::core::CAsset;

// An audio preset's two release parameters.
struct UnkAudioPreset_l719e40 : CAsset {
    u8 pad_0x58[0x55c];
    f32 field_0x5b4;
    u8 pad_0x5b8[0x8];
    f32 field_0x5c0;
};
static_assert(__builtin_offsetof(UnkAudioPreset_l719e40, field_0x5c0) == 0x5c0, "layout");

struct UnkAudioLink_l719e40 {
    base::snd::SoundHandle handle;       // 0x0
    UnkSerialRef_7100719894 field_0x10;  // a handle on a rumble
    u8 pad_0x20[0x18];
    const void* name;  // 0x38: the sound's string id
    u64 path;          // 0x40: the sound's file-path id
    u8 pad_0x48[0x46];
    bool field_0x8e;
    base::core::CAssetLink asset;  // 0x90
    bool field_0xa8;
    bool stopped;  // 0xa9
    u8 pad_0xaa[0x6];
};
static_assert(sizeof(UnkAudioLink_l719e40) == 0xb0, "layout");

// One preset's state in the component's table.
struct UnkPresetState_l719e40 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
};

// What a sound plays: the audio preset it names.
struct UnkAudioEvent_l719e40 {
    u8 pad_0x0[0x10];
    CAsset* resource;  // 0x10
};

struct UnkAudioComponent_l719e40 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x48 - 0x38];
    // 0x48: the component's array of sound slots.
    UnkAudioElementArray_710071f878 sounds;
    base::global::CRntVector<UnkAudioLink_l719e40> links;  // 0x70
    base::global::CRntSmallDictionary<CAsset*, UnkPresetState_l719e40> presets;  // 0x98

    // The first live link that plays the event.
    UnkAudioLink_l719e40* FindLink(const UnkAudioEvent_l719e40* event) {
        UnkAudioLink_l719e40* link = links.data;
        UnkAudioLink_l719e40* end = link + links.count;
        const CAsset* resource = event->resource;
        for (; link != end; ++link) {
            if (!link->stopped && link->asset.resource == resource)
                return link;
        }
        return nullptr;
    }

    // How many links use the asset's resource.
    u32 CountUsers(const base::core::CAssetLink& asset) const {
        if (links.count == 0)
            return 0;
        u32 users = 0;
        for (const UnkAudioLink_l719e40& link : links) {
            if (link.asset.resource == asset.resource)
                ++users;
        }
        return users;
    }
};
static_assert(__builtin_offsetof(UnkAudioComponent_l719e40, presets) == 0x98, "layout");

// Starts the release ramp of the link's preset when no other link uses that preset.
static inline void ReleasePreset(UnkAudioComponent_l719e40* self, UnkAudioLink_l719e40* link) {
    if (self->CountUsers(link->asset) > 1)
        return;
    CAsset* resource = link->asset.resource;
    UnkPresetState_l719e40* state = self->presets.Find(resource);
    if (state == &self->presets.values[self->presets.count] || !(state->field_0xc < 1.0f))
        return;
    if (link->asset.ids.id.data == &g_string_pool->empty || link->asset.ids.path.data == &g_file_path_pool->empty ||
        !resource)
        return;
    if (!fn_710009d50c(resource->refl_GetDynamicClass(), fn_710102df18()) || !(state->field_0xc < 1.0f))
        return;
    UnkAudioPreset_l719e40* preset = static_cast<UnkAudioPreset_l719e40*>(resource);
    f32 start = state->field_0x4;
    f32 remaining = (1.0f - start) / (1.0f - preset->field_0x5b4);
    f32 level = preset->field_0x5c0 * remaining;
    state->field_0x8 = start;
    state->field_0xc = 1.0f;
    state->field_0x14 = 0.0f;
    state->field_0x10 = level;
}

// Whether a time is within a thousandth of `other`.
static inline bool IsNearly(f32 time, f32 other) {
    return time - 0.001f <= other && time + 0.001f >= other;
}

// Fades the rumble of a slot or a link out, or stops the owner's when it has none.
static inline void FadeRumble(UnkAudioComponent_l719e40* self, const UnkSerialRef_7100719894& handle,
                              const bool& flag, u64* path, f32 time, f32 value) {
    if (void* rumble = handle.Get())
        fn_7100072328(rumble, time, value);
    else if (flag)
        fn_7100d7c604(self->owner, path);
}

// Fades out every slot with the name and drops it.
static inline void StopSlots(UnkAudioComponent_l719e40* self, const UnkAudioLink_l719e40* link, f32 time, f32 value) {
    if (self->sounds.count == 0)
        return;
    UnkAudioElement_710071f878* it = self->sounds.data;
    do {
        if (it->field_0x20 != link->name) {
            ++it;
            continue;
        }
        UnkSound* sound = it->handle.Get();
        if (!sound) {
            it->field_0xc0 = true;
            ++it;
            continue;
        }
        // A negative time asks for the slot's own.
        f32 fade = time < 0.0f ? it->field_0x58 : time;
        // Already fading out over (about) this time: leave it.
        if (it->field_0xc0 && !IsNearly(fade, 0.0f) && IsNearly(fade, sound->field_0x100)) {
            ++it;
            continue;
        }
        it->field_0xc0 = true;
        fn_7100105a80(it->handle.Get(), fade, value);
        FadeRumble(self, it->field_0x88, it->field_0x76, &it->field_0x28, fade, value);
        u32 index = it - self->sounds.data;
        self->sounds.EraseAt(index);
        it = self->sounds.data + index;
        --g_unk_717270f61c;
    } while (self->sounds.data + self->sounds.count != it);
}

void fn_7100719e40(UnkAudioComponent_l719e40* self, const UnkAudioEvent_l719e40* event, f32 time, f32 value) {
    UnkAudioLink_l719e40* link = self->FindLink(event);
    if (!link)
        return;
    if (link->handle.Get()) {
        fn_7100719894(self, link->handle, time, value);
        FadeRumble(self, link->field_0x10, link->field_0x8e, &link->path, time, value);
    } else {
        StopSlots(self, link, time, value);
    }
    link->field_0xa8 = true;
    ReleasePreset(self, link);
    link->stopped = true;
}
