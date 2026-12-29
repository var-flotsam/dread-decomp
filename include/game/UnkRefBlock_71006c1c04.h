#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSluggerRefCounted_l6c0e38.h"
#include "game/UnkTU365.h"
#include "types.h"

// A counted reference; assigned by fn_71002a5d1c.
struct UnkRef_71002a5d1c {
    UnkSluggerRefCounted_l6c0e38* ptr;

    UnkRef_71002a5d1c() : ptr(nullptr) {}
    UnkRef_71002a5d1c& operator=(const UnkRef_71002a5d1c& o) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&o));
        return *this;
    }
    ~UnkRef_71002a5d1c() {
        UnkSluggerRefCounted_l6c0e38* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

// What fn_71006c1c04 fills: two counted references, a word that starts at -1 and twelve words.
struct UnkRefBlock_71006c1c04 {
    UnkRef_71002a5d1c field_0x0;
    UnkRef_71002a5d1c field_0x8;
    s32 field_0x10;
    u32 field_0x14[12];

    UnkRefBlock_71006c1c04() : field_0x10(-1) {
        for (int i = 0; i < 12; i++)
            field_0x14[i] = 0;
    }
    UnkRefBlock_71006c1c04& operator=(const UnkRefBlock_71006c1c04& o) {
        if (&o != this) {
            field_0x0 = o.field_0x0;
            field_0x8 = o.field_0x8;
            field_0x10 = o.field_0x10;
            for (int i = 0; i < 12; i++)
                field_0x14[i] = o.field_0x14[i];
        }
        return *this;
    }
};
