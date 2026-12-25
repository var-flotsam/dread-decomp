// CChozoRobotSoldierAIComponent's unit: cuts a robot soldier's horizontal speed so that it does not run into
// another registered soldier at nearly the same height; returns whether it was cut.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSoldierAI_l4745a8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
};

struct UnkSoldierEntry_l4745a8 {
    u8 pad_0x0[0x10];
    UnkSoldierAI_l4745a8* ai;
};

struct UnkSoldierList_l4745a8 {
    UnkSoldierEntry_l4745a8** data;
    u32 count;

    UnkSoldierEntry_l4745a8** begin() { return data; }
    UnkSoldierEntry_l4745a8** end() { return data + count; }
};

// What a check did to a move, as bits.
enum UnkMoveChange_l4745a8 : u32 {
    kMoveUnchanged_l4745a8 = 0,
    kMoveSpeedCut_l4745a8 = 1,
};

struct UnkSoldierMove_l4745a8 {
    u8 pad_0x0[0x60];
    f32 field_0x60;
    u8 pad_0x64[0x8];
    f32 speed;  // 0x6c

    void SetSpeed(f32 value) {
        speed = value;
        field_0x60 = value;
    }

    // Cuts the speed so that a step from my_x ends 201 or more from other_x; sets change when it had to.
    void StopShortOf(f32 other_x, f32 my_x, UnkMoveChange_l4745a8& change) {
        if (my_x > other_x && speed < 0.0f) {
            const f32 overlap = (other_x + 201.0f) - (my_x + speed);
            if (overlap > 0.0f) {
                SetSpeed(std::min(speed + overlap, 0.0f));
                change = kMoveSpeedCut_l4745a8;
            }
        } else if (my_x < other_x && speed > 0.0f) {
            const f32 overlap = (my_x + speed) - (other_x - 201.0f);
            if (overlap > 0.0f) {
                SetSpeed(std::max(speed - overlap, 0.0f));
                change = kMoveSpeedCut_l4745a8;
            }
        }
    }
};

extern char g_unk_71726cca00[] __attribute__((visibility("hidden")));
__attribute__((visibility("hidden"))) extern char g_unk_71726cca50[];  // the soldier's class

// The object as a CChozoRobotSoldierAIComponent, null when it is none. The class getter runs for its registration.
inline UnkSoldierAI_l4745a8* AsSoldierAI_l4745a8(ReflectedObject* object) {
    if (!object)
        return nullptr;
    const base::reflection::CClass* type = object->refl_GetDynamicClass();
    fn_710046ea2c();
    const bool is_soldier =
        fn_710009d50c(type, reinterpret_cast<const base::reflection::CType*>(g_unk_71726cca50));
    return is_soldier ? reinterpret_cast<UnkSoldierAI_l4745a8*>(object) : nullptr;
}

static inline bool IsNear(f32 value, f32 target, f32 tolerance) {
    const f32 low = target - tolerance;
    const f32 high = target + tolerance;
    return (value <= high) & (value >= low);
}

bool fn_71004745a8(ReflectedObject* component, void* arg) {
    UnkSoldierAI_l4745a8* self = reinterpret_cast<UnkSoldierAI_l4745a8*>(component);
    UnkSoldierMove_l4745a8* move = static_cast<UnkSoldierMove_l4745a8*>(arg);
    if (!(move->speed != 0.0f))
        return false;

    UnkMoveChange_l4745a8 change = kMoveUnchanged_l4745a8;
    UnkSoldierAI_l4745a8* ai = AsSoldierAI_l4745a8(static_cast<ReflectedObject*>(self->owner->field_0x240));
    if (ai) {
        UnkSoldierList_l4745a8* soldiers = reinterpret_cast<UnkSoldierList_l4745a8*>(
            fn_7100de94cc(g_unk_7101d47310, reinterpret_cast<const u64*>(g_unk_71726cca00)));
        for (UnkSoldierEntry_l4745a8* entry : *soldiers) {
            UnkSoldierAI_l4745a8* other = entry ? entry->ai : nullptr;
            if (other == ai)
                continue;
            UnkActor* me = self->owner;
            const f32 my_y = me->field_0x54;
            if (!IsNear(other->owner->field_0x54, my_y, 100.0f))
                continue;
            const f32 other_x = other->owner->field_0x44;
            const f32 my_x = me->field_0x44;
            move->StopShortOf(other_x, my_x, change);
        }
    }
    return (change & kMoveSpeedCut_l4745a8) != 0;
}
