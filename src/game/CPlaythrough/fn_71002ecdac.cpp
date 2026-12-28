// Releases and deletes the record held by a pointer slot (clearing the slot first): its owned
// object at 0x30 is deleted through its virtual slot 0x10, then its string id at 8 is released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/global/UnkTwoStepStrId.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"

struct UnkRecord_2ecdac {
    u8 unk_0x0[8];
    UnkStrIdTwoStep field_0x8;
    u8 unk_0x10[0x20];
    UnkOwned* field_0x30;

    ~UnkRecord_2ecdac() {
        UnkOwned* owned = field_0x30;
        field_0x30 = nullptr;
        if (owned)
            owned->vf_0x10();
    }
};

void fn_71002ecdac(UnkRecord_2ecdac** slot) {
    UnkRecord_2ecdac* record = *slot;
    *slot = nullptr;
    delete record;
}
