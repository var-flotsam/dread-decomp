// CSamusGunComponent: passes a copy of an item request (id, count, flag) to the item-changed handler and returns 0.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkSamusGun_l85a498;
bool fn_710085a498(UnkSamusGun_l85a498* self, const base::global::CStrId* item);

struct UnkItemRequest_l85befc {
    base::global::CStrId id;
    u32 field_0x8;
    u8 field_0xc;
};

u32 fn_710085befc(UnkSamusGun_l85a498* self, const UnkItemRequest_l85befc* request) {
    const UnkItemRequest_l85befc copy(*request);
    fn_710085a498(self, &copy.id);
    return 0;
}
