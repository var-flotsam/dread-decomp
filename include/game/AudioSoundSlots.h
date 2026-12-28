#pragma once

// CAudioComponent's sound slots: the request a sound is played from, the slot that keeps the request with its
// playing sound and rumble, and the growing array of slots at +0x48 of the component. Used by the two players
// fn_710071b550 and fn_710071bae8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkHandle.h"
#include "types.h"

struct UnkEntityWithSound;
struct UnkStruct_710071faf4;
void fn_710071faf4(UnkStruct_710071faf4* self, const UnkStruct_710071faf4* other);
struct UnkAudioSound_ovb0015;
void fn_710071f878(UnkAudioSound_ovb0015* self);

// Where a sound plays, copied one component at a time.
struct UnkSoundPosition_l71b550 {
    f32 x, y, z;
    UnkSoundPosition_l71b550(const UnkSoundPosition_l71b550& other) : x(other.x), y(other.y), z(other.z) {}
};

// What a sound is played from (the layout of game/sound/UnkSoundDesc.h's description).
struct UnkSoundRequest_l71b550 {
    static constexpr s32 kNone = 0x7fffffff;  // a group or bus left to the request's default

    s32 group;
    s32 bus;
    s32 default_group;
    s32 default_bus;
    s32 level;
    base::global::CStrId name;          // 0x18
    base::global::CFilePathStrId path;  // 0x20
    UnkSoundPosition_l71b550 position;  // 0x28
    f32 field_0x34;
    f32 volume;  // 0x38
    f32 field_0x3c[12];
    bool keep_slot;  // 0x6c: takes a slot even when no sound started
    bool field_0x6d;
    bool rumble;  // 0x6e
};
static_assert(sizeof(UnkSoundRequest_l71b550) == 0x70, "UnkSoundRequest_l71b550 layout");

// Assigns a request.
void fn_710071b39c(UnkSoundRequest_l71b550* self, const UnkSoundRequest_l71b550* other);

struct UnkAudioSlot_l71b550 {
    enum Flags : u32 {
        kKeep = 1,  // the request's keep_slot
        kFlagA = 4,
        kFlagB = 8,
        kFlagC = 0x10,
    };

    u8 pad_0x0[0x8];
    UnkSoundRequest_l71b550 request;  // 0x8
    base::snd::SoundHandle handle;    // 0x78
    UnkHandle rumble;                 // 0x88
    u8 pad_0x98[0x28];
    bool stopped;  // 0xc0
    u32 flags;     // 0xc4
    f32 volume;    // 0xc8
    u8 pad_0xcc[0x4];
};
static_assert(sizeof(UnkAudioSlot_l71b550) == 0xd0, "UnkAudioSlot_l71b550 layout");

// Constructs an empty slot.
void fn_710071fcb0(UnkAudioSlot_l71b550* self);

struct UnkAudioSlots_l71b550 {
    UnkAudioSlot_l71b550* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    // The slot that plays the file, or none.
    UnkAudioSlot_l71b550* Find(const base::global::CFilePathStrId& path) {
        for (u32 i = 0; i < count; ++i)
            if (data[i].request.path == path)
                return &data[i];
        return nullptr;
    }

    // Grows the array to at least n slots, moving the slots over.
    void Reserve(u32 n) {
        if (capacity < n) {
            UnkAudioSlot_l71b550* p =
                static_cast<UnkAudioSlot_l71b550*>(allocator->Allocate((u64)n * sizeof(UnkAudioSlot_l71b550), 8, flags));
            if (data) {
                UnkAudioSlot_l71b550* src = data;
                UnkAudioSlot_l71b550* dst = p;
                for (u32 i = 0; i < count; ++i, ++dst, ++src) {
                    fn_710071faf4(reinterpret_cast<UnkStruct_710071faf4*>(dst),
                                  reinterpret_cast<UnkStruct_710071faf4*>(src));
                    fn_710071f878(reinterpret_cast<UnkAudioSound_ovb0015*>(src));
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }

    // Adds an empty slot at the end and returns it.
    UnkAudioSlot_l71b550* Append() {
        u32 n = count + 1;
        Reserve(n);
        for (u32 i = count; i < n; ++i)
            fn_710071fcb0(&data[i]);
        count = n;
        UnkAudioSlot_l71b550* end = &data[n];
        return n ? &end[-1] : end;
    }
};

// The audio component as its players see it.
struct UnkAudio_l71b550 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkEntityWithSound* owner;  // 0x30
    u8 pad_0x38[0x10];
    UnkAudioSlots_l71b550 slots;  // 0x48
    u8 pad_0x70[0x7c];
    f32 bus_volumes[11];  // 0xec
    s32 group_levels[8];  // 0x118

    // Whether the component can play (slot 47).
    bool CanPlay() { return reinterpret_cast<bool (*)(UnkAudio_l71b550*)>(vtable[0x178 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkAudio_l71b550, slots) == 0x48, "UnkAudio_l71b550 layout");
static_assert(__builtin_offsetof(UnkAudio_l71b550, bus_volumes) == 0xec, "UnkAudio_l71b550 layout");
static_assert(__builtin_offsetof(UnkAudio_l71b550, group_levels) == 0x118, "UnkAudio_l71b550 layout");

// The game manager's reference to a second entity that may play (game/UnkGameManager.h leaves it as padding).
struct UnkGameManagerObjRef_l71b550 {
    u8 pad_0x0[0x10];
    void* obj;
};
struct UnkGameManagerRefs_l71b550 {
    u8 pad_0x0[0x29a8];
    UnkGameManagerObjRef_l71b550* field_0x29a8;
};
