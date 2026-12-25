// Destructor of an object with two name strings (0x68, 0x98) and a string id (0xd8): restore the
// vtable, release the id, destroy both strings and run the base destructor (fn_710097b294).
// Near copy of fn_71006c54dc (src/game/CCharClassStartPointComponent/fn_710116baf4.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CCharClassGoliathXBurstProjectionBombMovement.h"
#include "game/CCharClassMovementComponent.h"
#include "types.h"

using base::global::CRntString;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkObject_7100589b94 {
    void** vtable;
    u8 unk_0x8[0x60];
    CRntString name_0x68;
    CRntString name_0x98;
    u8 unk_0xc8[0x10];
    StringPoolEntry* id;
};

void fn_7100589b94(UnkObject_7100589b94* self) {
    self->vtable = &g_unk_7101a4bcf8[2];
    if (StringPool* pool = g_string_pool) {
        if (self->id && self->id != &pool->empty) {
            --self->id->ref_count;
            if (self->id->ref_count == 0) {
                StringPool_Release(pool, self->id);
                pool = g_string_pool;
            }
        }
        self->id = &pool->empty;
    }
    CRntString_Destroy(&self->name_0x98);
    CRntString_Destroy(&self->name_0x68);
    fn_710097b294(self);
}
