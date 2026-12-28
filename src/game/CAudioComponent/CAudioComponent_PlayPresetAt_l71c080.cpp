// CAudioComponent unit: plays the audio preset an asset link names at a position, with its rumble, and keeps the
// playing sound in a sound link of the component (the same as fn_710071ce1c, which plays it on the owner). A
// sound of the preset that already plays only takes the new levels; a preset with a dim time starts or continues
// its volume fade.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAsset.h"
#include "base/core/CAssetLink.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CAudioComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkHandle.h"
#include "game/UnkHandleTarget.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2647.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU32.h"
#include "game/UnkTU50.h"
#include "game/sound/CSoundManager.h"
#include "reflected/sound/CAudioPreset.h"
#include "types.h"

using base::core::CAssetLink;
using base::global::CFilePathStrId;
using base::global::CStrId;
using sound::CAudioPreset;

struct UnkEntitySoundComponent;

UnkHandle fn_7100d7c740(UnkEntityWithSound* self, void* a, void* b, void* c, u32 d);

// What this function reads of a playing sound.
struct UnkPlayingSound_l71c080 {
    u8 pad_0x0[0x90];
    CFilePathStrId path;  // 0x90
    u8 pad_0x98[0x84];
    bool field_0x11c;
    u8 pad_0x11d[0x5];
    bool field_0x122;
    u8 pad_0x123;
    bool field_0x124;
};
static_assert(__builtin_offsetof(UnkPlayingSound_l71c080, field_0x124) == 0x124, "layout");

// The sound a stored handle is on, null once it is gone.
inline UnkPlayingSound_l71c080* Resolve_l71c080(const base::snd::SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return reinterpret_cast<UnkPlayingSound_l71c080*>(handle.ref->object);
    return nullptr;
}

// The same for a handle just taken: the empty handle is tested first.
template <class T = UnkPlayingSound_l71c080>
inline T* GetSound_l71c080(const base::snd::SoundHandle& handle) {
    if (handle.ref && ((handle.serial != -1) & (handle.ref->serial == handle.serial)))
        return reinterpret_cast<T*>(handle.ref->object);
    return nullptr;
}

// The rumble a handle is on, null once it is gone.
inline void* GetRumble_l71c080(const UnkHandle& handle) {
    if (handle.target && handle.target->field_0x8 == handle.serial && handle.serial != (u64)-1)
        return handle.target->field_0x0;
    return nullptr;
}

// The levels a sound is started with.
struct UnkSoundLevels_l71c080 {
    f32 volume = -1.0f;
    f32 pitch = -1.0f;
    bool active = true;
};

// A counted reference to an asset.
struct UnkAssetRef_l71c080 {
    base::core::CAsset* ptr;

    UnkAssetRef_l71c080(const UnkAssetRef_l71c080& other) : ptr(nullptr) {
        if (base::core::CAsset* asset = other.ptr) {
            ++asset->ref_count;
            if (base::core::CAsset* held = ptr; held && --held->ref_count == 0)
                fn_710001737c(held);
            ptr = asset;
        }
    }
};

// A sound link's own copy of the asset link it plays.
struct UnkPresetLink_l71c080 {
    CStrId id;
    CFilePathStrId path;
    UnkAssetRef_l71c080 preset;

    ~UnkPresetLink_l71c080();  // fn_7100026f70
};

struct UnkWords_l71c080 {
    u32 field_0x0[5];
};
struct UnkLinkSettings_l71c080 {
    u8 field_0x0[0x3b];
};

// A sound link: a playing sound with its rumble and the preset it plays.
struct UnkAudioLink_l71c080 {
    base::snd::SoundHandle handle;
    UnkHandle rumble;  // 0x10
    UnkWords_l71c080 field_0x20;
    CStrId id;            // 0x38
    CFilePathStrId path;  // 0x40
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    UnkLinkSettings_l71c080 field_0x54;
    UnkPresetLink_l71c080 asset;  // 0x90
    bool field_0xa8;
    bool stopped;  // 0xa9

    UnkAudioLink_l71c080(base::snd::SoundHandle handle, const CAssetLink* asset);  // fn_710071cca8
    inline UnkAudioLink_l71c080(const UnkAudioLink_l71c080& other)
        : handle(other.handle), rumble(other.rumble), field_0x20(other.field_0x20), id(other.id), path(other.path),
          field_0x48(other.field_0x48), field_0x4c(other.field_0x4c), field_0x50(other.field_0x50),
          field_0x54(other.field_0x54), asset(other.asset), field_0xa8(other.field_0xa8),
          stopped(other.stopped) {}

    bool Plays(const CAssetLink& link) const { return !stopped && asset.preset.ptr == link.resource; }
};
static_assert(sizeof(UnkAudioLink_l71c080) == 0xb0, "UnkAudioLink_l71c080 layout");

struct UnkAudioLinks_l71c080 {
    UnkAudioLink_l71c080* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    void PushBack(const UnkAudioLink_l71c080& value) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_7100719444(this, new_capacity);
        new (&data[count]) UnkAudioLink_l71c080(value);
        ++count;
    }
};

struct UnkAudioSlot_l71c080 {
    u8 pad_0x0[0x20];
    CStrId name;  // 0x20
    u8 pad_0x28[0x70];
    CAssetLink asset;  // 0x98
    u8 pad_0xb0[0x20];
};
static_assert(sizeof(UnkAudioSlot_l71c080) == 0xd0, "UnkAudioSlot_l71c080 layout");

struct UnkAudioSlots_l71c080 {
    UnkAudioSlot_l71c080* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    // The slot of the named sound, or none.
    UnkAudioSlot_l71c080* Find(const CStrId& name) {
        for (UnkAudioSlot_l71c080 *slot = data, *end = data + count; slot != end; ++slot)
            if (slot->name.data != &g_string_pool->empty && slot->name == name)
                return slot;
        return nullptr;
    }
};

// A ramp from one volume to another over a duration, and the time spent on it so far.
struct UnkFadeRamp_l71c080 {
    f32 from;
    f32 to;
    f32 duration;
    f32 elapsed;

    UnkFadeRamp_l71c080(f32 from, f32 to, f32 duration) : from(from), to(to), duration(duration), elapsed(0.0f) {}
};

// A preset's volume fade: the time since it last played, the volume and the ramp the volume follows.
struct UnkFade_l71c080 {
    f32 field_0x0;
    f32 volume;
    UnkFadeRamp_l71c080 ramp;

    UnkFade_l71c080() : field_0x0(0.0f), volume(1.0f), ramp(1.0f, 1.0f, 0.0f) {}
};

// The fades by preset.
struct UnkFades_l71c080 : base::global::CRntSmallDictionary<const base::core::CAsset*, UnkFade_l71c080> {
    void Reserve(u32 new_capacity) {
        if (count >= new_capacity)
            return;
        UnkFade_l71c080* new_values = static_cast<UnkFade_l71c080*>(
            allocator->Allocate((u64)new_capacity * sizeof(UnkFade_l71c080), 8, flags));
        const base::core::CAsset** new_keys = static_cast<const base::core::CAsset**>(
            allocator->Allocate((u64)new_capacity * sizeof(const base::core::CAsset*), 8, flags));
        if (UnkFade_l71c080* src = values) {
            UnkFade_l71c080* dst = new_values;
            for (u32 i = 0; i < count; ++i, ++src, ++dst)
                new (dst) UnkFade_l71c080(*src);
            allocator->Free(values);
        }
        if (keys) {
            __builtin_memcpy(new_keys, keys, (u64)count * sizeof(const base::core::CAsset*));
            allocator->Free(keys);
        }
        values = new_values;
        keys = new_keys;
        capacity = new_capacity;
    }

    void Add(const base::core::CAsset* key, const UnkFade_l71c080& value) {
        if (count == capacity)
            Reserve(count + step);
        keys[count] = key;
        values[count] = value;
        ++count;
    }
};

inline bool IsNear_l71c080(f32 a, f32 b) {
    f32 low = a - 1e-5f;
    f32 high = a + 1e-5f;
    return (low <= b) & (high >= b);
}

// The audio component as this player sees it.
struct UnkAudio_l71c080 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkEntityWithSound* owner;  // 0x30
    u8 pad_0x38[0x8];
    void* field_0x40;             // the vtable of its sound callback
    UnkAudioSlots_l71c080 slots;  // 0x48
    UnkAudioLinks_l71c080 links;  // 0x70
    UnkFades_l71c080 fades;       // 0x98
    bool fades_volumes;           // 0xc0
    u8 pad_0xc1[0x2b];
    f32 bus_volumes[11];  // 0xec
    u8 pad_0x118[0x40];
    u32 field_0x158;

    // Whether the component can play (slot 47).
    bool CanPlay() { return reinterpret_cast<bool (*)(UnkAudio_l71c080*)>(vtable[0x178 / 8])(this); }

    // The link that plays the preset, or none.
    UnkAudioLink_l71c080* FindLink(const CAssetLink& asset) {
        if (links.count == 0)
            return nullptr;
        for (UnkAudioLink_l71c080 *link = links.data, *end = link + links.count; link != end; ++link)
            if (link->Plays(asset))
                return link;
        return nullptr;
    }

    // The same, of the links whose sound is gone.
    UnkAudioLink_l71c080* FindSilentLink(const CAssetLink& asset) {
        if (links.count == 0)
            return nullptr;
        for (UnkAudioLink_l71c080 *link = links.data, *end = link + links.count; link != end; ++link)
            if (link->Plays(asset) && !Resolve_l71c080(link->handle))
                return link;
        return nullptr;
    }

    // Starts the preset's sound at the position; a sound that asks for it gets the component's callback.
    base::snd::SoundHandle StartAt(CAssetLink* asset, const f32* position, UnkSoundLevels_l71c080* levels, u32 group) {
        if (CanPlay()) {
            base::snd::SoundHandle handle = fn_71010247e4(g_unk_7101d47318, asset, owner, position, levels, group);
            UnkPlayingSound_l71c080* started = GetSound_l71c080(handle);
            if (started && started->field_0x124)
                fn_7100106024(reinterpret_cast<UnkSound*>(started), &field_0x40);
            return handle;
        }
        return g_unk_7108b6c460;
    }
};
static_assert(__builtin_offsetof(UnkAudio_l71c080, fades_volumes) == 0xc0, "UnkAudio_l71c080 layout");
static_assert(__builtin_offsetof(UnkAudio_l71c080, field_0x158) == 0x158, "UnkAudio_l71c080 layout");

// The game manager's reference to a second entity that may play (game/UnkGameManager.h leaves it as padding).
struct UnkGameManagerObjRef_l71c080 {
    u8 pad_0x0[0x10];
    void* obj;
};
struct UnkGameManagerRefs_l71c080 {
    u8 pad_0x0[0x29a8];
    UnkGameManagerObjRef_l71c080* field_0x29a8;
};

// `a` is the preset's asset link, `b` the position and `c` the levels.
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
base::snd::SoundHandle fn_710071c080(UnkEntitySoundComponent* component, void* a, void* b, void* c, u32 group) {
    UnkAudio_l71c080* self = reinterpret_cast<UnkAudio_l71c080*>(component);
    CAssetLink* asset = static_cast<CAssetLink*>(a);
    const f32* position = static_cast<const f32*>(b);
    const UnkSoundLevels_l71c080* levels = static_cast<const UnkSoundLevels_l71c080*>(c);
    if (!self->CanPlay())
        return g_unk_7108b6c460;

    // A preset that already plays only takes the new levels.
    UnkAudioLink_l71c080* link = self->FindLink(*asset);
    if (link) {
        UnkPlayingSound_l71c080* playing = Resolve_l71c080(link->handle);
        if (playing && playing->field_0x11c && !playing->field_0x122)
            return link->handle;
    }

    if (asset->ids.id.data == &g_string_pool->empty || asset->ids.path.data == &g_file_path_pool->empty)
        return g_unk_7108b6c460;
    CAudioPreset* preset = static_cast<CAudioPreset*>(asset->resource);
    if (!preset || !fn_710009d50c(preset->refl_GetDynamicClass(), fn_710102df18()))
        return g_unk_7108b6c460;

    s32 bus = fn_7101037bac(reinterpret_cast<char*>(preset));
    UnkSoundLevels_l71c080 played;
    f32 volume;
    if (levels) {
        played.pitch = levels->pitch;
        volume = levels->volume * self->bus_volumes[bus];
    } else {
        played.pitch = -1.0f;
        volume = self->bus_volumes[bus];
    }
    played.volume = volume;

    // An owner that is neither the player nor the manager's second entity may be refused.
    UnkGameManager* manager = g_unk_7101d47310;
    UnkPlayer* player = fn_7100dec788(manager);
    UnkGameManagerObjRef_l71c080* ref =
        reinterpret_cast<UnkGameManagerRefs_l71c080*>(g_unk_7101d47310)->field_0x29a8;
    void* second = ref ? ref->obj : nullptr;
    if (player != reinterpret_cast<UnkPlayer*>(self->owner)) {
        if (fn_7101053a0c(manager->field_0x1040) && !preset->bLoop)
            return g_unk_7108b6c460;
        if (fn_7100df5c94(g_unk_7101d47310) && self->owner != second)
            return g_unk_7108b6c460;
    }

    base::snd::SoundHandle handle =
        self->StartAt(asset, position, &played, self->field_0x158 ? self->field_0x158 : group);
    if (!GetSound_l71c080<UnkSound>(handle) && !preset->bLoop)
        return handle;

    if (UnkAudioSlot_l71c080* slot = self->slots.Find(preset->sUniqueId))
        fn_7100027118(&slot->asset, asset);

    UnkHandle rumble = {nullptr, (u64)-1};
    if (GetSound_l71c080(handle) && preset->bRumbleSync)
        rumble = fn_7100d7c740(self->owner, a, b, c, group);

    if (link && preset->iInstanceLimit == 1) {
        // The only sound the preset may have: it replaces the link's.
        if (UnkPlayingSound_l71c080* playing = Resolve_l71c080(link->handle))
            fn_7100105034(playing);
        link->handle = handle;
        if (UnkPlayingSound_l71c080* playing = GetSound_l71c080(handle))
            link->path = playing->path;
        if (void* playing = GetRumble_l71c080(link->rumble))
            fn_7100072328(playing, 0.2f, 0.0f);
        link->rumble = rumble;
        return handle;
    }

    if (!link || !self->FindSilentLink(*asset))
        self->links.PushBack(UnkAudioLink_l71c080(handle, asset));
    if (UnkAudioLink_l71c080* entry = self->FindLink(*asset)) {
        entry->rumble = rumble;
        if (UnkPlayingSound_l71c080* playing = GetSound_l71c080(handle))
            entry->path = playing->path;
    }

    if (self->fades_volumes && GetSound_l71c080<char>(handle)) {
        const base::core::CAsset* key = asset->resource;
        if (self->fades.Find(key) == self->fades.End()) {
            self->fades.Add(key, UnkFade_l71c080());
        } else if (preset->fDimTime > 0.0f) {
            UnkFade_l71c080* fade = self->fades.Find(key);
            if (fade != self->fades.End() && fade->field_0x0 > preset->fDimTime) {
                f32 start = fade->volume;
                if (IsNear_l71c080(start, fade->ramp.to)) {
                    fn_71001060e8(GetSound_l71c080<char>(handle), preset->fDimRelativeVolume, 0.0f, start);
                } else {
                    f32 target = preset->fDimRelativeVolume;
                    f32 part = (start - target) / (1.0f - target);
                    f32 time = preset->fDimFadeTime * part;
                    if (start < fade->ramp.to)
                        fade->ramp = UnkFadeRamp_l71c080(start, target, time);
                    fn_71001060e8(GetSound_l71c080<char>(handle), fade->ramp.to, time, start);
                }
            }
        }
    }
    return handle;
}
