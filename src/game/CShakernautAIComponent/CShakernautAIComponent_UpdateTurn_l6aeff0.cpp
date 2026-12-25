// CShakernautAIComponent unit (tools/tu_map.py unit 1047): after the base update (fn_7101101c44), either turns the
// movement round when a turn was asked for, or, while a check is pending, looks up whether the owner stands in the
// sub-area manager's current area and then tries to find a spot to move to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2577.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "reflected/CCharClassIgnoreAttackTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkAI_l101c44;
struct UnkObjB_b189;
struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkShakernautAI_b65a4;
struct UnkShakernautAI_l6a6eac;

extern bool g_unk_7172706401;

void fn_7101101c44(UnkAI_l101c44* self, f32 dt, bool flag);
bool fn_71006af438(UnkShakernautAI_l6a6eac* self, const Vector3* target, bool* out);
bool fn_71006af848(UnkShakernautAI_b65a4* self);

// A direction that may be unset: its value and flag.
struct UnkOptVec3Data_l6aeff0 {
    Vector3 value;
    bool set;

    void Set(const Vector3& v) {
        value = v;
        set = true;
    }
};

// The optional wrapper: constructing it clears the value and the flag (up to the flag, 13 bytes).
struct UnkOptVec3_l6aeff0 : UnkOptVec3Data_l6aeff0 {
    UnkOptVec3_l6aeff0() : UnkOptVec3Data_l6aeff0() {}
};

// The block handed to the movement (fn_71010c7e6c) to turn it.
struct UnkMoveParamsHead_l6aeff0 {
    void** vtable;
    f32 field_0x8;
    bool field_0xc;
    u8 pad_0xd[7];
    bool field_0x14;
    UnkOptVec3_l6aeff0 dir;  // 0x18
    UnkOptVec3_l6aeff0 field_0x28;
    u32 kind;  // 0x38
    u8 pad_0x3c;
    bool field_0x3d;
    u8 pad_0x3e;
    bool field_0x3f;
    u8 pad_0x40;
    bool field_0x41;
    u8 pad_0x42[2];

    UnkMoveParamsHead_l6aeff0() : field_0xc(false), field_0x14(false), dir(), field_0x28() {}
};

// The whole block: another optional vector follows the head at +0x44, and the flags after it use its tail padding.
struct UnkMoveParams_l6aeff0 : UnkMoveParamsHead_l6aeff0, UnkOptVec3Data_l6aeff0 {
    u8 pad_0x51;
    bool field_0x52;

    UnkMoveParams_l6aeff0() {
        vtable = g_unk_7101a24db8 + 2;
        field_0x3d = false;
        field_0x3f = false;
        field_0x41 = false;
        field_0x52 = false;
        new (static_cast<UnkOptVec3Data_l6aeff0*>(this)) UnkOptVec3_l6aeff0();
        kind = 1;
    }
};
static_assert(__builtin_offsetof(UnkMoveParams_l6aeff0, field_0x52) == 0x52, "layout");

// The block handed to the navigation (fn_71006f4b0c) to turn it.
struct UnkNavTurnParams_l6aeff0 {
    void** vtable;
    UnkOptVec3_l6aeff0 dir;  // 0x8
    f32 field_0x18;
    bool field_0x1c;
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;  // 0x34

    UnkNavTurnParams_l6aeff0()
        : vtable(g_unk_7101a24b58 + 2), dir(), field_0x1c(false), field_0x20(0), field_0x28(0), field_0x30(false),
          kind(0) {}
};
static_assert(__builtin_offsetof(UnkNavTurnParams_l6aeff0, kind) == 0x34, "layout");

static inline Vector3 operator-(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

// The movement: the way it faces (vf_0x370) and the last way it went.
struct UnkShakernautMovement_l6aeff0 {
    void** vtable;
    u8 pad_0x8[0x68];
    Vector3 last_dir;  // 0x70

    Vector3 Direction() {
        return reinterpret_cast<Vector3 (*)(UnkShakernautMovement_l6aeff0*)>(vtable[0x370 / 8])(this);
    }
    void SetLastDirection(const Vector3& v) {
        if (!(IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f) && IsNear(v.z, 0.0f)))
            last_dir = v;
    }
};

// A sub-area record: its id comes first.
struct UnkSubArea_l6aeff0 {
    void* id;
};

// The sub-area manager: the current sub-area at 0x3f0.
struct UnkSubAreaManager_l6aeff0 {
    u8 pad_0x0[0x3f0];
    UnkSubArea_l6aeff0* current;
};

struct UnkShakernautAI_l6aeff0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x121e - 0x38];
    bool check_pending;  // 0x121e
    u8 pad_0x121f[0x1468a - 0x121f];
    bool turned;  // 0x1468a
    u8 pad_0x1468b[0x148a0 - 0x1468b];
    bool turn_pending;    // 0x148a0
    bool turn_requested;  // 0x148a1
    bool side;            // 0x148a2: which side the spot found is on
};
static_assert(__builtin_offsetof(UnkShakernautAI_l6aeff0, turned) == 0x1468a, "layout");
static_assert(__builtin_offsetof(UnkShakernautAI_l6aeff0, side) == 0x148a2, "layout");

// The sub-area manager, created on first use.
static inline UnkSubAreaManager_l6aeff0* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaManager_l6aeff0*>(manager);
}

static inline bool IsCurrent(const UnkRecB_b189* area) {
    const UnkSubArea_l6aeff0* current = SubAreaManager()->current;
    return reinterpret_cast<const UnkSubArea_l6aeff0*>(area)->id == current->id;
}

static inline Vector3 PositionOf(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71006aeff0(UnkShakernautAI_l6aeff0* self, f32 dt, bool flag) {
    fn_7101101c44(reinterpret_cast<UnkAI_l101c44*>(self), dt, flag);
    if (!self->check_pending || !g_unk_7172706401) {
        if (!self->turn_requested) {
            self->turn_pending = false;
            return;
        }
        if (fn_7100d7bea0(self->owner, 2))
            return;
        auto* movement = static_cast<UnkShakernautMovement_l6aeff0*>(self->owner->field_0x218);
        UnkNavTurnParams_l6aeff0 turn;
        UnkMoveParams_l6aeff0 move;
        move.dir.Set(-movement->Direction());
        fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &move, 0);
        turn.dir.Set(-movement->Direction());
        fn_71006f4b0c(self->owner->field_0x298, &turn, 0);
        movement->SetLastDirection(-movement->Direction());
        self->turn_pending = false;
        self->turned = true;
        return;
    }

    // The owner has to stand in the manager's current sub-area.
    bool inside = false;
    if (SubAreaManager()->current) {
        base::global::CRntVector<UnkRecB_b189*> found(0xf);
        UnkSubAreaManager_l6aeff0* manager = SubAreaManager();
        Vector3 position = PositionOf(self->owner);
        CVector2D position2d;
        fn_710007b430(&position2d, reinterpret_cast<const CVector3D*>(&position));
        if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &found, &position2d, 4, nullptr)) {
            for (UnkRecB_b189* area : found) {
                if (IsCurrent(area))
                    inside = true;
            }
        }
        found.Free();
    }
    if (inside) {
        Vector3 position = PositionOf(self->owner);
        if (!fn_71006af438(reinterpret_cast<UnkShakernautAI_l6a6eac*>(self), &position, &self->side) &&
            self->check_pending) {
            self->check_pending = false;
            self->turn_pending = self->side;
            if (!fn_71006af848(reinterpret_cast<UnkShakernautAI_b65a4*>(self)))
                return;
        } else if (fn_710117b348(static_cast<UnkAnimationComponent*>(self->owner->field_0x220),
                                 CCharClassIgnoreAttackTrack::refl_GetClass())) {
            if (self->turn_pending)
                self->check_pending = false;
            return;
        }
    } else {
        self->check_pending = false;
    }
    self->turn_pending = false;
}
