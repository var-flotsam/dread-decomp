// CAudioComponent unit (tools/tu_map.py): updates one of the component's sound entries for a frame: keeps a
// playing sound in range, visible and at its level, or counts down to playing it again, then links the
// playing sound to the preset record that made it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AudioSoundSlots.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU104.h"
#include "game/UnkTU23.h"
#include "game/UnkTU315.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

// What this file reads of a playing sound.
struct UnkSound_l71e668 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0x6c - 0x48];
    s32 level;  // 0x6c
    u8 pad_0x70[0x88 - 0x70];
    void* preset_key;  // 0x88
    u8 pad_0x90[0x98 - 0x90];
    f32 x, y, z;  // 0x98
    u8 pad_0xa4[0xe4 - 0xa4];
    f32 field_0xe4;
    f32 field_0xe8;
    f32 field_0xec;
    u8 pad_0xf0[0xfc - 0xf0];
    f32 field_0xfc;
    u8 pad_0x100[0x108 - 0x100];
    f32 field_0x108;
};

// The sound a handle names while it is still the one the handle was made for.
inline UnkSound_l71e668* GetSound_l71e668(const base::snd::SoundHandle* handle) {
    if (handle->ref && handle->ref->serial == handle->serial && handle->serial != -1)
        return reinterpret_cast<UnkSound_l71e668*>(handle->ref->object);
    return nullptr;
}

struct UnkSoundEntry_l71e668 {
    u8 pad_0x0[0x8];
    s32 value_index;   // 0x8
    s32 volume_index;  // 0xc
    u32 group;         // 0x10
    u8 pad_0x14[0x28 - 0x14];
    CFilePathStrId path;  // 0x28
    f32 x, y, z;          // 0x30
    u8 pad_0x3c[0x40 - 0x3c];
    f32 field_0x40;
    f32 field_0x44;
    f32 radius;  // 0x48
    f32 field_0x4c;
    u8 pad_0x50[0x54 - 0x50];
    f32 visible_value;  // 0x54
    f32 hidden_value;   // 0x58
    u8 pad_0x5c[0x68 - 0x5c];
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    u8 pad_0x74;
    bool limit_range;  // 0x75
    u8 pad_0x76[0x78 - 0x76];
    base::snd::SoundHandle handle;  // 0x78
    u8 pad_0x88[0x98 - 0x88];
    UnkStrIdPathPair ids;  // 0x98
    u8 pad_0xa8[0xb0 - 0xa8];
    f32 interval;          // 0xb0
    f32 timer;             // 0xb4
    f32 range_x;           // 0xb8
    f32 range_y;           // 0xbc
    bool stopped;          // 0xc0
    u8 pad_0xc1[3];
    u32 flags;      // 0xc4
    f32 volume;     // 0xc8
};
static_assert(__builtin_offsetof(UnkSoundEntry_l71e668, ids) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkSoundEntry_l71e668, volume) == 0xc8, "layout");

struct UnkPreset_l71e668 : ReflectedObject {
    u8 pad_0x8[0x58 - 0x8];
    void* key;  // 0x58
};

struct UnkPresetRecord_l71e668 {
    base::snd::SoundHandle handle;
    u8 pad_0x10[0x90 - 0x10];
    UnkStrIdPathPair ids;       // 0x90
    ReflectedObject* preset;      // 0xa0
    u8 pad_0xa8[0xb0 - 0xa8];
};
static_assert(sizeof(UnkPresetRecord_l71e668) == 0xb0, "UnkPresetRecord_l71e668 layout");

struct UnkAudio_l71e668 {
    void* vtable;
    u8 pad_0x8[0x30 - 0x8];
    void* owner;  // 0x30
    u8 pad_0x38[0x40 - 0x38];
    u8 field_0x40[0x30];
    UnkPresetRecord_l71e668* records;  // 0x70
    u32 record_count;                  // 0x78
    u8 pad_0x7c[0xc0 - 0x7c];
    bool fade_far;      // 0xc0
    bool check_view;    // 0xc1
    u8 pad_0xc2[2];
    f32 x, y, z;        // 0xc4
    u8 pad_0xd0[0xec - 0xd0];
    f32 volumes[11];    // 0xec
    s32 values[16];     // 0x118

    bool CanPlay() { return (*reinterpret_cast<bool (***)(UnkAudio_l71e668*)>(this))[0x178 / 8](this); }
};

struct UnkAudio_b50;
struct UnkSoundRequest_b50;
struct UnkSoundRequest_b0038;
base::snd::SoundHandle CAudioComponent_PlaySoundWithLimitCheck(UnkAudio_b50* self, const UnkSoundRequest_b50* request);
base::snd::SoundHandle fn_710102540c(UnkDropTarget* self, const UnkStrIdPathPair* ids, const UnkSoundRequest_b0038* request);

inline const CRntString* PathString_l71e668(const CFilePathStrId& path) {
    ++path.data->reads;
    return &path.data->String();
}

inline f32 DistanceSq_l71e668(const UnkAudio_l71e668* self, const UnkSoundEntry_l71e668* entry) {
    f32 dx = entry->x - self->x;
    f32 dy = entry->y - self->y;
    f32 dz = entry->z - self->z;
    return dx * dx + dy * dy + dz * dz;
}

// Whether two coordinates are within the scaled range of each other.
inline bool IsWithin_l71e668(f32 r, f32 range, f32 a, f32 b) {
    return !(__builtin_fabsf(a - b) > range * r);
}

// Whether the entry's path is another than the id table's.
inline bool HasPath_l71e668(const UnkSoundEntry_l71e668* entry) {
    return CRntString_KeysDiffer(PathString_l71e668(entry->path), PathString_l71e668(GameManagerIdTable().field_0x5f8));
}

// Plays the request by a sound's ids; a sound that asks for it gets the component's position.
inline base::snd::SoundHandle PlayIds_l71e668(UnkAudio_l71e668* self, const UnkStrIdPathPair* ids,
                                              const UnkInlineSoundDesc& request) {
    if (!self->CanPlay())
        return g_unk_7108b6c460;
    base::snd::SoundHandle handle =
        fn_710102540c(g_unk_7101d47318, ids, reinterpret_cast<const UnkSoundRequest_b0038*>(&request));
    if (handle.ref && handle.serial != -1 && handle.ref->serial == handle.serial) {
        UnkSound* sound = handle.ref->object;
        if (sound && sound->field_0x124)
            fn_7100106024(sound, self->field_0x40);
    }
    return handle;
}

// Plays the request for the entry, by the entry's ids when it has both.
inline void Play_l71e668(UnkAudio_l71e668* self, UnkSoundEntry_l71e668* entry, const UnkInlineSoundDesc& request) {
    const UnkStrIdPathPair* ids = &entry->ids;
    if (ids->id.data == &g_string_pool->empty || ids->path.data == &g_file_path_pool->empty)
        entry->handle = CAudioComponent_PlaySoundWithLimitCheck(reinterpret_cast<UnkAudio_b50*>(self),
                                                                reinterpret_cast<const UnkSoundRequest_b50*>(&request));
    else
        entry->handle = PlayIds_l71e668(self, ids, request);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710071e668(UnkAudio_l71e668* self, UnkSoundEntry_l71e668* entry, f32 dt) {
    if (UnkSound_l71e668* sound = GetSound_l71e668(&entry->handle)) {
        if (self->fade_far && entry->field_0x6c > 0 && sound->field_0x108 > entry->field_0x6c)
            fn_71001060e8(reinterpret_cast<char*>(sound), entry->field_0x68, entry->field_0x70, 1.0f);
        bool in_range = true;
        if (entry->limit_range && entry->radius > entry->field_0x44) {
            f32 r = entry->radius;
            in_range = self->owner && IsWithin_l71e668(r, entry->range_x, self->x, entry->x) &&
                       IsWithin_l71e668(r, entry->range_y, self->y, entry->y) &&
                       !(DistanceSq_l71e668(self, entry) > r * r);
        }
        if (in_range) {
            if (self->check_view) {
                bool visible = IsPositionOnScreen(g_unk_7101d47300, &entry->x, 0, 0);
                UnkPlayingSound_ovb0074* s = reinterpret_cast<UnkPlayingSound_ovb0074*>(GetSound_l71e668(&entry->handle));
                if (visible)
                    fn_7100105cf0(s, entry->visible_value);
                else
                    fn_7100105c9c(s, entry->hidden_value);
            } else {
                s32 value = self->values[entry->value_index];
                s32 level = fn_710010aaa0(fn_7100108c24(g_unk_7101d4d820, entry->group));
                if (value != 0 && level == 16000) {
                    UnkSound_l71e668* s = reinterpret_cast<UnkSound_l71e668*>(entry->handle.ref->object);
                    if (s->level > fn_710010aaa0(value))
                        fn_7100105f94(reinterpret_cast<UnkInterp_7100105f94*>(GetSound_l71e668(&entry->handle)), value, 0.2f);
                }
            }
        } else if (UnkSound_l71e668* s = GetSound_l71e668(&entry->handle)) {
            // Out of range: keep where the sound got to and stop it.
            entry->field_0x4c = s->field_0x44;
            entry->field_0x40 = s->field_0xec;
            entry->visible_value = s->field_0xfc;
            entry->x = s->x;
            entry->y = s->y;
            entry->z = s->z;
            UnkSound_l71e668* again = reinterpret_cast<UnkSound_l71e668*>(entry->handle.ref->object);
            entry->field_0x44 = again->field_0xe8;
            entry->radius = again->field_0xe4;
            fn_7100105034(s);
            entry->handle = g_unk_7108b6c460;
            entry->stopped = false;
        }
        return;
    }

    const UnkSoundRequest_l71b550* params = reinterpret_cast<const UnkSoundRequest_l71b550*>(&entry->value_index);
    f32 distance_sq = DistanceSq_l71e668(self, entry);
    if (!(entry->flags & 1)) {
        if (entry->interval > 0.0f && !entry->stopped) {
            entry->timer += dt;
            if (entry->timer >= entry->interval) {
                if (entry->radius < entry->field_0x44) {
                    entry->timer -= entry->interval;
                    if (HasPath_l71e668(entry)) {
                        UnkInlineSoundDesc request;
                        fn_710071b39c(reinterpret_cast<UnkSoundRequest_l71b550*>(&request), params);
                        request.path = entry->path;
                        request.field_0x38 = entry->volume * self->volumes[entry->volume_index];
                        request.field_0x10 = self->values[static_cast<s32>(request.kind.field_0x0)];
                        request.field_0x6c = false;
                        Play_l71e668(self, entry, request);
                    }
                } else if (distance_sq <= entry->radius * entry->radius) {
                    entry->timer -= entry->interval;
                    if (HasPath_l71e668(entry)) {
                        UnkInlineSoundDesc request;
                        fn_710071b39c(reinterpret_cast<UnkSoundRequest_l71b550*>(&request), params);
                        request.path = entry->path;
                        request.field_0x6d = true;
                        request.field_0x38 = entry->volume * self->volumes[entry->volume_index];
                        request.field_0x10 = self->values[static_cast<s32>(request.kind.field_0x0)];
                        request.field_0x6c = false;
                        Play_l71e668(self, entry, request);
                    }
                }
            }
        }
    } else if (entry->field_0x40 > 0.0f && !entry->stopped) {
        if (entry->radius < entry->field_0x44) {
            entry->timer -= entry->interval;
            if (HasPath_l71e668(entry)) {
                UnkInlineSoundDesc request;
                fn_710071b39c(reinterpret_cast<UnkSoundRequest_l71b550*>(&request), params);
                request.path = entry->path;
                request.field_0x38 = entry->volume * self->volumes[entry->volume_index];
                request.field_0x10 = self->values[static_cast<s32>(request.kind.field_0x0)];
                request.field_0x6c = true;
                Play_l71e668(self, entry, request);
            }
        } else if (distance_sq < entry->radius * entry->radius) {
            if (HasPath_l71e668(entry)) {
                UnkInlineSoundDesc request;
                fn_710071b39c(reinterpret_cast<UnkSoundRequest_l71b550*>(&request), params);
                request.path = entry->path;
                request.field_0x38 = entry->volume * self->volumes[entry->volume_index];
                request.field_0x10 = self->values[static_cast<s32>(request.kind.field_0x0)];
                request.field_0x6c = true;
                Play_l71e668(self, entry, request);
            }
        }
    }

    // Links the playing sound to the preset record whose preset made it.
    UnkSound_l71e668* sound = GetSound_l71e668(&entry->handle);
    if (!sound)
        return;
    for (UnkPresetRecord_l71e668* r = self->records; r != self->records + self->record_count; ++r) {
        if (r->ids.id.data == &g_string_pool->empty || r->ids.path.data == &g_file_path_pool->empty)
            continue;
        ReflectedObject* preset = r->preset;
        if (!preset || !fn_710009d50c(preset->refl_GetDynamicClass(), fn_710102df18()))
            continue;
        const UnkSound_l71e668* playing = reinterpret_cast<UnkSound_l71e668*>(entry->handle.ref->object);
        if (static_cast<UnkPreset_l71e668*>(preset)->key != playing->preset_key)
            continue;
        r->handle = entry->handle;
        return;
    }
}
