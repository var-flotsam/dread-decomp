// CChozoRobotSoldierAIComponent's unit (tools/tu_map.py unit 694): a check of the component that answers 1
// unless the AI manager focuses on this owner, the running timer is stopped and the registered soldiers
// and the target allow it. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2702.h"
#include "types.h"

// The running timer's limit (+0x2c).
struct UnkRobotSoldierTuning_l470cac {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;
};

// The manager's focus actor at +0x2a0.
struct UnkManagerFocus_l470cac {
    u8 pad_0x0[0x2a0];
    UnkActor* focus;
};

struct UnkSoldierEntry_l470cac {
    u8 pad_0x0[0x10];
    UnkRobotSoldierAI_A2_b69* field_0x10;
};

struct UnkSoldierList_l470cac {
    UnkSoldierEntry_l470cac** data;
    u32 count;

    UnkSoldierEntry_l470cac** begin() { return data; }
    UnkSoldierEntry_l470cac** end() { return data + count; }
};

struct UnkRobotSoldierAI_l470cac {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x7];
    bool field_0x3f;
    u8 pad_0x40[0x19c0 - 0x40];
    bool field_0x19c0;
    u8 pad_0x19c1[0x14b1c - 0x19c1];
    f32 field_0x14b1c;  // running timer (negative when stopped)
    u8 pad_0x14b20[0x14b80 - 0x14b20];
    f32 field_0x14b80;
    u32 field_0x14b84;
};

extern char g_unk_71726cca00[] __attribute__((visibility("hidden")));

bool fn_7100474b20(UnkRobotSoldierAI_l470cac* self);

static inline const UnkRobotSoldierTuning_l470cac& Tuning() {
    return reinterpret_cast<const UnkRobotSoldierTuning_l470cac&>(g_tunable_char_class_chozo_robot_soldier_ai_component);
}

static inline UnkManager_71726af468* GetManager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

static inline bool IsFocus(UnkRobotSoldierAI_l470cac* self) {
    UnkManagerFocus_l470cac* manager = reinterpret_cast<UnkManagerFocus_l470cac*>(GetManager());
    UnkActor* owner = self->owner;
    return manager->focus == owner;
}

// Whether the actor has a +0x208 object that fn_71009e12d0 accepts.
static inline bool IsBusy(UnkActor* target) {
    return target && target->field_0x208 && fn_71009e12d0(target->field_0x208);
}

static inline bool IsRunning(UnkRobotSoldierAI_l470cac* self) {
    f32 timer = self->field_0x14b1c;
    return (timer >= 0.0f) & (timer < Tuning().field_0x2c);
}

// Whether the actor the owner acts against has a +0x208 object whose count is above 1.
static inline bool TargetHasMany(UnkRobotSoldierAI_l470cac* self) {
    UnkActor* target = fn_7100d7c990(self->owner);
    return target && target->field_0x208 && fn_71009e8590(static_cast<UnkFlagged*>(target->field_0x208)) > 1;
}

u32 fn_7100470cac(UnkRobotSoldierAI_l470cac* self) {
    UnkManagerFocus_l470cac* manager = reinterpret_cast<UnkManagerFocus_l470cac*>(GetManager());
    UnkActor* owner = self->owner;
    if (manager->focus != owner)
        return 1;
    UnkActor* target = fn_7100d7c990(owner);
    UnkSoldierList_l470cac* list = reinterpret_cast<UnkSoldierList_l470cac*>(
        fn_7100de94cc(g_unk_7101d47310, reinterpret_cast<const u64*>(g_unk_71726cca00)));

    if (list->count >= 2 && IsFocus(self)) {
        if (IsRunning(self) || self->field_0x14b1c >= Tuning().field_0x2c)
            return 1;
        if (!self->field_0x19c0)
            return 1;
        if (IsBusy(target) && !self->field_0x3f)
            return 1;
        return TargetHasMany(self);
    }

    if (fn_7100474b20(self))
        return 1;
    if (IsRunning(self) || self->field_0x14b1c >= Tuning().field_0x2c)
        return 1;
    if (IsBusy(target) && !self->field_0x3f)
        return 1;

    bool found = false;
    for (UnkSoldierEntry_l470cac* entry : *list) {
        found |= fn_71011057fc(entry ? entry->field_0x10 : nullptr);
        if (found)
            break;
    }
    if (found)
        return 0;

    if (!self->field_0x19c0)
        return 1;
    if (self->field_0x14b84)
        return self->field_0x14b84;
    if (self->field_0x14b80 > 4.0f && !self->field_0x3f)
        return 1;
    if (TargetHasMany(self))
        return 1;
    return self->field_0x14b84;
}
