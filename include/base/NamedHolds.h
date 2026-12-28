#pragma once

// A set of names that hold something, each until it is taken off or its time is over (the name is inferred: no RTTI,
// reflected type or string names it). Its functions are UnkTU39's: fn_710002f4e4 builds one and fn_710002f67c destroys
// it; fn_710002fd10 adds a name without an end, fn_710002ffb4 takes one off, fn_7100030128 does the one or the other,
// and fn_710002fb70 tells whether any is left. The callbacks hear when the first name comes and when the last one goes
// (fn_71000303c0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base {

class NamedHolds {
public:
    // One name, linked to the next.
    struct Hold {
        global::CStrId name;
        f32 time;  // what is left of its time, or -1 when it has no end
        Hold* next;
    };

    virtual ~NamedHolds();
    s32 count;                                      // 0x8
    Hold* first;                                    // 0x10
    Hold* last;                                     // 0x18
    IAllocator* allocator;                          // 0x20
    u32 flags;                                      // 0x28: passed to the allocator
    DeferredSet<DeferredCallback<bool>> callbacks;  // 0x30
};
static_assert(sizeof(NamedHolds) == 0xb0, "NamedHolds layout");

}  // namespace base
