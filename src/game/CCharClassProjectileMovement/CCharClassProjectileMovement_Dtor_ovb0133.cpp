// CCharClassProjectileMovement's unit (tools/tu_map.py): the destructor of a class there (vtable
// g_unk_7101a96758): its three string ids (+0x110, +0x108, +0xf0) are released, then its base's
// destructor (fn_7100589b94, src/game/CCharClassGoliathXBurstProjectionBombMovement/
// CCharClassGoliathXBurstProjectionBombMovement.cpp) runs inlined: that vtable, the string id at +0xd8,
// the two strings (+0x98, +0x68) and its own base destructor (fn_710097b294).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CCharClassGoliathXBurstProjectionBombMovement.h"
#include "game/CCharClassMovementComponent.h"
#include "game/CCharClassProjectileMovement.h"
#include "types.h"

using base::global::CRntString;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkProjectileMovementClass_ovb0133 {
    void** vtable;
    u8 unk_0x8[0x60];
    CRntString name_0x68;
    CRntString name_0x98;
    u8 unk_0xc8[0x10];
    StringPoolEntry* id;  // 0xd8
    u8 unk_0xe0[0x10];
    base::UnkStrIdMember id_0xf0;
    u8 unk_0xf8[0x10];
    base::UnkStrIdMember id_0x108;
    base::UnkStrIdMember id_0x110;
};
static_assert(__builtin_offsetof(UnkProjectileMovementClass_ovb0133, id_0x110) == 0x110, "layout");

void fn_7100ac1694(UnkProjectileMovementClass_ovb0133* self) {
    self->vtable = &g_unk_7101a96758[2];
    self->id_0x110.~UnkStrIdMemberOf();
    self->id_0x108.~UnkStrIdMemberOf();
    self->id_0xf0.~UnkStrIdMemberOf();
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
