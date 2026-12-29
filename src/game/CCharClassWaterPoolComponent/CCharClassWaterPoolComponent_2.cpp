// In the CCharClassWaterPoolComponent unit: fn_71009085dc runs the base step (fn_7100878310), hands
// the member at +0xcc0 a counted copy of the owner's (+0x18) name id at +0x30 (fn_710090869c, the
// shape of base::refl_CallWithOwnerId in base/UnkCloneHelpers.h), registers the object with the
// game manager under the id g_unk_7172735088 (fn_7100de9540) and clears the flag at +0xd48.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "game/UnkActor.h"
#include "game/UnkWaterPool.h"
#include "game/UnkGameManager.h"
#include "reflected/CActorComponent.h"
#include "types.h"

using base::UnkStrIdMember;

extern base::global::CStrId g_unk_7172735088 __attribute__((visibility("hidden")));
void fn_7100878310(char*);
void fn_710090869c(char* member, UnkStrIdMember* id);

void fn_71009085dc(char* self) {
    fn_7100878310(self);
    UnkWaterPool* pool = reinterpret_cast<UnkWaterPool*>(self);
    char* m = reinterpret_cast<char*>(&pool->field_0xcc0);
    base::global::StringPoolEntry* d =
        *reinterpret_cast<base::global::StringPoolEntry* const*>(
            reinterpret_cast<UnkActor*>(reinterpret_cast<CActorComponent*>(self)->owner)->field_0x30);
    {
        union Id {
            UnkStrIdMember id;
            Id() {}
            ~Id() { id.~UnkStrIdMember(); }
        } u;
        u.id.data = d;
        if (&g_string_pool->empty != d)
            ++d->ref_count;
        fn_710090869c(m, &u.id);
    }
    fn_7100de9540(g_unk_7101d47310, g_unk_7172735088, reinterpret_cast<UnkWeakTarget*>(self));
    pool->field_0xd48 = false;
}
