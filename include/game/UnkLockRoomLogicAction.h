#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkLockRoomCallable {
    u64 storage;
    const void* ops;
};

struct UnkLockRoomCallbackList {
    char* vtable;
    base::global::CRntVector<UnkLockRoomCallable> callables;
    u32 field_0x30;
    void* owner;
};

struct UnkLockRoomLogicAction {
    char* vtable;
    u8 unk_0x8[0x8];
    UnkLockRoomCallbackList callbacks;  // 0x10
    base::global::CStrId id;                          // 0x50
    base::global::CRntVector<void*> field_0x58;
    base::global::CRntVector<void*> field_0x80;
    base::global::CRntVector<void*> field_0xa8;
    bool field_0xd0;
    u8 pad_0xd1[7];
    bool field_0xd8;
};
static_assert(__builtin_offsetof(UnkLockRoomLogicAction, field_0xd8) == 0xd8, "layout");
