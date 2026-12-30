#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/snd/SoundHandle.h"
#include "game/AudioSoundSlots.h"
#include "types.h"

struct UnkSerialBlock_7100719894 {
    void* field_0x0;
    s64 serial;
};

// Current while its serial is the block's; what fn_7100072328 takes is at the block's +0x0.
struct UnkSerialRef_7100719894 {
    UnkSerialBlock_7100719894* ref;
    s64 serial;

    void* Get() const {
        if (!ref || ref->serial != serial || serial == -1)
            return nullptr;
        return ref->field_0x0;
    }
};

// An element of the array at +0x48 of CAudioComponent (0xd0 bytes): copied with fn_710071faf4, released with
// fn_710071f878.
struct UnkAudioElement_710071f878 {
    u8 pad_0x0[0x20];
    const void* field_0x20;  // the sound's string id
    u64 field_0x28;          // the sound's file-path id
    u8 pad_0x30[0x58 - 0x30];
    f32 field_0x58;
    u8 pad_0x5c[0x76 - 0x5c];
    bool field_0x76;
    u8 pad_0x77;
    base::snd::SoundHandle handle;  // 0x78
    UnkSerialRef_7100719894 field_0x88;
    u8 pad_0x98[0xc0 - 0x98];
    bool field_0xc0;
    u8 pad_0xc1[0xd0 - 0xc1];

    UnkAudioElement_710071f878(UnkAudioElement_710071f878&& other) {
        fn_710071faf4(reinterpret_cast<UnkStruct_710071faf4*>(this),
                      reinterpret_cast<const UnkStruct_710071faf4*>(&other));
    }
    ~UnkAudioElement_710071f878() { fn_710071f878(reinterpret_cast<UnkAudioSound_ovb0015*>(this)); }
};
static_assert(sizeof(UnkAudioElement_710071f878) == 0xd0, "UnkAudioElement_710071f878 layout");

// The array at +0x48 of the component (a base::global::CRntVector).
struct UnkAudioElementArray_710071f878 {
    UnkAudioElement_710071f878* data;
    u32 count;
    u8 pad_0xc[0x28 - 0xc];

    // Destroys the element at `index` and moves the later ones down.
    void EraseAt(u32 index) {
        if (index < count) {
            data[index].~UnkAudioElement_710071f878();
            for (u64 i = index; i < count - 1; ++i) {
                UnkAudioElement_710071f878* slot = &data[i];
                new (slot) UnkAudioElement_710071f878(static_cast<UnkAudioElement_710071f878&&>(slot[1]));
                (&data[i])[1].~UnkAudioElement_710071f878();
            }
            --count;
        }
    }
};
