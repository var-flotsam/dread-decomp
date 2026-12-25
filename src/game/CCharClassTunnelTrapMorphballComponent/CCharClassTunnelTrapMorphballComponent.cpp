// In the CCharClassTunnelTrapMorphballComponent unit: fn_7100a437d8 hands the member at +0x70 a counted copy of the owner's (+0x18)
// name id at +0x30 (fn_7100a4386c), a copy of fn_710090f4a8 with another member offset (CLogicActionTriggerComponent.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "types.h"

using base::UnkStrIdMember;

void fn_7100a4386c(char* member, base::UnkStrIdMember* id);

void CTunnelTrapMorphballComponent_BuildPropertyMap(char* self) {
    char* m = self + 0x70;
    base::global::StringPoolEntry* d =
        *reinterpret_cast<base::global::StringPoolEntry* const*>(*reinterpret_cast<char**>(self + 0x18) + 0x30);
    union Id {
        base::UnkStrIdMember id;
        Id() {}
        ~Id() { id.~UnkStrIdMember(); }
    } u;
    u.id.data = d;
    if (&g_string_pool->empty != d)
        ++d->ref_count;
    fn_7100a4386c(m, &u.id);
}
