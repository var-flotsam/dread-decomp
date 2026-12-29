// In the CMultiLockOnBlockComponent unit: fn_71008828dc hands the member at +0x70 a counted copy of the owner's (+0x18)
// name id at +0x30 (fn_7100882970), a copy of fn_710090f4a8 with another member offset (CLogicActionTriggerComponent.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "game/UnkActor.h"
#include "reflected/CMultiLockOnBlockComponent.h"
#include "types.h"

using base::UnkStrIdMember;

void fn_7100882970(char* member, base::UnkStrIdMember* id);

void fn_71008828dc(char* self) {
    CMultiLockOnBlockComponent* component = reinterpret_cast<CMultiLockOnBlockComponent*>(self);
    char* m = reinterpret_cast<char*>(&component->blackboard_ids);
    base::global::StringPoolEntry* d =
        *reinterpret_cast<base::global::StringPoolEntry* const*>(
            reinterpret_cast<UnkActor*>(component->owner)->field_0x30);
    union Id {
        base::UnkStrIdMember id;
        Id() {}
        ~Id() { id.~UnkStrIdMember(); }
    } u;
    u.id.data = d;
    if (&g_string_pool->empty != d)
        ++d->ref_count;
    fn_7100882970(m, &u.id);
}
