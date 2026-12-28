// behaviortree::CScourgeComputeAttackPositionAction: asks the Scourge AI for an attack position, rejects one
// within 5 units of the owner or of the last one rejected, and writes the answers to the named blackboard values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct CScourgeAIComponent;
struct UnkScourgeAI_sca;

void* AllocateObject(u64 size, u32 flags);
bool fn_71006a07e0(UnkScourgeAI_sca* self);
bool fn_71006a0884(CScourgeAIComponent* self);
bool fn_71006a1238(void* state, UnkActor* actor, bool* moving, Vector3* pos, bool* clockwise);
bool fn_71006a249c(void* list, UnkActor* actor, bool flag);

struct UnkScourgeAI_l69d8c4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x14750 - 0x8];
    u8 field_0x14750[1];
};

struct UnkPoint_l69d8c4 {
    f32 x, y;
};

struct UnkMovement_l69d8c4 {
    u8 pad_0x0[0x8c];
    UnkPoint_l69d8c4 position;  // 0x8c
};

struct UnkOwnerComponent_l69d8c4 {
    u8 pad_0x0[0x8e8];
    UnkMovement_l69d8c4 movement;  // 0x8e8
    u8 pad_0x97c[0x1c08 - 0x8e8 - sizeof(UnkMovement_l69d8c4)];
    bool mode;  // 0x1c08
};

struct UnkScourgeAttackPos_l69d8c4 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    base::global::CStrId position_key;  // 0x30
    base::global::CStrId sClockwise;    // 0x38
    base::global::CStrId sUsePos;       // 0x40
    Vector3 last_rejected;              // 0x48
};

static inline UnkScourgeAI_l69d8c4* GetScourgeAI(UnkActor* owner) {
    if (!owner)
        return nullptr;
    auto* component = static_cast<UnkScourgeAI_l69d8c4*>(owner->field_0x240);
    if (!component)
        return nullptr;
    const bool is = fn_710009d50c(component->refl_GetDynamicClass(), fn_710069ef44());
    return is ? component : nullptr;
}

static inline UnkMovement_l69d8c4* GetMovement(UnkOwnerComponent_l69d8c4* component) {
    UnkMovement_l69d8c4* movement = &component->movement;
    return fn_71010cc3a4(component) == 1 ? movement : nullptr;
}

static inline UnkManager_71726af468* GetManager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return g_unk_71726af468;
}

inline bool IsNear5(f32 a, f32 b) {
    return a - 5.0f <= b && a + 5.0f >= b;
}

inline bool IsWithin(const Vector3& a, const Vector3& b) {
    return IsNear5(a.x, b.x) && IsNear5(a.y, b.y) && IsNear5(a.z, b.z);
}

static inline void SetPosition(UnkSelf* behavior, void* record, Vector3 value) {
    fn_7100395600(behavior, record, reinterpret_cast<const CVector3D*>(&value));
}

s32 fn_710069d8c4(UnkScourgeAttackPos_l69d8c4* self) {
    UnkScourgeAI_l69d8c4* ai = GetScourgeAI(self->owner);
    UnkOwnerComponent_l69d8c4* component =
        self->owner ? static_cast<UnkOwnerComponent_l69d8c4*>(self->owner->field_0x218) : nullptr;
    bool moving = false;
    Vector3 start(self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64);
    if (component && fn_71010cc3a4(component) == 1) {
        const UnkMovement_l69d8c4* movement = GetMovement(component);
        start.z = 0.0f;
        const UnkPoint_l69d8c4 point = movement->position;
        start.x = point.x;
        start.y = point.y;
    }
    Vector3 pos = start;
    bool clockwise = component->mode;
    if (!ai || !fn_71006a1238(ai->field_0x14750, self->owner, &moving, &pos, &clockwise))
        return 6;
    bool use_pos;
    if (fn_71006a07e0(reinterpret_cast<UnkScourgeAI_sca*>(ai)) &&
        fn_71006a0884(reinterpret_cast<CScourgeAIComponent*>(ai)) &&
        !fn_71006a249c(GetManager()->field_0x5e0, self->owner, true)) {
        use_pos = true;
        moving = true;
        pos = start;
    } else if (!moving) {
        use_pos = false;
    } else if (IsWithin(pos, start) || IsWithin(pos, self->last_rejected)) {
        use_pos = false;
        moving = false;
        self->last_rejected = pos;
    } else {
        use_pos = true;
    }
    if (self->sUsePos.data != &g_string_pool->empty)
        fn_7100395474(reinterpret_cast<UnkSelf*>(self), &self->sUsePos, use_pos);
    if (self->sClockwise.data != &g_string_pool->empty)
        fn_7100395474(reinterpret_cast<UnkSelf*>(self), &self->sClockwise, clockwise);
    if (self->position_key.data != &g_string_pool->empty)
        SetPosition(reinterpret_cast<UnkSelf*>(self), &self->position_key, pos);
    return 2;
}
