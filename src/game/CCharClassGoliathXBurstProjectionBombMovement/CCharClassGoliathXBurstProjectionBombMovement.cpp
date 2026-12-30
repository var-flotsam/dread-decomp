// Destructor of an object with two name strings (0x68, 0x98) and a string id (0xd8): restore the
// vtable, release the id, destroy both strings and run the base destructor (fn_710097b294).
// Near copy of fn_71006c54dc (src/game/CCharClassStartPointComponent/fn_710116baf4.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CCharClassGoliathXBurstProjectionBombMovement.h"
#include "game/CCharClassMovementComponent.h"
#include "reflected/CCharClassWeaponMovement.h"

using base::global::StringPool;

struct UnkObject_7100589b94;

void fn_7100589b94(UnkObject_7100589b94* object) {
    auto* self = reinterpret_cast<CCharClassWeaponMovement*>(object);
    *reinterpret_cast<void***>(self) = &g_unk_7101a4bcf8[2];
    if (StringPool* pool = g_string_pool) {
        if (self->sCollisionMask.data && self->sCollisionMask.data != &pool->empty) {
            --self->sCollisionMask.data->ref_count;
            if (self->sCollisionMask.data->ref_count == 0) {
                StringPool_Release(pool, self->sCollisionMask.data);
                pool = g_string_pool;
            }
        }
        self->sCollisionMask.data = &pool->empty;
    }
    CRntString_Destroy(&self->sDamageSource);
    CRntString_Destroy(&self->sDamageID);
    fn_710097b294(self);
}
