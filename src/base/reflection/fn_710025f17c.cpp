// Two identical constructors of a class (vtable unk_7101a20c98) with an empty string id at 8, an
// allocator handle at 0x10 and an array of 8-byte values at 0x20 that is resized to 11 zeroed
// entries: fn_710025f17c, fn_7100262c34.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "base/reflection.h"
#include "types.h"

using base::IAllocator;
using base::global::CRntVector;
using base::global::StringPoolEntry;

struct UnkAllocatorHandle_710025f17c {
    IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 0xe;
    u32 field_0xc = 0;
};

struct UnkObject_710025f17c {
    void** vtable;
    UnkEmptyStrId field_0x8;
    UnkAllocatorHandle_710025f17c field_0x10;
    CRntVector<u64> field_0x20;
    u64 field_0x48;
    u64 field_0x50;

    __attribute__((always_inline)) UnkObject_710025f17c()
        : vtable(g_unk_7101a20c98 + 2), field_0x20(0xe),
          field_0x48(0), field_0x50(0) {
        field_0x20.Resize(11);
    }
};

void fn_710025f17c(UnkObject_710025f17c* self, void*) { new (self) UnkObject_710025f17c; }

void fn_7100262c34(UnkObject_710025f17c* self) { new (self) UnkObject_710025f17c; }
