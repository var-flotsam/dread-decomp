// Two constructors of a record: a copy of the global id base::global::CStrId::Empty(), a word (zero or the
// argument), the mask of all timeline layers, then zeroed fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/UnkTU2201.h"
#include "types.h"

using base::global::CStrId;

struct UnkMaskedId {
    CStrId id;
    u32 field_0x8;
    u32 mask;
    u64 field_0x10;
    u32 field_0x18;
    bool field_0x1c;

    __attribute__((always_inline)) explicit UnkMaskedId(u32 v)
        : id(base::global::CStrId::Empty()), field_0x8(v), mask(base::global::timeline::AllLayers().bits),
          field_0x10(0), field_0x18(0), field_0x1c(false) {}
};

void fn_7100c939dc(UnkMaskedId* self) { new (self) UnkMaskedId(0); }
void fn_7100c93aec(UnkMaskedId* self, u32 v) { new (self) UnkMaskedId(v); }
