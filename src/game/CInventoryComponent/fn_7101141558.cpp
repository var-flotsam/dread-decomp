// Deleting destructor: restores the vtable, runs the class's cleanup (fn_7101141378), destroys
// the member at 0x90 (fn_71009168e0), the string id at 0x88 and the member at 0x40
// (fn_7101141468), runs the base destructor (fn_71010c4194) and frees the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkBase_0x40.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkMember_0x48 {
    u8 unk_0x0[0x48];
    ~UnkMember_0x48();  // fn_7101141468
};

struct UnkMember_0x90 {
    u8 unk_0x0[0x10];
    ~UnkMember_0x90();  // fn_71009168e0
};

struct UnkObject_7101141558;

struct UnkObject_7101141558 : UnkBase_0x40 {
    UnkMember_0x48 field_0x40;
    UnkStrIdTwoStep field_0x88;
    UnkMember_0x90 field_0x90;

    ~UnkObject_7101141558() {
        vtable = &g_unk_7101cb33c8[2];
        CInventoryComponent_DeleteAndClearItemAmounts(this);
    }
};

void CInventoryComponent_DestroyAndDelete(UnkObject_7101141558& self) {
    delete &self;
}
