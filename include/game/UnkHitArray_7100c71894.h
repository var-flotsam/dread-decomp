#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/CVector.h"
#include "game/logic/collision/UnkCollider_7100700734.h"
#include "game/logic/collision/UnkColliderRefOf.h"
#include "types.h"

// The words of UnkCollisionHit48 (game/UnkCollisionHit48.h) after its references and its id.
struct UnkHitWords_7100c71894 {
    base::math::CVector3D point;  // 0x0
    base::math::CVector3D field_0xc;
    base::math::CVector3D field_0x18;
    u32 field_0x24;
    u32 flags;  // 0x28
    u32 field_0x2c;
};

// A hit laid out as UnkCollisionHit48, built with its words zeroed at once, then a bool; fn_7100c71894 and
// fn_7100c7221c skip the elements that have it set.
struct UnkHitElement_7100c71894 {
    UnkColliderRefOf<UnkCollider_7100700734>* object;  // 0x0
    void* field_0x8;
    u32 id;                        // 0x10
    UnkHitWords_7100c71894 words;  // 0x14
    u32 field_0x44;                // not set by the constructor
    bool field_0x48;

    UnkHitElement_7100c71894() : object(nullptr), field_0x8(nullptr), id(-1), words(), field_0x48(false) {}
};
static_assert(sizeof(UnkHitElement_7100c71894) == 0x50, "UnkHitElement_7100c71894 layout");

// What fn_7100c71894 and fn_7100c7221c search: the elements follow the count in place; the capacity is not known here.
struct UnkHitArray_7100c71894 {
    u32 count;
    alignas(4) u8 storage[1];

    UnkHitElement_7100c71894* Data() { return reinterpret_cast<UnkHitElement_7100c71894*>(storage); }

    // The element at `index`; the array grows to hold it.
    UnkHitElement_7100c71894& At(u64 index) {
        u64 needed = index + 1;
        if (count < needed) {
            for (u64 i = count; i < needed; ++i)
                new (&Data()[i]) UnkHitElement_7100c71894();
            count = needed;
        }
        return Data()[index];
    }
};
