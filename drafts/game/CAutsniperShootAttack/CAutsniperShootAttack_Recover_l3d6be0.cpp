// CAutsniperShootAttack's unit (576): turns the aim angle back to pi/2 at a speed the movement mode picks,
// publishes it to the character class's properties, and releases the attack once back. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
// Not game/CAutsniperShootAttack.h: its fn_71003d5450 lacks noescape, without which the last call is no tail call.
#include "game/CEnemyMovement.h"
#include "game/PropertyBag.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSelf_71003d5a14;
struct UnkVec3_71003d5a14;
void fn_71003d5450(UnkSelf_71003d5a14* self, const UnkVec3_71003d5a14* v __attribute__((noescape)), u32 a2);
struct UnkAutsniperSend_b58;
void fn_71003d3cf8(UnkAutsniperSend_b58* self);  // Enters state 1.
extern char g_unk_71726bf850[] __attribute__((visibility("hidden")));

__attribute__((visibility("hidden"))) extern char g_unk_71726bf820[];
char* fn_71003db12c(char* p0);
struct UnkAutsniperTimeline_b60a2;
void fn_71003d6f20(UnkAutsniperTimeline_b60a2* self);

struct UnkAutsniperOwner_l3d6be0 {
    u8 pad_0x0[0x1f0];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* charClass;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240, a CAutsniperAIComponent
};
static_assert(__builtin_offsetof(UnkAutsniperOwner_l3d6be0, ai) == 0x240, "layout");

struct UnkAutsniperParams_l3d6be0 {
    u8 pad_0x0[0xf8];
    f32 recoverTime;  // 0xf8
};

struct UnkAutsniperVec3_l3d6be0 {
    u32 x, y, z;
};

struct UnkAutsniperShootAttack_l3d6be0 {
    void** vtable;
    UnkAutsniperOwner_l3d6be0* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkAutsniperParams_l3d6be0* params;  // 0x28
    u8 pad_0x30[0x20];
    u32 state;  // 0x50
    u32 mode;   // 0x54
    u8 field_0x58[0x24];
    UnkAutsniperVec3_l3d6be0 target;  // 0x7c
    u8 pad_0x88[0x10];
    f32 timer;  // 0x98
    u8 pad_0x9c[0x10];
    f32 angle;  // 0xac

    void EnterState1() {
        if (state != 1) {
            state = 1;
            fn_71003d3cf8(reinterpret_cast<UnkAutsniperSend_b58*>(this));
        }
    }
};
static_assert(__builtin_offsetof(UnkAutsniperShootAttack_l3d6be0, angle) == 0xac, "layout");

static inline bool CallVf448_l3d6be0(ReflectedObject* ai, void* out) {
    using Fn = bool (*)(ReflectedObject*, u32, const base::math::CVector2D*, const base::math::CVector2D*, u32, u32,
                        void*, void*);
    return (*reinterpret_cast<Fn**>(ai))[0x448 / 8](ai, 1, &g_unk_7101647780, &g_unk_7101647780, 3, 7, nullptr, out);
}

// Steps the angle towards the target and stops on it; true once it is there.
static inline bool TurnTowards_l3d6be0(f32& angle, f32 target, f32 speed, f32 dt) {
    if (angle > target) {
        angle -= speed * dt;
        if (angle < target) {
            angle = target;
            return true;
        }
    } else if (angle < target) {
        angle = angle + speed * dt;
        if (angle > target) {
            angle = target;
            return true;
        }
    }
    return angle == target;
}

void fn_71003d6be0(UnkAutsniperShootAttack_l3d6be0* self, f32 dt) {
    const f32 kRest = 1.57079633f;

    bool clear = CallVf448_l3d6be0(self->owner->ai, self->field_0x58);
    if (!fn_7100df5740(g_unk_7101d47310) && clear)
        self->EnterState1();

    UnkAnimationComponent* charClass = self->owner->charClass;
    if (charClass && fn_710117b348(charClass, fn_7100d2b3a8()))
        return;

    self->timer += dt;
    f32 speed = 3.14159265f;
    ReflectedObject* movement = self->owner->movement;
    if (movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()))
        speed = fn_71010cc3a4(movement) == 4 ? 6.28318531f : 3.14159265f;

    bool done = TurnTowards_l3d6be0(self->angle, kRest, speed, dt);
    if (!done && self->timer >= self->params->recoverTime) {
        done = true;
        self->timer = 0.0f;
        self->angle = kRest;
    }

    const base::global::CStrId* ids = reinterpret_cast<const base::global::CStrId*>(g_unk_71726bf820);
    fn_710033187c(reinterpret_cast<PropertyBag*>(self->owner->charClass->field_0x80), ids[0], self->angle);
    fn_710033187c(reinterpret_cast<PropertyBag*>(self->owner->charClass->field_0x80), ids[1], self->angle);
    if (!done)
        return;

    ReflectedObject* ai = self->owner->ai;
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003da2e0())) {
        fn_71003d6f20(reinterpret_cast<UnkAutsniperTimeline_b60a2*>(self));
        if (!(self->state - 4 < 3)) {
            u32 mode = self->mode;
            if (mode != 0) {
                self->mode = 0;
                if (mode == 2) {
                    fn_710117abfc(self->owner->charClass, false, g_unk_71726bf850, 0xf4061ff25a2163d6ull);
                } else {
                    UnkAutsniperVec3_l3d6be0 released;
                    released.x = self->target.x;
                    released.y = self->target.y;
                    released.z = self->target.z;
                    fn_71003d5450(reinterpret_cast<UnkSelf_71003d5a14*>(self),
                                  reinterpret_cast<const UnkVec3_71003d5a14*>(&released), 0);
                }
            }
        }
        fn_71003db12c(reinterpret_cast<char*>(ai));
        return;
    }
    self->EnterState1();
}
