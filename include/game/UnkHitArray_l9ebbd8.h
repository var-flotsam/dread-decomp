#pragma once

// A fixed-capacity array of collision hits, its count first and its entries after it. Its erase is compiled
// into CSamusMovement's unit (fn_71009ebbd8) and unit 2508's (fn_7100d4db00).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/RefCounted.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "types.h"

// A counted reference: it drops its count when destroyed and is assigned out of line.
struct UnkHitRef_l9ebbd8 {
    base::RefCounted* ptr;

    UnkHitRef_l9ebbd8() : ptr(nullptr) {}
    ~UnkHitRef_l9ebbd8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l9ebbd8& operator=(const UnkHitRef_l9ebbd8& other) asm("fn_71002a5d1c");
};

// A collision hit (0x48 bytes, game/CollisionHit.h) with its members' own assignments.
struct UnkHitEntry_l9ebbd8 {
    UnkHitRef_l9ebbd8 object;
    UnkHitRef_l9ebbd8 field_0x8;
    s32 id;                        // 0x10
    UnkHitVec_ld5b268 point;       // 0x14
    UnkHitVec_ld5b268 field_0x20;
    UnkHitVec_ld5b268 normal;      // 0x2c
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHitEntry_l9ebbd8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHitEntry_l9ebbd8& operator=(const UnkHitEntry_l9ebbd8& other) {
        object = other.object;
        field_0x8 = other.field_0x8;
        id = other.id;
        point = other.point;
        field_0x20 = other.field_0x20;
        normal = other.normal;
        field_0x38 = other.field_0x38;
        flags = other.flags;
        field_0x40 = other.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkHitEntry_l9ebbd8) == 0x48, "UnkHitEntry_l9ebbd8 layout");

struct UnkHitArray_l9ebbd8 {
    u32 count;  // 0x0
    u8 storage[16 * sizeof(UnkHitEntry_l9ebbd8)];  // 0x4, the entries, constructed as they are added (capacity unknown)

    UnkHitEntry_l9ebbd8* begin() { return reinterpret_cast<UnkHitEntry_l9ebbd8*>(storage); }
    UnkHitEntry_l9ebbd8* end() { return begin() + count; }

    // Moves the entries after `pos` down one place, over it.
    void ShiftDown(UnkHitEntry_l9ebbd8* pos) {
        for (UnkHitEntry_l9ebbd8* next = pos + 1; next != end(); ++next)
            next[-1] = *next;
    }

    // Destroys the entries from `n` on, or adds empty ones up to it.
    void Resize(u32 n) {
        if (n < count) {
            for (u64 i = n; i < count; ++i)
                begin()[i].~UnkHitEntry_l9ebbd8();
        } else {
            for (u64 i = count; i < n; ++i)
                new (&begin()[i]) UnkHitEntry_l9ebbd8();
        }
        count = n;
    }
};
