// Destructors (complete and deleting) of a fixed ring of 64 entries (string id + 8 bytes): restores the vtable,
// destroys the entries from head to tail, wrapping at the end of the buffer, and empties the
// ring.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkStrIdField.h"
#include "types.h"

struct UnkRingEntry_0x10 {
    UnkStrIdField id;
    u64 field_0x8;
};

extern void* g_unk_7101caa1d8[];

struct UnkIdRing_7100ef1320 {
    void** vtable;
    UnkRingEntry_0x10* head;
    UnkRingEntry_0x10* tail;
    u64 count;
    UnkRingEntry_0x10 entries[64];

    ~UnkIdRing_7100ef1320() {
        vtable = &g_unk_7101caa1d8[2];
        // Only the live entries are destroyed.
        for (UnkRingEntry_0x10* p = head; p != tail;) {
            p->id.Release();
            ++p;
            p = p == entries + 64 ? entries : p;
        }
        head = entries;
        tail = entries;
        count = 0;
    }
};

void fn_7100ef1320(UnkIdRing_7100ef1320* self) {
    self->~UnkIdRing_7100ef1320();
}

// The deleting destructor: the ring's reset is dropped, as the memory is freed.
void fn_7100ef13f0(UnkIdRing_7100ef1320& self) {
    delete &self;
}
