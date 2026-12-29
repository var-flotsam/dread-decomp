// In the CCharClassSteamJetComponent unit: fn_71008996ec hands the member at +0x1b8 a counted copy of the owner's (+0x18)
// name id at +0x30 (fn_7100890754), a copy of fn_710090f4a8 with another member offset (CLogicActionTriggerComponent.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "game/UnkActor.h"
#include "game/UnkSteamJetComponent_l898fbc.h"
#include "reflected/CActorComponent.h"
#include "types.h"

using base::UnkStrIdMember;

void fn_7100890754(char* member, base::UnkStrIdMember* id);

void fn_71008996ec(char* self) {
    char* m = reinterpret_cast<char*>(reinterpret_cast<UnkSteamJetComponent_l898fbc*>(self)->ids);
    base::global::StringPoolEntry* d =
        *reinterpret_cast<base::global::StringPoolEntry* const*>(
            reinterpret_cast<UnkActor*>(reinterpret_cast<CActorComponent*>(self)->owner)->field_0x30);
    union Id {
        base::UnkStrIdMember id;
        Id() {}
        ~Id() { id.~UnkStrIdMember(); }
    } u;
    u.id.data = d;
    if (&g_string_pool->empty != d)
        ++d->ref_count;
    fn_7100890754(m, &u.id);
}
