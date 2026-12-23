// CChozoRobotSoldierAIComponent's unit: picks the attack the robot soldier starts against its target (a
// fixed attack, else one chosen by the current state) and starts it; with none, slot 0x220 is told.
// Names and layouts are placeholders.
#include <math.h>
#include <stdlib.h>

#include "base/UnkVtableList.h"
#include "game/CAttack.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU394.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

// A node of the list below: its link to the next node is at +8.
struct UnkRobotSoldierNode_l470f3c {
    u64 field_0x0;
    UnkRobotSoldierNode_l470f3c* next;
};

// A list of nodes freed through the allocator.
struct UnkRobotSoldierNodeList_l470f3c : base::UnkVtableList<void> {
    ~UnkRobotSoldierNodeList_l470f3c() {
        vtable = g_unk_7101a21540 + 0x10;
        UnkRobotSoldierNode_l470f3c* n = static_cast<UnkRobotSoldierNode_l470f3c*>(head);
        while (n) {
            UnkRobotSoldierNode_l470f3c* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// A counted reference released on destruction.
struct UnkRobotSoldierRef_l470f3c {
    UnkRefObject* p;
    ~UnkRobotSoldierRef_l470f3c() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The query an attack check takes: built by fn_71002c6f80 from the actor and the attacks started last.
struct UnkRobotSoldierQuery_l470f3c {
    UnkRobotSoldierRef_l470f3c ref;
    f32 field_0x8;
    f32 distance;  // 0xc
    u8 pad_0x10[0x9];
    bool field_0x19;
    u8 pad_0x1a[0xe];
    UnkRobotSoldierNodeList_l470f3c nodes;  // 0x28

    UnkRobotSoldierQuery_l470f3c(UnkActor* actor, void* history) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, history);
    }
};

struct UnkDashSlashAttack_b49;
bool fn_710046971c(CAttack* self, void* arg, u32 mode);
u8 CChozoRobotSoldierUppercutAttack_CanStart(UnkDashSlashAttack_b49* self, void* a, u32 b);
bool CChozoRobotSoldierDashSlashAttack_CanStart(UnkDashSlashAttack_b49* self, void* a, u32 b);
struct UnkCannonShot_l464a50;
bool fn_7100464a50(UnkCannonShot_l464a50* self, void* query, u32 mode);

// An attack started before: the attack at +0x8, the one before it in the node at +0x18.
struct UnkAttackHistoryNode_l470f3c {
    u8 pad_0x0[0x8];
    const CAttack* attack;
    u8 pad_0x10[0x8];
    UnkAttackHistoryNode_l470f3c* previous;
};

// The attacks started last, newest first.
struct UnkAttackHistory_l470f3c {
    void* vtable;
    u32 count;
    UnkAttackHistoryNode_l470f3c* last;  // 0x10

    // Whether the last two attacks were both this one.
    bool LastTwoAre(const CAttack* attack) const {
        return count != 0 && last && last->attack == attack && last->previous && last->previous->attack == attack;
    }
};

struct UnkRobotSoldierTuning_ovb0002 {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;  // the timer's limit
    u8 pad_0x30[0x20];
    f32 field_0x50;  // a chance, 0 to 1
};

// The distance limits this function reads from the tuning block.
struct UnkRobotSoldierLimits_l470f3c {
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

struct UnkRobotSoldierAI_l470f3c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x10ec];
    f32 distance;  // 0x1124
    u8 pad_0x1128[0x18];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x24];
    UnkAttackHistory_l470f3c history;  // 0x1168
    u8 pad_0x1180[0x9e];
    bool enabled;  // 0x121e
    u8 pad_0x121f[0x13789];
    u8 cannon_shot[0x70];   // 0x149a8
    u8 dash_slash[0x48];  // 0x14a18
    u8 attack_0x14a60[0x30];
    u8 uppercut[0xf8];  // 0x14a90
    u32 state;          // 0x14b88

    void vf_0x220(bool value) {
        reinterpret_cast<void (*)(UnkRobotSoldierAI_l470f3c*, bool)>(vtable[0x220 / 8])(this, value);
    }

    void Start(CAttack* attack) {
        fn_710110592c(reinterpret_cast<char*>(this), reinterpret_cast<char*>(attack));
    }
};
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l470f3c, enabled) == 0x121e, "layout");
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l470f3c, cannon_shot) == 0x149a8, "layout");
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l470f3c, state) == 0x14b88, "layout");

static inline UnkManager_71726af468* Manager_l470f3c() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

static inline f32 RandomUnit_l470f3c() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange_l470f3c(f32 low, f32 high) {
    return low + RandomUnit_l470f3c() * (high - low);
}

// Whether the target is out of the range the other attacks keep to.
static inline bool OutOfRange_l470f3c(UnkRobotSoldierAI_l470f3c* self, UnkActor* actor) {
    const UnkRobotSoldierLimits_l470f3c& limits =
        reinterpret_cast<const UnkRobotSoldierLimits_l470f3c&>(g_tunable_char_class_chozo_robot_soldier_ai_component);
    UnkTargetInfo_l470f3c* info = static_cast<UnkTargetInfo_l470f3c*>(actor->field_0x298);
    if (info) {
        UnkTargetSlots_l470f3c* slots = info->slots;
        if (slots->entry && slots->entry->state && slots->entry->state->kind == 5 && slots->field_0x28)
            return self->distance < 0.0f || self->distance > limits.field_0x44;
    }
    return self->distance < 0.0f || self->distance > limits.field_0x40;
}

// Starts the first attack the query allows, picked by the current state. Non-zero: it did.
static inline u32 StartAttack_l470f3c(UnkRobotSoldierAI_l470f3c* self, UnkActor* target) {
    UnkRobotSoldierQuery_l470f3c query(self->actor, &self->history);
    query.field_0x19 = true;
    query.field_0x8 = query.distance = fabsf(self->actor->field_0x44 - target->field_0x44);

    CAttack* fixed = reinterpret_cast<CAttack*>(self->attack_0x14a60);
    if (fn_710046971c(fixed, &query, self->mode)) {
        self->Start(fixed);
        return true;
    }
    switch (self->state) {
    case 0: {
        UnkDashSlashAttack_b49* uppercut = reinterpret_cast<UnkDashSlashAttack_b49*>(self->uppercut);
        const bool can_uppercut = CChozoRobotSoldierUppercutAttack_CanStart(uppercut, &query, self->mode) & 1;
        UnkDashSlashAttack_b49* dash_slash = reinterpret_cast<UnkDashSlashAttack_b49*>(self->dash_slash);
        const bool can_dash_slash = CChozoRobotSoldierDashSlashAttack_CanStart(dash_slash, &query, self->mode);
        if (can_uppercut && can_dash_slash) {
            // Either, but not the same one three times in a row.
            if (!(RandomRange_l470f3c(0.0f, 1.0f) <= 0.6f)) {
                if (self->history.LastTwoAre(reinterpret_cast<CAttack*>(dash_slash)))
                    self->Start(reinterpret_cast<CAttack*>(uppercut));
                else
                    self->Start(reinterpret_cast<CAttack*>(dash_slash));
            } else {
                if (self->history.LastTwoAre(reinterpret_cast<CAttack*>(uppercut)))
                    self->Start(reinterpret_cast<CAttack*>(dash_slash));
                else
                    self->Start(reinterpret_cast<CAttack*>(uppercut));
            }
            return true;
        }
        if (can_uppercut) {
            self->Start(reinterpret_cast<CAttack*>(uppercut));
            return true;
        }
        if (can_dash_slash) {
            self->Start(reinterpret_cast<CAttack*>(dash_slash));
            return true;
        }
        break;
    }
    case 1: {
        UnkManager_71726af468* manager = Manager_l470f3c();
        UnkActor* actor = self->actor;
        if (reinterpret_cast<UnkManagerView_l470f3c*>(manager)->field_0x2a0 == actor ||
            OutOfRange_l470f3c(self, actor)) {
            UnkCannonShot_l464a50* cannon_shot = reinterpret_cast<UnkCannonShot_l464a50*>(self->cannon_shot);
            if (fn_7100464a50(cannon_shot, &query, self->mode)) {
                self->Start(reinterpret_cast<CAttack*>(cannon_shot));
                return true;
            }
        }
        break;
    }
    }
    return false;
}

bool fn_7100470f3c(UnkRobotSoldierAI_l470f3c* self) {
    UnkActor* target = fn_7100d7c990(self->actor);
    if (target && self->enabled && !fn_71011057fc(reinterpret_cast<UnkRobotSoldierAI_A2_b69*>(self))) {
        if (StartAttack_l470f3c(self, target))
            return true;
    }
    self->vf_0x220(true);
    return false;
}
