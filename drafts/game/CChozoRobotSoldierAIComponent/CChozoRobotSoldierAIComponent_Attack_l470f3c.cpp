// CChozoRobotSoldierAIComponent unit: picks the attack the robot soldier starts against its target (a
// fixed attack, then one chosen by the current state) and starts it; with none it hands control back.
// Names and layouts are placeholders.
#include <stdlib.h>

#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/CAttack.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU394.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

// A node of the list below: its link to the next node is at +8.
struct UnkQueryNode_l470f3c {
    u64 field_0x0;
    UnkQueryNode_l470f3c* next;
};

// A list of nodes freed through the allocator.
struct UnkQueryNodeList_l470f3c : base::UnkVtableList<void> {
    ~UnkQueryNodeList_l470f3c() {
        vtable = g_unk_7101a21540 + 0x10;
        UnkQueryNode_l470f3c* n = static_cast<UnkQueryNode_l470f3c*>(head);
        while (n) {
            UnkQueryNode_l470f3c* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// A counted reference released on destruction.
struct UnkQueryRef_l470f3c {
    UnkRefObject* p;
    ~UnkQueryRef_l470f3c() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The query an attack check takes: built by fn_71002c6f80 from the actor and the parameters.
struct UnkAttackQuery_l470f3c {
    UnkQueryRef_l470f3c ref;
    f32 field_0x8;
    f32 field_0xc;
    u8 pad_0x10[9];
    bool field_0x19;
    u8 pad_0x1a[0xe];
    UnkQueryNodeList_l470f3c nodes;  // 0x28

    UnkAttackQuery_l470f3c(UnkActor* actor, void* params) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, params);
    }
};
static_assert(__builtin_offsetof(UnkAttackQuery_l470f3c, nodes) == 0x28, "layout");

struct UnkDashSlashAttack_b49;
bool fn_710046971c(CAttack* self, void* arg, u32 mode);
u8 CChozoRobotSoldierUppercutAttack_CanStart(UnkDashSlashAttack_b49* self, void* a, u32 b);
bool CChozoRobotSoldierDashSlashAttack_CanStart(UnkDashSlashAttack_b49* self, void* a, u32 b);
bool fn_7100464a50(CAttack* self, void* query, u32 mode);
bool fn_710110592c(char* p0, char* p1);

// The attacks started last: the attack at +0x8, the one before it in the node at +0x18.
struct UnkAttackHistory_l470f3c {
    u8 pad_0x0[0x8];
    void* attack;
    u8 pad_0x10[0x8];
    UnkAttackHistory_l470f3c* previous;
};

// The tuning values this function reads.
struct UnkRobotSoldierTuning_l470f3c {
    u8 pad_0x0[0x40];
    f32 field_0x40;  // the distance limit
    f32 field_0x44;  // the distance limit with the target's special state
};

struct UnkTargetState_l470f3c {
    u8 pad_0x0[0x10];
    u32 kind;
};
struct UnkTargetEntry_l470f3c {
    u8 pad_0x0[0x10];
    UnkTargetState_l470f3c* state;
};
struct UnkTargetSlots_l470f3c {
    UnkTargetEntry_l470f3c* entry;
    u8 pad_0x8[0x20];
    void* field_0x28;
};
struct UnkTargetInfo_l470f3c {
    u8 pad_0x0[0xb0];
    UnkTargetSlots_l470f3c* slots;
};

// The manager's view this function needs.
struct UnkManagerView_l470f3c {
    u8 pad_0x0[0x2a0];
    UnkActor* field_0x2a0;
};

struct UnkRobotSoldierAI_l470f3c;
struct UnkRobotSoldierAIVtable_l470f3c {
    u8 pad_0x0[0x220];
    void (*vf_0x220)(UnkRobotSoldierAI_l470f3c* self, bool value);
};

struct UnkRobotSoldierAI_l470f3c {
    UnkRobotSoldierAIVtable_l470f3c* vtable;
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x10ec];
    f32 distance;  // 0x1124
    u8 pad_0x1128[0x18];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x24];
    u8 params[0x8];  // 0x1168
    u32 historyCount;  // 0x1170
    u8 pad_0x1174[0x4];
    UnkAttackHistory_l470f3c* history;  // 0x1178
    u8 pad_0x1180[0x9e];
    bool enabled;  // 0x121e
    u8 pad_0x121f[0x13789];
    u8 attack_0x149a8[0x70];
    u8 dashSlash[0x48];  // 0x14a18
    u8 attack_0x14a60[0x30];
    u8 uppercut[0xf8];  // 0x14a90
    u32 state;  // 0x14b88

    bool LastTwoAttacksAre(void* attack) const {
        return historyCount != 0 && history && history->attack == attack && history->previous &&
               history->previous->attack == attack;
    }
};
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l470f3c, enabled) == 0x121e, "layout");
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l470f3c, attack_0x149a8) == 0x149a8, "layout");
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l470f3c, state) == 0x14b88, "layout");

static inline UnkManager_71726af468* AIManager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

static inline f32 RandomUnit() {
    f32 r = (rand() & 0x7fff) * (1.0 / 32767.0);
    return r + 0.0f;
}

// Whether the target is out of the range the ranged attack keeps to.
static inline bool OutOfRange(UnkRobotSoldierAI_l470f3c* self, UnkActor* actor) {
    const UnkRobotSoldierTuning_l470f3c* tuning =
        reinterpret_cast<const UnkRobotSoldierTuning_l470f3c*>(&g_unk_71726cc6d8);
    UnkTargetInfo_l470f3c* info = static_cast<UnkTargetInfo_l470f3c*>(actor->field_0x298);
    if (info) {
        UnkTargetSlots_l470f3c* slots = info->slots;
        if (slots->entry && slots->entry->state && slots->entry->state->kind == 5 && slots->field_0x28)
            return self->distance < 0.0f || self->distance > tuning->field_0x44;
    }
    return self->distance < 0.0f || self->distance > tuning->field_0x40;
}

static inline bool Start(UnkRobotSoldierAI_l470f3c* self, char* attack) {
    fn_710110592c(reinterpret_cast<char*>(self), attack);
    return true;
}

// Starts the first attack the query allows, picked by the current state.
static inline bool TryStartAttack(UnkRobotSoldierAI_l470f3c* self, UnkAttackQuery_l470f3c* query) {
    if (fn_710046971c(reinterpret_cast<CAttack*>(self->attack_0x14a60), query, self->mode))
        return Start(self, reinterpret_cast<char*>(self->attack_0x14a60));
    switch (self->state) {
    case 0: {
        char* uppercut = reinterpret_cast<char*>(self->uppercut);
        bool canUppercut = CChozoRobotSoldierUppercutAttack_CanStart(
            reinterpret_cast<UnkDashSlashAttack_b49*>(uppercut), query, self->mode);
        char* dashSlash = reinterpret_cast<char*>(self->dashSlash);
        bool canDashSlash = CChozoRobotSoldierDashSlashAttack_CanStart(
            reinterpret_cast<UnkDashSlashAttack_b49*>(dashSlash), query, self->mode);
        if (canUppercut && canDashSlash) {
            if (!(RandomUnit() <= 0.6f))
                return Start(self, self->LastTwoAttacksAre(dashSlash) ? uppercut : dashSlash);
            return Start(self, self->LastTwoAttacksAre(uppercut) ? dashSlash : uppercut);
        }
        if (canUppercut)
            return Start(self, uppercut);
        if (canDashSlash)
            return Start(self, dashSlash);
        return false;
    }
    case 1: {
        UnkManager_71726af468* manager = AIManager();
        UnkActor* actor = self->actor;
        if ((reinterpret_cast<UnkManagerView_l470f3c*>(manager)->field_0x2a0 == actor || OutOfRange(self, actor)) &&
            fn_7100464a50(reinterpret_cast<CAttack*>(self->attack_0x149a8), query, self->mode))
            return Start(self, reinterpret_cast<char*>(self->attack_0x149a8));
        return false;
    }
    }
    return false;
}

bool fn_7100470f3c(UnkRobotSoldierAI_l470f3c* self) {
    UnkActor* target = fn_7100d7c990(self->actor);
    if (target && self->enabled && !fn_71011057fc(reinterpret_cast<UnkRobotSoldierAI_A2_b69*>(self))) {
        bool started;
        {
            UnkAttackQuery_l470f3c query(self->actor, self->params);
            query.field_0x19 = true;
            query.field_0x8 = query.field_0xc = __builtin_fabsf(self->actor->field_0x44 - target->field_0x44);
            started = TryStartAttack(self, &query);
        }
        if (started)
            return true;
    }
    self->vtable->vf_0x220(self, true);
    return false;
}
