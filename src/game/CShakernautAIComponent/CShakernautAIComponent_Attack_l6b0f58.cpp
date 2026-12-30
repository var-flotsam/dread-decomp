// CShakernautAIComponent's unit (tools/tu_map.py unit 1047): tries to start the attack the current mode picks (1 or 2)
// on the actor's target; when none starts, the component's slot 0x220 is told.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CShakernautAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU394.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkShakernautParams_sna {
    u8 pad_0x0[0x720];
    f32 near_range;  // 0x720
    f32 threshold;  // 0x724
};

struct UnkShakernautState_sna {
    UnkShakernautParams_sna* params;  // 0x147f8
    u32 mode;  // 0x14800
    u8 pad_0xc[8];
    f32 value;  // 0x1480c
};

struct UnkShakernautActor_sna {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x210];
    void* field_0x258;
};

struct UnkShakernautAI_sna {
    u8 pad_0x0[0x30];
    UnkShakernautActor_sna* actor;  // 0x30
    u8 pad_0x38[7];
    bool field_0x3f;
    u8 pad_0x40[0x147f8 - 0x40];
    UnkShakernautState_sna state;  // 0x147f8
};

// A node of the list below: its link to the next node is at +8.
struct UnkShakernautNode_l6b0f58 {
    u64 field_0x0;
    UnkShakernautNode_l6b0f58* next;
};

// A list of nodes freed through the allocator.
struct UnkShakernautNodeList_l6b0f58 : base::UnkVtableList<void> {
    ~UnkShakernautNodeList_l6b0f58() {
        vtable = g_unk_7101a21540 + 0x10;
        UnkShakernautNode_l6b0f58* n = static_cast<UnkShakernautNode_l6b0f58*>(head);
        while (n) {
            UnkShakernautNode_l6b0f58* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// A counted reference released on destruction.
struct UnkShakernautRef_l6b0f58 {
    UnkRefObject* p;
    ~UnkShakernautRef_l6b0f58() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The query an attack check takes: built by fn_71002c6f80 from the actor and the parameters.
struct UnkShakernautQuery_l6b0f58 {
    UnkShakernautRef_l6b0f58 ref;
    f32 distance_min;  // 0x8
    f32 distance_max;  // 0xc
    u8 pad_0x10[0x9];
    bool field_0x19;
    u8 pad_0x1a[0xe];
    UnkShakernautNodeList_l6b0f58 nodes;  // 0x28

    UnkShakernautQuery_l6b0f58(UnkActor* actor, void* params) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, params);
    }
};

// An attack held inside the AI component.
struct UnkShakernautAttack_l6b0f58 {
    void** vtable;
    u8 pad_0x8[0x60];

    bool vf_0x58(UnkShakernautQuery_l6b0f58* query, u32 mode) {
        return reinterpret_cast<bool (*)(UnkShakernautAttack_l6b0f58*, UnkShakernautQuery_l6b0f58*, u32)>(
            vtable[0x58 / 8])(this, query, mode);
    }
};

// An AI component that attacks, the base of the Shakernaut's.
struct UnkAttackingAI_l6b0f58 {
    void** vtable;
    u8 pad_0x8[0x1138];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x24];
    u8 params[8];  // 0x1168, the attack parameters
    u8 pad_0x1170[0xae];
    bool can_attack;  // 0x121e

    void vf_0x220(bool value) {
        reinterpret_cast<void (*)(UnkAttackingAI_l6b0f58*, bool)>(vtable[0x220 / 8])(this, value);
    }
};
static_assert(__builtin_offsetof(UnkAttackingAI_l6b0f58, can_attack) == 0x121e, "layout");

// The Shakernaut's, as far as this reads it.
struct UnkShakernautOwnAI_l6b0f58 : UnkAttackingAI_l6b0f58 {
    u8 pad_0x1220[0x146d0 - 0x1220];
    UnkShakernautAttack_l6b0f58 attack_0x146d0;
    UnkShakernautAttack_l6b0f58 attack_0x14738;

    void Start(UnkShakernautAttack_l6b0f58* attack) {
        fn_710110592c(reinterpret_cast<char*>(this), reinterpret_cast<char*>(attack));
    }
};
static_assert(__builtin_offsetof(UnkShakernautOwnAI_l6b0f58, attack_0x146d0) == 0x146d0, "layout");
static_assert(__builtin_offsetof(UnkShakernautOwnAI_l6b0f58, attack_0x14738) == 0x14738, "layout");

// The object when it is a Shakernaut's AI component.
static inline ReflectedObject* AsShakernautAI(ReflectedObject* object) {
    if (!object)
        return nullptr;
    const CClass* cls = object->refl_GetDynamicClass();
    fn_71006ad0a4();
    return fn_710009d50c(cls, &g_unk_7172706520) ? object : nullptr;
}

// The actor's AI component when it is a Shakernaut's.
static inline UnkAttackingAI_l6b0f58* GetShakernautAI(UnkShakernautActor_sna* actor) {
    return reinterpret_cast<UnkAttackingAI_l6b0f58*>(
        AsShakernautAI(static_cast<ReflectedObject*>(reinterpret_cast<UnkActor*>(actor)->field_0x240)));
}

// Starts the mode's attack on the target when its check holds on a query for the actor. Non-zero: it did.
static inline u32 StartAttack(UnkShakernautAI_sna* self, UnkShakernautOwnAI_l6b0f58* ai, UnkActor* target) {
    UnkShakernautAttack_l6b0f58* first = &ai->attack_0x146d0;
    UnkShakernautAttack_l6b0f58* second = &ai->attack_0x14738;
    UnkShakernautQuery_l6b0f58 query(reinterpret_cast<UnkActor*>(self->actor), ai->params);
    query.field_0x19 = true;
    f32 distance = __builtin_fabsf(self->actor->x - target->field_0x44);
    query.distance_min = distance;
    query.distance_max = distance;
    switch (self->state.mode) {
    case 1:
        if (first->vf_0x58(&query, ai->mode)) {
            ai->Start(first);
            return true;
        }
        break;
    case 2:
        if (second->vf_0x58(&query, ai->mode)) {
            ai->Start(second);
            return true;
        }
        break;
    }
    return false;
}

bool fn_71006b0f58(UnkShakernautAI_sna* self) {
    UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->actor));
    UnkAttackingAI_l6b0f58* ai = GetShakernautAI(self->actor);
    if (target && ai && ai->can_attack && !fn_71011057fc(reinterpret_cast<UnkRobotSoldierAI_A2_b69*>(ai))) {
        if (StartAttack(self, static_cast<UnkShakernautOwnAI_l6b0f58*>(ai), target))
            return true;
    }
    ai->vf_0x220(true);
    return false;
}
