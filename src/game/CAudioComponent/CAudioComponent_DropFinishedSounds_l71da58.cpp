// CAudioComponent's unit: drops the sound slots that no longer play and counts the ones that do. A dropped slot's
// preset link (an audio preset with the slot's name) is marked, and when no other link uses that preset its fade
// entry is restarted towards 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/AudioSoundSlots.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::reflection::ReflectedObject;


// A sound slot of the component (0xd0 bytes): copied with fn_710071faf4, released with fn_710071f878.
struct UnkAudioSound_l71da58 {
    u8 pad_0x0[0x20];
    base::UnkPooledString name;  // 0x20
    u8 pad_0x28[0x78 - 0x28];
    base::snd::SoundHandle handle;  // 0x78
    u8 pad_0x88[0xb0 - 0x88];
    f32 field_0xb0;
    u8 pad_0xb4[0xc4 - 0xb4];
    bool keep : 1;  // 0xc4 bit 0: kept while field_0xb0 is not positive
    u8 pad_0xc5[0xd0 - 0xc5];

    UnkAudioSound_l71da58(UnkAudioSound_l71da58&& other) {
        fn_710071faf4(reinterpret_cast<UnkStruct_710071faf4*>(this),
                      reinterpret_cast<const UnkStruct_710071faf4*>(&other));
    }
    ~UnkAudioSound_l71da58() { fn_710071f878(reinterpret_cast<UnkAudioSound_ovb0015*>(this)); }
};
static_assert(sizeof(UnkAudioSound_l71da58) == 0xd0, "UnkAudioSound_l71da58 layout");

// The component's array of sound slots (a base::global::CRntVector).
struct UnkAudioSounds_l71da58 {
    UnkAudioSound_l71da58* data;
    u32 count;
    u8 pad_0xc[0x28 - 0xc];

    // Destroys the slot at `index` and moves the later ones down.
    void EraseAt(u32 index) {
        if (index < count) {
            data[index].~UnkAudioSound_l71da58();
            for (u64 i = index; i < count - 1; ++i) {
                UnkAudioSound_l71da58* slot = &data[i];
                new (slot) UnkAudioSound_l71da58(static_cast<UnkAudioSound_l71da58&&>(slot[1]));
                (&data[i])[1].~UnkAudioSound_l71da58();
            }
            --count;
        }
    }
};

// A sound link of the component (0xb0 bytes).
struct UnkAudioLink_l71da58 {
    u8 pad_0x0[0x90];
    base::UnkPooledString name;  // 0x90
    base::UnkPooledString path;  // 0x98
    ReflectedObject* resource;  // 0xa0
    u8 pad_0xa8;
    bool released;  // 0xa9
    u8 pad_0xaa[0xb0 - 0xaa];
};
static_assert(sizeof(UnkAudioLink_l71da58) == 0xb0, "UnkAudioLink_l71da58 layout");

// A sound::CAudioPreset.
struct UnkAudioPreset_l71da58 : ReflectedObject {
    u8 pad_0x8[0x58 - 0x8];
    base::UnkPooledString name;  // 0x58
    u8 pad_0x60[0x5b4 - 0x60];
    f32 field_0x5b4;
    u8 pad_0x5b8[0x5c0 - 0x5b8];
    f32 field_0x5c0;
};

// A fade of a preset (0x18 bytes).
struct UnkAudioFade_l71da58 {
    u32 field_0x0;
    f32 value;     // 0x4
    f32 from;      // 0x8
    f32 to;        // 0xc
    f32 duration;  // 0x10
    f32 time;      // 0x14
};

// The fades by preset: values and keys side by side.
struct UnkAudioFadeMap_l71da58 {
    UnkAudioFade_l71da58* values;  // 0x0
    const void** keys;             // 0x8
    u32 count;                     // 0x10

    UnkAudioFade_l71da58* Find(const void* key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return &values[count];
    }
};

struct UnkAudioComponent_l71da58 {
    u8 pad_0x0[0x48];
    UnkAudioSounds_l71da58 sounds;  // 0x48
    UnkAudioLink_l71da58* links;    // 0x70
    u32 link_count;                 // 0x78
    u8 pad_0x7c[0x98 - 0x7c];
    UnkAudioFadeMap_l71da58 fades;  // 0x98
    u8 pad_0xb0[0xe8 - 0xb0];
    u32 playing;  // 0xe8

    // How many links use the resource of `link`.
    u32 CountUsers(const UnkAudioLink_l71da58* link) const {
        if (link_count == 0)
            return 0;
        u32 users = 0;
        for (const UnkAudioLink_l71da58 *other = links, *last = other + link_count; other != last; ++other)
            if (other->resource == link->resource)
                ++users;
        return users;
    }
};
static_assert(__builtin_offsetof(UnkAudioComponent_l71da58, playing) == 0xe8, "UnkAudioComponent_l71da58 layout");

void fn_710071da58(UnkAudioComponent_l71da58* self) {
    self->playing = 0;
    UnkAudioSound_l71da58* it = self->sounds.data;
    while (self->sounds.data + self->sounds.count != it) {
        if (it->handle.Get() || (it->keep && it->field_0xb0 <= 0.0f)) {
            if (it->handle.Get())
                ++self->playing;
            ++it;
            continue;
        }
        if (it->name.data != &g_string_pool->empty) {
            for (UnkAudioLink_l71da58 *link = self->links, *end = link + self->link_count; link != end; ++link) {
                if (link->name.data == &g_string_pool->empty || link->path.data == &g_file_path_pool->empty)
                    continue;
                ReflectedObject* resource = link->resource;
                if (!resource || !fn_710009d50c(resource->refl_GetDynamicClass(), fn_710102df18()))
                    continue;
                UnkAudioPreset_l71da58* preset = static_cast<UnkAudioPreset_l71da58*>(resource);
                if (preset->name.data != it->name.data)
                    continue;
                // The last link to the preset restarts its fade towards 1.
                if (self->CountUsers(link) <= 1) {
                    UnkAudioFade_l71da58* fade = self->fades.Find(link->resource);
                    if (fade != &self->fades.values[self->fades.count] && fade->to < 1.0f) {
                        f32 value = fade->value;
                        f32 remaining = (1.0f - value) / (1.0f - preset->field_0x5b4);
                        f32 duration = preset->field_0x5c0 * remaining;
                        fade->from = value;
                        fade->to = 1.0f;
                        fade->time = 0.0f;
                        fade->duration = duration;
                    }
                }
                link->released = true;
                break;
            }
        }
        u32 index = it - self->sounds.data;
        self->sounds.EraseAt(index);
        it = self->sounds.data + index;
    }
}
