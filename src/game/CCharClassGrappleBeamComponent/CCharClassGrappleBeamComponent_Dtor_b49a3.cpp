// CCharClassGrappleBeamComponent unit (tools/tu_map.py unit 1275). fn_710081622c: the deleting
// destructor of the object fn_7100589b94 destroys (same vtable; CCharClassGoliathXBurstProjectionBombMovement.cpp):
// the string id at +0xd8 released, the two strings at +0x98 and +0x68 destroyed, the base destructor
// fn_710097b294, then operator delete.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CCharClassGoliathXBurstProjectionBombMovement.h"
#include "game/CCharClassMovementComponent.h"
#include "reflected/CCharClassWeaponMovement.h"

using base::global::StringPool;

struct UnkObject_710081622c;

void fn_710081622c(UnkObject_710081622c* object) {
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
    operator delete(object);
}
