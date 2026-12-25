// CDredhedDiveAttack's unit (tools/tu_map.py unit 772): enters a state of the dive. Each state sends the owner the
// action it plays, chosen by whether the owner faces its target and by how far the ground is, or goes on to another
// state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkShakernautId.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "types.h"

const base::reflection::CClass* fn_71004e7354();  // CDredhedAIComponent::refl_GetClass

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkDredhedDiveAttackStart;
struct UnkDredhedDiveAttack_l4e5d74;
struct UnkDredhedDiveAttack_l4e4a38;
struct UnkDredhedSend_b57;
struct UnkDredhedAI_b61a2;

void fn_71004e4a38(UnkDredhedDiveAttackStart* self, u32 value);
struct UnkDredhedDive_l4e5448;
bool fn_71004e58d4(UnkDredhedDive_l4e5448* self);
void fn_71004e5c60(UnkDredhedSend_b57* self, u64 hash, const u32* value);
bool fn_71004e5d74(UnkDredhedDiveAttack_l4e5d74* self);
void fn_71004e7660(UnkDredhedAI_b61a2* self, bool on);

extern CStrId g_unk_71726da328 __attribute__((visibility("hidden")));  // the collider's name
extern CStrId g_unk_71726da330 __attribute__((visibility("hidden")));  // the animation property's name

// The collider the attack switches.
struct UnkDiveCollider_l4e4a38 {
    void** vtable;

    void vf_0x60(u32 flags) {
        reinterpret_cast<void (*)(UnkDiveCollider_l4e4a38*, u32)>(vtable[0x60 / 8])(this, flags);
    }
};

struct UnkDiveAnimation_l4e4a38 {
    u8 pad_0x0[0x80];
    u8 properties[8];  // 0x80
};

struct UnkDiveCharClass_l4e4a38 {
    u8 pad_0x0[0x600];
    s32 kind;  // 0x600
};

struct UnkDiveAI_l4e4a38 {
    u8 pad_0x0[0x3f];
    bool field_0x3f;
    u8 pad_0x40[0x121e - 0x40];
    bool field_0x121e;
    u8 pad_0x121f[0x1610 - 0x121f];
    ReflectedObject* char_class;  // 0x1610
};

struct UnkDiveTargetState_l4e4a38 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkDiveActor_l4e4a38 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    UnkDiveTargetState_l4e4a38* field_0x1f0;
    u8 pad_0x1f8[0x210 - 0x1f8];
    void* field_0x210;
    u8 pad_0x218[0x220 - 0x218];
    UnkDiveAnimation_l4e4a38* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkDiveAI_l4e4a38* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* field_0x298;
    UnkCollisionContainer* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkDiveActor_l4e4a38, collision) == 0x2a0, "layout");

// The value an action is sent with, passed by value.
struct UnkDiveMode_l4e4a38 {
    u32 value;
    u32 unk_0x4;

    UnkDiveMode_l4e4a38(u32 v) : value(v) {}
    UnkDiveMode_l4e4a38(const UnkDiveMode_l4e4a38& o) : value(o.value) {}
};

// A direction that may be unset: three floats and a flag, cleared as 13 bytes.
struct UnkDiveOptDir_l4e4a38 {
    Vector3 value;
    bool set;
};

// The kind-5 parameter block (game_s2/UnkParams.h) with its direction.
struct UnkDiveParams_l4e4a38 {
    void** vtable;
    UnkDiveOptDir_l4e4a38 dir;  // 0x8
    u32 field_0x18;
    bool field_0x1c;
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;  // 0x34
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;

    UnkDiveParams_l4e4a38() {
        field_0x30 = false;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
        field_0x18 = 0;
        field_0x1c = true;
    }

    void SetDirection(const Vector3& direction) {
        dir.value = direction;
        dir.set = true;
    }
};
static_assert(__builtin_offsetof(UnkDiveParams_l4e4a38, field_0x3d) == 0x3d, "layout");

static inline f32 Sign(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

static inline f32 OppositeSign(f32 x) {
    return (f32)((x < 0.0f) - (x > 0.0f));
}

static inline bool IsNearSide(f32 facing, f32 side) {
    return side - 0.1f <= facing && side + 0.1f >= facing;
}

static inline bool IsBetween(f32 v, f32 lo, f32 hi) {
    return hi >= v && lo <= v;
}

// Whether the object is of the class `Type` answers.
template <const CClass* (*Type)()>
static inline bool Is_l4e4a38(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), Type());
}

struct UnkDredhedDiveAttack_l4e4a38 {
    void** vtable;
    UnkDiveActor_l4e4a38* owner;  // 0x8
    u8 pad_0x10[0x20];
    u32 state;            // 0x30
    bool enabled;         // 0x34
    bool turned;          // 0x35
    u8 pad_0x36[6];
    u32 field_0x3c;
    bool field_0x40;
    f32 field_0x44;
    u32 field_0x48;
    u8 pad_0x4c[4];
    bool field_0x50;
    f32 ground_distance;  // 0x54
    bool field_0x58;

    u32 State() const { return state; }
    void StoreState(u32 next) { state = next; }

    void SetState(u32 next) { fn_71004e4a38(reinterpret_cast<UnkDredhedDiveAttackStart*>(this), next); }

    void Send(u64 hash, UnkDiveMode_l4e4a38 mode) {
        fn_71004e5c60(reinterpret_cast<UnkDredhedSend_b57*>(this), hash, &mode.value);
    }

    UnkDiveActor_l4e4a38* Target() {
        return reinterpret_cast<UnkDiveActor_l4e4a38*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(owner)));
    }

    // Whether the owner faces the side its target is on.
    bool IsFacingTarget() {
        f32 facing = fn_710002614c(&owner->transform).m[2];
        f32 side = Sign(Target()->transform.m[3] - owner->transform.m[3]);
        return IsBetween(Sign(facing), side - 0.1f, side + 0.1f);
    }

    static void SetColliderFlags(UnkCollisionContainer* collision, u32 flags) {
        reinterpret_cast<UnkDiveCollider_l4e4a38*>(fn_7100864194(collision, &g_unk_71726da328))->vf_0x60(flags);
    }

    // Switches the owner's animation flag and its collider.
    static void Enable(UnkDiveActor_l4e4a38* actor, bool on) {
        UnkShakernautCtrl_b53* animation = reinterpret_cast<UnkShakernautCtrl_b53*>(actor->animation);
        UnkCollisionContainer* collision = actor->collision;
        UnkShakernautId_b53 raised;
        UnkShakernautId_b53 lowered;
        if (on) {
            raised.value = 0x200;
            fn_7101178564(animation, &raised, true, false);
            SetColliderFlags(collision, 0);
        } else {
            lowered.value = 0x200;
            fn_71011785a8(animation, &lowered, true, false);
            SetColliderFlags(collision, 0x100000);
        }
    }
};
static_assert(__builtin_offsetof(UnkDredhedDiveAttack_l4e4a38, field_0x58) == 0x58, "layout");

void fn_71004e4a38(UnkDredhedDiveAttackStart* attack, u32 state) {
    UnkDredhedDiveAttack_l4e4a38* self = reinterpret_cast<UnkDredhedDiveAttack_l4e4a38*>(attack);
    self->StoreState(state);
    UnkDiveActor_l4e4a38* owner = self->owner;
    switch (self->State()) {
    case 0: {
        UnkDiveAI_l4e4a38* ai = owner->ai;
        self->turned = false;
        if (ai->field_0x121e && owner->ai->field_0x3f) {
            if (self->IsFacingTarget()) {
                self->SetState(1);
            } else {
                self->Send(0x0c2b658779670071, 2);
                f32 away = OppositeSign(fn_710002614c(&self->owner->transform).m[2]);
                void* navigation = self->owner->field_0x298;
                UnkDiveParams_l4e4a38 params;
                params.SetDirection(Vector3(away, 0.0f, 0.0f));
                fn_71006f4b0c(navigation, &params, 1);
            }
        } else {
            self->SetState(8);
        }
        break;
    }
    case 1:
        if (self->IsFacingTarget()) {
            if (self->owner->ai && !self->owner->ai->field_0x121e)
                self->SetState(8);
            else if (fn_71004e58d4(reinterpret_cast<UnkDredhedDive_l4e5448*>(self)))
                self->Send(0x9b521e61997abed2, 0);
            else
                self->SetState(2);
        } else {
            self->SetState(0);
        }
        break;
    case 2:
        self->Send(0xf3b302494c5be093, 0);
        break;
    case 3: {
        UnkDiveAnimation_l4e4a38* animation = owner->animation;
        f32 offset = self->Target()->transform.m[3] - self->owner->transform.m[3];
        f32 facing = fn_710002614c(&self->owner->transform).m[2];
        f32 side = Sign(offset);
        if (!IsNearSide(Sign(facing), side)) {
            self->SetState(0);
        } else {
            self->field_0x48 = 0;
            self->field_0x40 = true;
            self->field_0x50 = false;
            UnkDiveActor_l4e4a38* target = self->Target();
            void* object = target->field_0x210;
            bool blocked = target->field_0x1f0->field_0xf9;
            bool enabled = (object != nullptr) & !blocked;
            self->enabled = enabled;
            self->field_0x44 = enabled ? 0.0f : 1.0f;
            UnkShakernautCtrl_b53* control = reinterpret_cast<UnkShakernautCtrl_b53*>(self->owner->animation);
            UnkCollisionContainer* collision = self->owner->collision;
            if (object == nullptr || blocked) {
                UnkShakernautId_b53 id;
                id.value = 0x200;
                fn_71011785a8(control, &id, true, false);
                self->SetColliderFlags(collision, 0x100000);
            } else {
                UnkShakernautId_b53 id;
                id.value = 0x200;
                fn_7101178564(control, &id, true, false);
                self->SetColliderFlags(collision, 0);
            }
            self->Send(0x884c8e254ba39908, 0);
            fn_710033187c(reinterpret_cast<PropertyBag*>(animation->properties), g_unk_71726da330, self->field_0x44);
        }
        break;
    }
    case 4:
        self->field_0x40 = false;
        self->enabled = self->field_0x3c == 1;
        UnkDredhedDiveAttack_l4e4a38::Enable(owner, self->enabled);
        break;
    case 5:
        self->Send(0x317068fdf2cccc9d, 0);
        break;
    case 6:
        fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(owner->ai), &self->ground_distance);
        if (self->ground_distance > 300.0f)
            self->Send(0x80486e0c85027bfd, 0);
        else
            self->Send(0x3449ef4cb8152ea6, 0);
        break;
    case 7: {
        ReflectedObject* char_class = owner->ai->char_class;
        if (Is_l4e4a38<fn_71004e6770>(char_class) &&
            reinterpret_cast<UnkDiveCharClass_l4e4a38*>(char_class)->kind == 1) {
            if (!self->field_0x58) {
                if (self->turned) {
                    self->turned = false;
                    if (self->ground_distance < 400.0f)
                        self->Send(0xb01517204d0d4246, 0);
                    else if (self->ground_distance < 800.0f)
                        self->Send(0x1ef0f8cbe2c3eaf3, 0);
                    else if (!self->IsFacingTarget())
                        self->Send(0x0277c95e4bfb8114, 0);
                    else
                        self->Send(0x47407ad2b19728ee, 0);
                } else {
                    if (self->ground_distance < 300.0f)
                        self->Send(0xbf3deccd7bcc365e, 0);
                    else if (self->ground_distance < 500.0f)
                        self->Send(0xec5833b71273a208, 0);
                    else
                        self->SetState(5);
                }
            } else {
                self->field_0x58 = false;
                if (fn_71004e5d74(reinterpret_cast<UnkDredhedDiveAttack_l4e5d74*>(self)))
                    self->Send(0x0277c95e4bfb8114, 0);
                else
                    self->Send(0x7153a28eb176ac96, 0);
            }
        } else if (self->turned && self->IsFacingTarget()) {
            self->turned = false;
            if (self->ground_distance < 300.0f)
                self->Send(0xb01517204d0d4246, 0);
            else if (self->ground_distance < 500.0f)
                self->Send(0x1ef0f8cbe2c3eaf3, 0);
            else
                self->Send(0x47407ad2b19728ee, 0);
        } else {
            if (self->ground_distance < 300.0f)
                self->Send(0xbf3deccd7bcc365e, 0);
            else if (self->ground_distance < 500.0f)
                self->Send(0xec5833b71273a208, 0);
            else
                self->Send(0x47407ad2b19728ee, 0);
        }
        break;
    }
    case 8: {
        ReflectedObject* ai = reinterpret_cast<ReflectedObject*>(owner->ai);
        if (Is_l4e4a38<fn_71004e7354>(ai))
            fn_71004e7660(reinterpret_cast<UnkDredhedAI_b61a2*>(ai), false);
        self->Send(0xe2ea001660c8ac66, 2);
        break;
    }
    }
}
