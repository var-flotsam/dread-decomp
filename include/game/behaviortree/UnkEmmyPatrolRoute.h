#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkEmmyPatrolRouteElem {
    virtual ~UnkEmmyPatrolRouteElem();
    void* field_0x8;
};

struct UnkEmmyPatrolRoute {
    void** vtable;
    u64 field_0x8;
    u8 pad_0x10[0x8];
    base::global::CRntVector<UnkEmmyPatrolRouteElem> field_0x18;
};
static_assert(__builtin_offsetof(UnkEmmyPatrolRoute, field_0x18) == 0x18, "layout");
