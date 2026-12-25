#pragma once

// Values that named askers have set for one number, of which the newest name's applies (the name is inferred: no RTTI,
// reflected type or string names it), the kin of NamedHolds (base/NamedHolds.h) with a number for each name. Its
// functions are UnkTU39's: fn_71000309ac builds one and fn_7100030a50 destroys it; fn_7100030fc0 sets a name's value
// and fn_71000312c4 takes the name off; fn_7100030dec gives the last one's value, or 0 when there is none. The
// callbacks hear when that value changes (fn_710003152c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base {

class NamedValues {
public:
    // One name's value, linked to the next.
    struct Entry {
        global::CStrId name;
        f32 value;  // 0x8
        f32 time;   // 0xc: what is left of its time, or -1 when it has no end
        Entry* next;
    };

    virtual ~NamedValues();
    s32 count;                                     // 0x8
    Entry* first;                                  // 0x10
    Entry* last;                                   // 0x18: the newest, whose value applies
    IAllocator* allocator;                         // 0x20
    u32 flags;                                     // 0x28: passed to the allocator
    DeferredSet<DeferredCallback<f32>> callbacks;  // 0x30
};
static_assert(sizeof(NamedValues) == 0xb0, "NamedValues layout");

}  // namespace base
