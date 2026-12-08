// CAudioComponent's unit (tools/tu_map.py): stops the first live sound link that plays a given preset,
// fading out its sound or the slots that share its name, then restarts the preset's level fade when no
// other link plays it. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAudioComponent.h"
#include "game/UnkTU50.h"
#include "reflected/sound/CAudioPreset.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::snd::SoundHandle;

struct UnkAudioSound_ovb0015;
void fn_710071f878(UnkAudioSound_ovb0015* self);
struct UnkStruct_710071faf4;
void fn_710071faf4(UnkStruct_710071faf4* self, const UnkStruct_710071faf4* other);
void fn_7100d7c604(void* manager, void* sound);

// A handle on an effect: the record holding it and the record's count when the handle was taken.
struct UnkEffectRecord_l719e40 {
    void* object;
    s64 serial;
};
struct UnkEffectHandle_l719e40 {
    UnkEffectRecord_l719e40* ref;
    s64 serial;
};

// The preset a link plays.
struct UnkAudioPreset_l719e40 {
    virtual const base::reflection::CClass* refl_GetDynamicClass() const;
    u8 pad_0x8[0x5ac];
    f32 field_0x5b4;
    u8 pad_0x5b8[0x8];
    f32 field_0x5c0;
};
static_assert(__builtin_offsetof(UnkAudioPreset_l719e40, field_0x5c0) == 0x5c0, "preset layout");

struct UnkAudioEvent_l719e40 {
    u8 pad_0x0[0x10];
    UnkAudioPreset_l719e40* preset;
};

// A sound slot (0xd0 bytes).
struct UnkAudioSlot_l719e40 {
    u8 pad_0x0[0x20];
    const void* name;  // 0x20
    u8 field_0x28[0x30];
    f32 fade;  // 0x58
    u8 pad_0x5c[0x1a];
    bool field_0x76;
    u8 pad_0x77;
    SoundHandle handle;  // 0x78
    UnkEffectHandle_l719e40 effect;  // 0x88
    u8 pad_0x98[0x28];
    bool stopped;  // 0xc0
    u8 pad_0xc1[0xf];
};
static_assert(sizeof(UnkAudioSlot_l719e40) == 0xd0, "slot layout");

// A sound link (0xb0 bytes).
struct UnkAudioLink_l719e40 {
    SoundHandle handle;  // 0x0
    UnkEffectHandle_l719e40 effect;  // 0x10
    u8 pad_0x20[0x18];
    const void* name;  // 0x38
    u8 field_0x40[0x4e];
    bool field_0x8e;
    u8 pad_0x8f;
    StringPoolEntry* id;  // 0x90
    StringPoolEntry* path;  // 0x98
    UnkAudioPreset_l719e40* preset;  // 0xa0
    bool stopped;  // 0xa8
    bool done;  // 0xa9
    u8 pad_0xaa[0x6];
};
static_assert(sizeof(UnkAudioLink_l719e40) == 0xb0, "link layout");

// A preset's level fade (0x18 bytes).
struct UnkAudioFade_l719e40 {
    f32 field_0x0;
    f32 current;  // 0x4
    f32 start;  // 0x8
    f32 time;  // 0xc
    f32 target;  // 0x10
    f32 field_0x14;
};

struct UnkAudioSlots_l719e40 {
    UnkAudioSlot_l719e40* data;
    u32 count;

    UnkAudioSlot_l719e40* end() { return &data[count]; }

    UnkAudioSlot_l719e40* Erase(UnkAudioSlot_l719e40* it) {
        u32 index = it - data;
        if (index < count) {
            fn_710071f878(reinterpret_cast<UnkAudioSound_ovb0015*>(&data[index]));
            for (u32 i = index; i < count - 1; ++i) {
                fn_710071faf4(reinterpret_cast<UnkStruct_710071faf4*>(&data[i]),
                              reinterpret_cast<const UnkStruct_710071faf4*>(&data[i + 1]));
                fn_710071f878(reinterpret_cast<UnkAudioSound_ovb0015*>(&data[i + 1]));
            }
            count = count - 1;
        }
        return &data[index];
    }
};

struct UnkAudioFades_l719e40 {
    UnkAudioFade_l719e40* values;
    const UnkAudioPreset_l719e40** keys;
    u32 count;

    UnkAudioFade_l719e40* Find(const UnkAudioPreset_l719e40* key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }
};

struct UnkAudioComponent_l719e40 {
    u8 pad_0x0[0x30];
    void* field_0x30;
    u8 pad_0x38[0x10];
    UnkAudioSlots_l719e40 slots;  // 0x48
    u8 pad_0x58[0x18];
    UnkAudioLink_l719e40* links;  // 0x70
    u32 link_count;  // 0x78
    u8 pad_0x7c[0x1c];
    UnkAudioFades_l719e40 fades;  // 0x98
};
static_assert(__builtin_offsetof(UnkAudioComponent_l719e40, fades) == 0x98, "component layout");

static inline UnkSound* Resolve(const SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return handle.ref->object;
    return nullptr;
}

static inline void* Resolve(const UnkEffectHandle_l719e40& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return handle.ref->object;
    return nullptr;
}

static inline UnkSound* Current(const SoundHandle& handle) {
    return handle.ref->serial == handle.serial ? handle.ref->object : nullptr;
}

// Whether two times are within a millisecond.
static inline bool IsNear(f32 a, f32 b) {
    return !(a + 0.001f < b) && !(a - 0.001f > b);
}

void fn_7100719e40(UnkAudioComponent_l719e40* self, UnkAudioEvent_l719e40* event, f32 fade, f32 b) {
    UnkAudioLink_l719e40* link = self->links;
    UnkAudioLink_l719e40* links_end = link + self->link_count;
    const UnkAudioPreset_l719e40* key = event->preset;
    for (;; ++link) {
        if (link == links_end)
            return;
        if (!link->done && link->preset == key)
            break;
    }

    if (Resolve(link->handle)) {
        fn_7100719894(self, link->handle, fade, b);
        void* effect = Resolve(link->effect);
        if (!effect) {
            if (link->field_0x8e)
                fn_7100d7c604(self->field_0x30, link->field_0x40);
        } else {
            fn_7100072328(effect, fade, b);
        }
    } else {
        UnkAudioSlot_l719e40* it = self->slots.data;
        while (it != self->slots.end()) {
            if (it->name != link->name) {
                ++it;
                continue;
            }
            UnkSound* sound = Resolve(it->handle);
            if (!sound) {
                it->stopped = true;
                ++it;
                continue;
            }
            f32 time = fade;
            if (fade < 0.0f)
                time = it->fade;
            if (it->stopped && !IsNear(time, 0.0f) && IsNear(time, sound->field_0x100)) {
                ++it;
                continue;
            }
            it->stopped = true;
            fn_7100105a80(Current(it->handle), time, b);
            if (void* effect = Resolve(it->effect))
                fn_7100072328(effect, time, b);
            else if (it->field_0x76)
                fn_7100d7c604(self->field_0x30, it->field_0x28);
            it = self->slots.Erase(it);
            --g_unk_717270f61c;
        }
    }
    link->stopped = true;

    UnkAudioPreset_l719e40* preset = link->preset;
    u32 playing = 0;
    for (u32 i = 0; i < self->link_count; ++i) {
        if (self->links[i].preset == preset)
            ++playing;
    }
    if (playing <= 1) {
        UnkAudioFade_l719e40* entry = self->fades.Find(preset);
        if (entry != &self->fades.values[self->fades.count] && entry->time < 1.0f &&
            link->id != &g_string_pool->empty && preset && link->path != &g_file_path_pool->empty &&
            fn_710009d50c(preset->refl_GetDynamicClass(), sound::CAudioPreset::refl_GetClass()) &&
            entry->time < 1.0f) {
            f32 current = entry->current;
            f32 scale = (1.0f - current) / (1.0f - preset->field_0x5b4);
            f32 target = preset->field_0x5c0 * scale;
            entry->start = current;
            entry->time = 1.0f;
            entry->field_0x14 = 0.0f;
            entry->target = target;
        }
    }
    link->done = true;
}
