#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAssetLink.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// An element of the array at +0x48 of CAudioComponent (game/AudioSoundSlots.h): a string id and an asset link.
struct UnkAudioElement_710071c080 {
    u8 pad_0x0[0x20];
    base::global::CStrId id;  // 0x20
    u8 pad_0x28[0x70];
    base::core::CAssetLink asset;  // 0x98
    u8 pad_0xb0[0x20];
};
static_assert(sizeof(UnkAudioElement_710071c080) == 0xd0, "UnkAudioElement_710071c080 layout");

// The growing array at +0x48 of the component.
struct UnkAudioElementArray_710071c080 {
    UnkAudioElement_710071c080* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    // The element with the string id, or none.
    UnkAudioElement_710071c080* Find(const base::global::CStrId& id) {
        for (UnkAudioElement_710071c080 *element = data, *end = data + count; element != end; ++element)
            if (element->id.data != &g_string_pool->empty && element->id == id)
                return element;
        return nullptr;
    }
};
