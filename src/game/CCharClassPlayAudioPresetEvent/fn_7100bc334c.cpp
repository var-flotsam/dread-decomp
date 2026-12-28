// Destructors of two classes laid out like the records copied in fn_7100bc3500: the class's
// vtable is set, the id at 0x18 is handed to fn_7100027044, then the refcounted pointer at 0x28
// (count at 0x54, freed by fn_710001737c), the file path at 0x20 and the string ids at 0x18 and
// 0x10 are released and the base destructor (fn_7100067ed4) runs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkShared54Ptr.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;


template <char* Vtable>
struct UnkPathRefBase {
    char* vtable;
    u8 unk_0x8[0x8];
    UnkStrIdTwoStep a;
    UnkStrIdTwoStep b;
    UnkPathIdTwoStep path;
    UnkShared54Ptr shared;

    __attribute__((always_inline)) ~UnkPathRefBase() {
        vtable = Vtable + 0x10;
        fn_7100027044(reinterpret_cast<base::core::CAssetLink*>(&b));
    }
};

template <char* Vtable>
static inline void Destroy(UnkPathRefBase<Vtable>* self) {
    self->~UnkPathRefBase();
    fn_7100067ed4(self);
}

extern char unk_7101aa15b8[];
extern char unk_7101aa1ea8[];

void fn_7100bc334c(UnkPathRefBase<unk_7101aa15b8>* self) { Destroy(self); }
void fn_7100be4478(UnkPathRefBase<unk_7101aa1ea8>* self) { Destroy(self); }
