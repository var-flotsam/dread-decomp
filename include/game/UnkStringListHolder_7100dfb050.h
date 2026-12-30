#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkStringList_7100dfb050 {
    u64 field_0x0;
    u64 field_0x8;
    base::global::CRntString* data;  // the base::global::CRntVector fields from here
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x24;
    u32 flags;
    base::IAllocator* allocator;

    UnkStringList_7100dfb050()
        : field_0x0(0), field_0x8(0), data(nullptr), count(0), capacity(0), step(1),
          field_0x24(true), flags(0xf), allocator(GetDefaultAllocator()) {}
    base::global::CRntVector<base::global::CRntString>& Strings() {
        return *reinterpret_cast<base::global::CRntVector<base::global::CRntString>*>(&data);
    }
};

struct UnkStringListHolder_7100dfb050 {
    u16 field_0x0;
    UnkStringList_7100dfb050 list;  // 0x8
    u32 field_0x40;
    alignas(8) char field_0x48[0x40];
    nn::os::MutexType mutex;  // 0x88
};
static_assert(__builtin_offsetof(UnkStringListHolder_7100dfb050, mutex) == 0x88, "layout");
