// Destructors (complete and deleting) of an object with an array of 0x98-byte entries at 0x30:
// restore the vtable, destroy the entries (fn_71011ad580), free the array and run the base
// destructor (fn_710025373c); the deleting one then frees the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCharClassComponent.h"
#include "types.h"

struct UnkBase_0x30_710025373c {
    void** vtable;
    u8 unk_0x8[0x28];
    ~UnkBase_0x30_710025373c() asm("fn_710025373c");  // fn_710025373c
};

struct UnkEntry_0x98 {
    u8 unk_0x0[0x98];
    ~UnkEntry_0x98();  // fn_71011ad580
};

extern void* g_unk_7101cb5818[];

struct UnkObject_71011ace00 : UnkBase_0x30_710025373c {
    union {
        base::global::CRntVector<UnkEntry_0x98> entries;
    };

    ~UnkObject_71011ace00() {
        vtable = &g_unk_7101cb5818[2];
        entries.Clear();
        entries.Free();
    }
};

void fn_71011acd74(UnkObject_71011ace00& self) {
    self.~UnkObject_71011ace00();
}

void CCharClassComponent_DestroyAndDelete(UnkObject_71011ace00& self) {
    delete &self;
}
