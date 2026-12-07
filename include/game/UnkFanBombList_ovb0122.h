#pragma once

#include "types.h"
#include "base/reflection/CClass.h"

struct UnkFanBombEntry_ovb0122 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* movement;  // 0x10
};

struct UnkFanBombList_ovb0122 {
    UnkFanBombEntry_ovb0122** data;
    u32 count;
};
