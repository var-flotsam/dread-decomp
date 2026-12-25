// CChozoCommanderKiStrikeAttack's unit (tools/tu_map.py): the attack's update. While charging it either goes on with
// the strike, once the target is in front of the commander or in its strike zone, or gives up and turns; otherwise
// it keeps the target on the grab bone or plays the closing action at the arena's edge. The distance left goes to the
// owner's effect sink.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/CChozoCommanderKiStrikeAttack.h"
#include "game/CChozoCommanderKiStrikeAttackLayout.h"
#include "game/CEnemyMovement.h"
#include "game/CMeleeComponent.h"
#include "game/UnkAIReach.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkEffectSink;
struct UnkKiCounter_l42f13c;

void fn_710042bb44(UnkKiCounter_l42f13c* self, f32 dt);  // The base's update.

// The name of the commander's strike zone.
extern base::global::CStrId g_unk_71726c7f78 __attribute__((visibility("hidden")));
// The directions to the right and to the left.
extern const CVector3D g_unk_71016494f8 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_7101649504 __attribute__((visibility("hidden")));

// The commander's AI component: the arena's left edge, its floor and its right edge.
struct UnkKiStrikeCommander_l43559c {
    u8 pad_0x0[0x15d1c];
    f32 area[3];  // 0x15d1c
};

// A point's projection on the plane.
struct UnkPlanePoint_l43559c : CVector2D {
    explicit UnkPlanePoint_l43559c(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

struct UnkPlaneBox_l43559c {
    CVector2D min;
    CVector2D max;

    bool Contains(const CVector2D& p) const {
        return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y;
    }
};

// The collision object the target must be in.
struct UnkKiStrikeZone_l43559c {
    void** vtable;
    u8 pad_0x8[0x40 - 0x8];
    UnkPlaneBox_l43559c box;  // 0x40
    u8 pad_0x50[0x60 - 0x50];
    bool stale;  // 0x60: the box needs a refresh
    u8 pad_0x61[0x158 - 0x61];
    void* shape;  // 0x158

    const UnkPlaneBox_l43559c& Bounds() {
        if (stale)
            reinterpret_cast<void (*)(UnkKiStrikeZone_l43559c*)>(vtable[0x98 / 8])(this);
        return box;
    }
};
static_assert(__builtin_offsetof(UnkKiStrikeZone_l43559c, shape) == 0x158, "layout");

// The turn query handed to the owner's navigation.
struct UnkKiStrikeTurn_l43559c {
    void** vtable;
    CVector3D dir;  // 0x8
    bool dir_set;   // 0x14
    u8 pad_0x15[7];
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkKiStrikeTurn_l43559c() {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = false;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
    }
    void SetDir(const CVector3D& d) {
        dir = d;
        dir_set = true;
    }
};

// A direction that may be unset: its value and flag.
struct UnkOptVec3Data_l43559c {
    Vector3 value;
    bool set;
};

// The optional wrapper; clearing it zeroes the value and the flag.
struct UnkOptVec3_l43559c : UnkOptVec3Data_l43559c {
    UnkOptVec3_l43559c() : UnkOptVec3Data_l43559c() {}
    void Clear() { new (this) UnkOptVec3_l43559c(); }
};

// The block handed to the effect sink (fn_71010c7e6c); the vtable tells the kinds apart.
struct UnkKiStrikeParams_l43559c {
    void** vtable;
    u32 field_0x8;
    bool field_0xc;
    f32 distance;       // 0x10
    bool distance_set;  // 0x14
    UnkOptVec3_l43559c field_0x18;
    UnkOptVec3_l43559c field_0x28;
    u32 kind;  // 0x38

    UnkKiStrikeParams_l43559c() {
        vtable = g_unk_7101a24b80 + 2;
        field_0xc = false;
        distance_set = false;
        kind = 0;
        field_0x18.Clear();
        field_0x28.Clear();
    }
    void SetDistance(f32 d) {
        distance = d;
        distance_set = true;
    }
};
static_assert(__builtin_offsetof(UnkKiStrikeParams_l43559c, kind) == 0x38, "layout");

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline const base::math::Matrix44& TransformOf(const UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// The same position as the type that copies itself word by word.
static inline Vector3 PositionCopy(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// The third column of the actor's matrix.
static inline CVector3D Forward(const UnkActor* actor) {
    const base::math::Matrix44& m = TransformOf(actor);
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

// The actor's strike zone, when it has one.
static inline UnkKiStrikeZone_l43559c* StrikeZone(const UnkActor* actor) {
    UnkCollisionContainer* collision = actor->field_0x2a0;
    return collision ? reinterpret_cast<UnkKiStrikeZone_l43559c*>(fn_71008640a4(collision, &g_unk_71726c7f78))
                     : nullptr;
}

// The direction from `from` to `to`, normalised.
static inline CVector3D Direction(const Vector3& to, const CVector3D& from) {
    CVector3D v{to.x - from.x, to.y - from.y, to.z - from.z};
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    return CVector3D{v.x * inv, v.y * inv, v.z * inv};
}

// The owner's AI component, when it is the commander's.
static inline UnkKiStrikeCommander_l43559c* Commander(UnkActor* owner) {
    auto* component = static_cast<ReflectedObject*>(owner->field_0x240);
    return reinterpret_cast<UnkKiStrikeCommander_l43559c*>(
        component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710044e708()) ? component : nullptr);
}

void fn_710043559c(CChozoCommanderKiStrikeAttack* self, f32 dt) {
    fn_710042bb44(reinterpret_cast<UnkKiCounter_l42f13c*>(self), dt);
    f32 distance = 3.4028235e38f;
    switch (self->phase) {
    case 0: {
        self->time += dt;
        UnkKiStrikeCommander_l43559c* commander = Commander(OwnerActor(self));
        bool strike = self->started;
        bool ready = strike || self->time > self->strike_char_class->fMaxTimeCharging;
        fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(commander), &distance);
        distance -= self->strike_char_class->fDistanceToEndCharge;
        if (!ready) {
            if (!(distance <= 10.0f))
                break;
            if (UnkActor* target = fn_7100d7c990(OwnerActor(self))) {
                Vector3 position;
                position = PositionCopy(target);
                if (position.y < commander->area[1] + 350.0f) {
                    UnkKiStrikeZone_l43559c* zone;
                    if (Dot(Direction(position, Position(OwnerActor(self))), Forward(OwnerActor(self))) > 0.7f ||
                        ((zone = StrikeZone(OwnerActor(self))) && zone->shape &&
                         zone->Bounds().Contains(UnkPlanePoint_l43559c(position))) ||
                        strike) {
                        auto* melee = static_cast<UnkMeleeComponent*>(target->field_0x2f8);
                        if (melee && fn_710092b604(melee) &&
                            Sign(TransformOf(target).m[2]) != Sign(TransformOf(OwnerActor(self)).m[2])) {
                            distance = 3.4028235e38f;
                            break;
                        }
                        strike = true;
                    }
                }
            }
        }
        if (strike) {
            fn_7100435da8(self);
        } else {
            self->phase = 5;
            void* animation = OwnerActor(self)->field_0x220;
            UnkActor* target = fn_7100d7c990(OwnerActor(self));
            CVector3D to_target = Position(target) - Position(OwnerActor(self));
            if (Dot(to_target, Forward(OwnerActor(self))) > 0.0f) {
                UnkSendAction(animation, 0x684b8aa7dbfd30da, 0xf4061ff25a2163d6, 0,
                              base::global::timeline::AllLayers().bits);
            } else {
                UnkSendAction(animation, 0x9167d6548c000956, 0xf4061ff25a2163d6, 0,
                              base::global::timeline::AllLayers().bits);
                UnkKiStrikeTurn_l43559c turn;
                turn.SetDir(to_target.x > 0.0f ? g_unk_71016494f8 : g_unk_7101649504);
                fn_71006f4b0c(OwnerActor(self)->field_0x298, &turn, 1);
            }
            UnkActor* owner = OwnerActor(self);
            CVector3D position = Position(owner);
            f32 step = self->strike_char_class->fDistanceToEndCharge * Sign(TransformOf(owner).m[2]);
            Vector3 end(position.x + step, position.y + 0.0f, position.z + 0.0f);
            owner->vf_0xd0(&end, true);
        }
        break;
    }
    case 1:
    case 2:
        fn_7100436004(self);
        break;
    case 4: {
        f32 margin = fn_7100977b90(fn_7100d7c990(OwnerActor(self))->field_0x1f8).radius * 0.5f + 5.0f;
        f32* area = Commander(OwnerActor(self))->area;
        f32 edge = *(TransformOf(OwnerActor(self)).m[2] > 0.0f ? &area[2] : area);
        if (__builtin_fabsf(edge - fn_7100d7c990(OwnerActor(self))->field_0x44) <= margin) {
            void* animation = fn_7100d7c990(OwnerActor(self))->field_0x220;
            UnkSendAction(animation, 0x65447d710ba06d77, 0xf4061ff25a2163d6, 0,
                          base::global::timeline::AllLayers().bits);
            self->phase = 3;
        }
        break;
    }
    }
    if (self->phase != 0)
        distance = 3.4028235e38f;
    if (void* sink = OwnerActor(self)->field_0x218) {
        UnkKiStrikeParams_l43559c params;
        params.SetDistance(distance);
        fn_71010c7e6c(static_cast<UnkEffectSink*>(sink), &params, 0);
    }
}
