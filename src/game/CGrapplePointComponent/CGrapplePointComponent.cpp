// In the CGrapplePointComponent unit: fn_71008223f8 hands the member at +0x48 a counted copy of the owner's (+0x18)
// name id at +0x30 (fn_710082248c), a copy of fn_710090f4a8 with another member offset (CLogicActionTriggerComponent.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "game/UnkActor.h"
#include "reflected/CGrapplePointComponent.h"
#include "types.h"

using base::UnkStrIdMember;

void fn_710082248c(char* member, base::UnkStrIdMember* id);

void fn_71008223f8(char* self) {
    CGrapplePointComponent* component = reinterpret_cast<CGrapplePointComponent*>(self);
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
    fn_710082248c(m, &u.id);
}
