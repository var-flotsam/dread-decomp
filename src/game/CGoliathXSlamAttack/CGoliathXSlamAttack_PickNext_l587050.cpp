// CGoliathXSlamAttack's unit: the attack's delay, and the name of the attack the owner's AI component is to use next
// (+0x1780). When this attack was used second to last, or six times in ten, the name is g_unk_71726e5730 and the
// result 0; otherwise it is the one the attack's definition names and the result 0.3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

extern __attribute__((visibility("hidden"))) CStrId g_unk_71726e5730;

struct UnkSlamAttack_l587050;

struct UnkAttackNode_l587050 {
    u8 pad_0x0[0x8];
    UnkSlamAttack_l587050* attack;  // 0x8
    u8 pad_0x10[0x8];
    UnkAttackNode_l587050* prev;  // 0x18
    UnkAttackNode_l587050* next;  // 0x20
};

// The attacks used so far, oldest first.
struct UnkAttackHistory_l587050 {
    u32 count;
    UnkAttackNode_l587050* last;   // 0x8
    UnkAttackNode_l587050* first;  // 0x10

    // The entry `n` places before the last one (there must be one), walking from the nearer end.
    UnkAttackNode_l587050* FromEnd(u32 n) {
        UnkAttackNode_l587050* node;
        if (n < count / 2) {
            node = last;
            for (u32 i = 0; i < n; ++i)
                node = node->prev;
        } else {
            node = first;
            for (u32 left = count; --left != n;)
                node = node->next;
        }
        return node;
    }
};

struct UnkAIComponent_l587050 : ReflectedObject {
    u8 pad_0x8[0x1168];
    UnkAttackHistory_l587050 history;  // 0x1170
    u8 pad_0x1188[0x5f8];
    CStrId next_attack;  // 0x1780
};
static_assert(__builtin_offsetof(UnkAIComponent_l587050, next_attack) == 0x1780, "next_attack");

struct UnkSlamDef_l587050 {
    u8 pad_0x0[0x38];
    CStrId next_attack;  // 0x38
};

struct UnkSlamAttack_l587050 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x60];
    UnkSlamDef_l587050* def;  // 0x70
};

static inline f32 Random01() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }

f32 fn_7100587050(UnkSlamAttack_l587050* self) {
    ReflectedObject* object = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71010f6b50())) {
        UnkAIComponent_l587050* ai = static_cast<UnkAIComponent_l587050*>(object);
        bool usedBefore = ai->history.count >= 2 && ai->history.FromEnd(1)->attack == self;
        if (!usedBefore && Random01() <= 0.4f) {
            ai->next_attack = self->def->next_attack;
        } else {
            ai->next_attack = g_unk_71726e5730;
            return 0.0f;
        }
    }
    return 0.3f;
}
