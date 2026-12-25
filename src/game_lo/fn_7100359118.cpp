// Constructor: stores the vtable, default-constructs eight arrays (allocator flags 0xf), an
// allocator handle and a ninth array (flags 0xe), sizes that array to 11 zeroed entries, and
// clears the remaining fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU437.h"
#include "types.h"

extern char g_unk_7101aa9b20[];  // vtable

struct UnkAllocHandle_7100359118 {
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 0xe;
    u32 field_0xc = 0;
};

struct UnkObject_7100359118 {
    char* vtable;
    base::global::CRntVector<u64> field_0x8;
    base::global::CRntVector<u64> field_0x30;
    base::global::CRntVector<u64> field_0x58;
    base::global::CRntVector<u64> field_0x80;
    base::global::CRntVector<u64> field_0xa8;
    base::global::CRntVector<u64> field_0xd0;
    base::global::CRntVector<u64> field_0xf8;
    base::global::CRntVector<u64> field_0x120;
    UnkAllocHandle_7100359118 field_0x148;
    base::global::CRntVector<u64> field_0x158;
    u64 field_0x180;
    u64 field_0x188;
    bool field_0x190;
};

void fn_7100359118(UnkObject_7100359118* self) {
    self->vtable = g_unk_7101aa9b20 + 0x10;
    new (&self->field_0x8) base::global::CRntVector<u64>(0xf);
    new (&self->field_0x30) base::global::CRntVector<u64>(0xf);
    new (&self->field_0x58) base::global::CRntVector<u64>(0xf);
    new (&self->field_0x80) base::global::CRntVector<u64>(0xf);
    new (&self->field_0xa8) base::global::CRntVector<u64>(0xf);
    new (&self->field_0xd0) base::global::CRntVector<u64>(0xf);
    new (&self->field_0xf8) base::global::CRntVector<u64>(0xf);
    new (&self->field_0x120) base::global::CRntVector<u64>(0xf);
    new (&self->field_0x148) UnkAllocHandle_7100359118;
    new (&self->field_0x158) base::global::CRntVector<u64>(0xe);
    self->field_0x180 = 0;
    self->field_0x188 = 0;

    // Resize to 11 zeroed entries.
    base::global::CRntVector<u64>& v = self->field_0x158;
    u32 n = v.count;
    if (n < 11) {
        if (v.capacity < 11) {
            u64* p = static_cast<u64*>(v.allocator->Allocate(11 * sizeof(u64), 8, v.flags));
            if (v.data) {
                __builtin_memcpy(p, v.data, (u64)v.count * sizeof(u64));
                v.allocator->Free(v.data);
            }
            v.capacity = 11;
            n = v.count;
            v.data = p;
        }
        u64* p = v.data;
        __builtin_memset(&p[n], 0, (u64)(11 - n) * sizeof(u64));
        v.count = 11;
    } else if (n != 11) {
        v.count = 11;
    }
    self->field_0x190 = false;
}
