// Unit 2567: destroys an array of 0x100-byte records holding two inline-storage strings and frees both arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntString.h"
#include "types.h"

struct UnkInlineString_leb7590 {
    alignas(8) u8 storage[0x70];

    ~UnkInlineString_leb7590() {
        CRntString_Clear(reinterpret_cast<base::global::CRntString*>(storage));
        CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(storage));
    }
};

struct UnkTwoStringRecord_leb7590 {
    u8 pad_0x0[0x10];
    UnkInlineString_leb7590 first;
    u8 pad_0x80[0x10];
    UnkInlineString_leb7590 second;
};
static_assert(sizeof(UnkTwoStringRecord_leb7590) == 0x100, "layout");

void fn_7100eb7590(void* array) {
    static_cast<UnkSecondPtrArray<UnkTwoStringRecord_leb7590>*>(array)->Destroy();
}
