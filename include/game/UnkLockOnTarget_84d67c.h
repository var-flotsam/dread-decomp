#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkRefObject.h"
#include "types.h"

#pragma pack(push, 4)
struct UnkLockOnTarget_84d67c {
    UnkRefObject* object = nullptr;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u16 field_0x14;

    UnkLockOnTarget_84d67c() = default;
    ~UnkLockOnTarget_84d67c() { Release(object); }

    UnkLockOnTarget_84d67c& operator=(const UnkLockOnTarget_84d67c& other) {
        UnkRefObject* held = other.object;
        if (held) {
            ++held->ref_count;
            Release(object);
            object = held;
        }
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
        field_0x10 = other.field_0x10;
        field_0x14 = other.field_0x14;
        return *this;
    }

    static void Release(UnkRefObject* p) {
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};
#pragma pack(pop)
