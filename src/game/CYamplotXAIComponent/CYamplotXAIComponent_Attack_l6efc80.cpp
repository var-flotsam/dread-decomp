// CYamplotXAIComponent's unit: fn_71006efc80 tries to start the chosen attack (the bite, kind 0, or the
// step, kind 1) on the actor's target; when none starts, slot 0x220 is told.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game/CAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/UnkQueryNode_l696088.h"
#include "game/UnkQueryRef_l696088.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU394.h"
#include "game/UnkYamplotXAI_l6efc80.h"
#include "types.h"

// A list of nodes freed through the allocator.
struct UnkYamplotNodeList_l6efc80 : base::UnkVtableList<void> {
    ~UnkYamplotNodeList_l6efc80() {
        vtable = g_unk_7101a21540 + 0x10;
        UnkQueryNode_l696088* n = static_cast<UnkQueryNode_l696088*>(head);
        while (n) {
            UnkQueryNode_l696088* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// The query an attack check takes: built by fn_71002c6f80 from the actor and the parameters.
struct UnkYamplotQuery_l6efc80 {
    UnkQueryRef_l696088 ref;
    f32 field_0x8;
    f32 distance;  // 0xc
    u8 pad_0x10[0x9];
    bool field_0x19;
    u8 pad_0x1a[0xe];
    UnkYamplotNodeList_l6efc80 nodes;  // 0x28

    UnkYamplotQuery_l6efc80(UnkActor* actor, void* params) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, params);
    }
};

struct UnkBiteAttack_ybt;
bool fn_71006eca84(UnkBiteAttack_ybt* self, void* arg1, u32 arg2);
bool fn_71006ed69c(UnkAttackBase* self, void* a, u32 b);

// Starts the chosen attack on the target when its check holds on a query for the actor. Non-zero: it did.
static inline u32 StartAttack_l6efc80(UnkYamplotXAI_l6efc80* self, UnkActor* target) {
    const u32& kind = self->attack_kind;
    UnkYamplotQuery_l6efc80 query(self->actor, self->params);
    query.field_0x19 = true;
    f32 distance = __builtin_fabsf(self->actor->field_0x44 - target->field_0x44);
    query.distance = distance;
    UnkYamplotAttackSlot_l6efc80* attack;
    switch (kind) {
    case 0:
        query.field_0x8 = distance;
        attack = &self->bite;
        if (!fn_71006eca84(reinterpret_cast<UnkBiteAttack_ybt*>(attack), &query, self->mode))
            return false;
        break;
    case 1:
        query.field_0x8 = 0.0f;
        attack = &self->step;
        if (!fn_71006ed69c(reinterpret_cast<UnkAttackBase*>(attack), &query, self->mode))
            return false;
        break;
    default:
        return false;
    }
    fn_710110592c(reinterpret_cast<char*>(self), reinterpret_cast<char*>(attack));
    return true;
}

bool fn_71006efc80(UnkYamplotXAI_l6efc80* self) {
    UnkActor* target = fn_7100d7c990(self->actor);
    if (target && self->can_attack && !fn_71011057fc(reinterpret_cast<UnkRobotSoldierAI_A2_b69*>(self))) {
        if (StartAttack_l6efc80(self, target))
            return true;
    }
    self->vf_0x220(true);
    return false;
}
