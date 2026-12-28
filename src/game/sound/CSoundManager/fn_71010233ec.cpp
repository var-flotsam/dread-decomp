// Destructors (complete and deleting, each also entered through the secondary base at 8) of an
// object with a table member at 0x68: restore the vtables, clear the table (fn_710102bcf8) and
// free its two arrays, then the secondary base clears its array (fn_710102be04) and frees it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

struct UnkBase_0x8 {
    void** vtable;
};

struct UnkSecondaryBase_0x30_010233ec;

struct UnkSecondaryBase_0x30_010233ec {
    void** vtable;
    union {
        base::global::CRntVector<u64> array;
    };

    ~UnkSecondaryBase_0x30_010233ec() {
        vtable = &g_unk_7101cac6e8[2];
        fn_710102be04(&array);
        array.Free();
    }
};

struct UnkTable_0x28;
void fn_710102bcf8(UnkTable_0x28* self);

struct UnkTable_0x28 {
    void* field_0x0;
    void* field_0x8;
    u8 unk_0x10[0x10];
    base::IAllocator* allocator;

    ~UnkTable_0x28() {
        fn_710102bcf8(this);
        if (field_0x8)
            allocator->Free(field_0x8);
        if (field_0x0)
            allocator->Free(field_0x0);
    }
};

struct UnkObject_71010233ec : UnkBase_0x8, UnkSecondaryBase_0x30_010233ec {
    u8 unk_0x38[0x30];
    UnkTable_0x28 table;

    ~UnkObject_71010233ec() {
        UnkBase_0x8::vtable = &g_unk_7101cac5d8[2];
        UnkSecondaryBase_0x30_010233ec::vtable = &g_unk_7101cac5d8[12];
    }
};

void CSoundManager_Destroy(UnkObject_71010233ec& self) {
    self.~UnkObject_71010233ec();
}

void CSoundManager_DestroyAndDelete(UnkObject_71010233ec& self) {
    delete &self;
}

// The same two, entered through the secondary base.
void fn_7101023490(UnkSecondaryBase_0x30_010233ec& base) {
    static_cast<UnkObject_71010233ec&>(base).~UnkObject_71010233ec();
}

void fn_71010235e8(UnkSecondaryBase_0x30_010233ec& base) {
    CSoundManager_DestroyAndDelete(static_cast<UnkObject_71010233ec&>(base));
}
