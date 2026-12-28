// CKraidFierceSwipeAttack's unit (unit 915): whether the attack can start, given the owner's Kraid AI
// component and the place of two of its attacks in the request's list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CKraidAIComponent.h"
#include "game/CKraidAttack.h"
#include "game/UnkActor.h"
#include "types.h"

using base::reflection::ReflectedObject;

// Entries of the Kraid AI component's attacker list.
struct UnkKraidAttackNode_l5f44f0 {
    u8 unk_0x0[0x8];
    void* attack;  // 0x8
    u8 unk_0x10[0x8];
    UnkKraidAttackNode_l5f44f0* next;  // 0x18
};

struct UnkKraidAI_l5f44f0 : ReflectedObject {
    u8 unk_0x8[0x14b78];
    u8 slap_attack[0x40];   // 0x14b80
    u8 other_attack[0x40];  // 0x14bc0
};
static_assert(__builtin_offsetof(UnkKraidAI_l5f44f0, slap_attack) == 0x14b80, "");
static_assert(__builtin_offsetof(UnkKraidAI_l5f44f0, other_attack) == 0x14bc0, "");

struct UnkAttackList_l5f44f0 {
    u8 unk_0x0[0x10];
    UnkKraidAttackNode_l5f44f0* head;  // 0x10
};

struct UnkAttackContext_l5f44f0 {
    u8 unk_0x0[0x20];
    UnkAttackList_l5f44f0* list;  // 0x20
};

struct UnkKraidFierceSwipeAttack_l5f44f0 {
    u8 unk_0x0[0x8];
    UnkActor* owner;  // 0x8
};

// Whether the other attack is listed with too few attacks before it.
static inline bool ComesTooSoon(bool listed, bool few_before) {
    return listed && few_before;
}

bool fn_71005f44f0(UnkKraidFierceSwipeAttack_l5f44f0* self, UnkAttackContext_l5f44f0* context, void* b) {
    UnkSelf_kt41* base = reinterpret_cast<UnkSelf_kt41*>(self);
    if (!fn_71005f2014(base, context, b))
        return false;
    UnkKraidAI_l5f44f0* ai = static_cast<UnkKraidAI_l5f44f0*>(self->owner->field_0x240);
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005fac74()) || !fn_7100d7c990(self->owner))
        return true;
    if (!fn_71005f20e4(base))
        return false;
    u32 others = 0;
    bool other_seen = false;
    const void* other = ai->other_attack;
    const void* slap = ai->slap_attack;
    for (UnkKraidAttackNode_l5f44f0* node = context->list->head; node; node = node->next) {
        if (node->attack == slap) {
            if (others == 0)
                return false;
            break;
        }
        bool is_other = node->attack == other;
        other_seen |= is_other;
        others += !is_other;
        if (is_other)
            break;
    }
    if (ComesTooSoon(other_seen, others < 2))
        return false;
    return !fn_71005ff8c0(ai);
}
