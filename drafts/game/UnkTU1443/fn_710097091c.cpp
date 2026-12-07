// Unit 1443 of tools/tu_map.py: updates a movement state. It steps the body, copies the body's
// translation and angles to the movement, follows the link and turns the second transform.
// Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CFrozenComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1440.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassAllowInterpolationTurnTrack.h"
#include "types.h"

struct UnkBody_l9e13b4;
struct UnkOwner_l9e13b4;
struct UnkMovement3_ovb0048;
struct UnkMoveBody_l9698f8;

struct UnkBody_l97091c {
    u32 field_0x0;
    Transform xform;  // 0x284
    base::math::CVector3D offset;   // 0x2e0
    base::math::CVector3D offset2;  // 0x2ec
    base::math::CVector3D field_0x2f8;
    u8 pad_0x304[0x34];
    Transform xform2;  // 0x338
};

struct UnkQuad_l97091c {
    f32 v[4];
};

struct UnkMovement_l97091c {
    void** vtable;
    u8 pad_0x8[0x50];
    base::math::CVector3D position;  // 0x58
    u8 pad_0x64[0x20];
    base::math::CVector3D translation;  // 0x84
    base::math::CVector3D angle;        // 0x90
    u8 pad_0x9c[0x70];
    UnkQuad_l97091c field_0x10c;
    u8 pad_0x11c[0xbc];
    u8 field_0x1d8[0x30];
    u8 field_0x208[0x78];
    UnkBody_l97091c body;  // 0x280
    u8 pad_after_body[0x478 - sizeof(UnkBody_l97091c)];
    u32 field_0x6f8;

    void SetTranslation(const base::math::CVector3D& t) { translation = t; }
    void SetAngle(const base::math::CVector3D& a) { angle = a; }
    bool IsTurning() { return reinterpret_cast<bool (*)(UnkMovement_l97091c*)>(vtable[0x170 / 8])(this); }
    bool IsDone() { return reinterpret_cast<bool (*)(UnkMovement_l97091c*)>(vtable[0x178 / 8])(this); }
    void ClearVelocity(f32 dt) {
        reinterpret_cast<void (*)(UnkMovement_l97091c*, f32)>(vtable[0x188 / 8])(this, dt);
    }
    void FollowTranslation(base::math::CVector3D* t) {
        reinterpret_cast<void (*)(UnkMovement_l97091c*, base::math::CVector3D*)>(vtable[0x190 / 8])(this, t);
    }
    void SetPosition(void* a, base::math::CVector3D* pos, void* b) {
        reinterpret_cast<void (*)(UnkMovement_l97091c*, void*, base::math::CVector3D*, void*)>(vtable[0x1f0 / 8])(this, a, pos, b);
    }
    void OnPositionChanged(base::math::CVector3D* pos) {
        reinterpret_cast<void (*)(UnkMovement_l97091c*, base::math::CVector3D*)>(vtable[0x208 / 8])(this, pos);
    }
    void Advance(f32 dt, void* body) {
        reinterpret_cast<void (*)(UnkMovement_l97091c*, f32, void*)>(vtable[0x2f8 / 8])(this, dt, body);
    }
    bool CanMove(bool flag) { return reinterpret_cast<bool (*)(UnkMovement_l97091c*, bool)>(vtable[0x340 / 8])(this, flag); }
    bool CanTurn() { return reinterpret_cast<bool (*)(UnkMovement_l97091c*)>(vtable[0x378 / 8])(this); }
    void FollowAngle(base::math::CVector3D* angle, f32 dt) {
        reinterpret_cast<void (*)(UnkMovement_l97091c*, base::math::CVector3D*, f32)>(vtable[0x380 / 8])(this, angle, dt);
    }
    bool Constrain(base::math::CVector3D* from, base::math::CVector3D* prev, base::math::CVector3D* next) {
        return reinterpret_cast<bool (*)(UnkMovement_l97091c*, base::math::CVector3D*, base::math::CVector3D*, base::math::CVector3D*)>(vtable[0x390 / 8])(
            this, from, prev, next);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l97091c, body) == 0x280, "UnkMovement_l97091c layout");
static_assert(__builtin_offsetof(UnkMovement_l97091c, field_0x10c) == 0x10c, "UnkMovement_l97091c layout");
static_assert(__builtin_offsetof(UnkMovement_l97091c, body.xform2) == 0x338, "UnkBody_l97091c layout");

struct UnkActor_l97091c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x13c];
    f32 field_0x144;
};

struct UnkOwner_l97091c;

// The component holding the object whose vtable keys the animation lookup.
struct UnkAI_l97091c : base::reflection::ReflectedObject {
    void** GetKeyObject(UnkOwner_l97091c* owner) {
        return reinterpret_cast<void** (*)(UnkAI_l97091c*, UnkOwner_l97091c*)>((*reinterpret_cast<void***>(this))[0x60 / 8])(this, owner);
    }
};

struct UnkAIHolder_l97091c {
    u8 pad_0x0[0x10];
    UnkAI_l97091c* ai;  // 0x10
};

struct UnkOwner_l97091c {
    u8 pad_0x0[0x28];
    UnkActor_l97091c* actor;  // 0x28
    u8 pad_0x30[0x1f0];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkAIHolder_l97091c* aiHolder;  // 0x240
    u8 pad_0x248[0x80];
    void* frozen;  // 0x2c8
};

struct UnkConfig_l97091c {
    u8 pad_0x0[0x1c8];
    bool field_0x1c8;
};

struct UnkState_l97091c {
    u8 pad_0x0[0x30];
    UnkOwner_l97091c* owner;        // 0x30
    UnkMovement_l97091c* movement;  // 0x38
    UnkConfig_l97091c* config;      // 0x40
};

void fn_7100978c24(UnkMoveBody_l9698f8*, void*, void*, f32);
void fn_71010d1e88(UnkMovement3_ovb0048* self, void* a, void* b, f32 t, void* c, void* d, void* e);
void fn_71010d1850(UnkMovement_l97091c* self, f32 dt);
void fn_71010cc6bc(UnkMovement_l97091c* self, UnkBody_l97091c* body);
void fn_71010cc940(char* p0);
bool fn_71010ca5d8(UnkMovement_l97091c* self);
void fn_7100970f2c(UnkState_l97091c* self, UnkBody_l97091c* body, base::math::CVector3D* pos);

inline bool Near_l97091c(f32 a, f32 b) {
    return a - 1e-5f <= b && a + 1e-5f >= b;
}

void fn_710097091c(UnkState_l97091c* self, f32 dt) {
    fn_7100969148(reinterpret_cast<UnkUnit1444_ovb0177*>(self));
    UnkBody_l97091c* body = &self->movement->body;
    fn_7100978aa8(reinterpret_cast<UnkBody_l9e13b4*>(body), reinterpret_cast<UnkOwner_l9e13b4*>(self->owner), dt);
    self->movement->SetTranslation(body->xform.GetTranslation());
    self->movement->SetAngle(body->xform.GetAngle());

    void* frozen = self->owner->frozen;
    if (!(frozen && fn_71007f9f20(frozen))) {
        base::math::CVector3D pos(0.0f, 0.0f, 0.0f);
        fn_71010d1e88(reinterpret_cast<UnkMovement3_ovb0048*>(self->movement), &body->xform2, &body->offset, dt,
                      &body->offset2, &body->field_0x2f8, &pos);
        fn_71010cc6bc(self->movement, body);
        fn_7100970f2c(self, body, &pos);
        UnkMovement_l97091c* m = self->movement;
        if (!(Near_l97091c(pos.x, m->position.x) && Near_l97091c(pos.y, m->position.y) &&
              Near_l97091c(pos.z, m->position.z))) {
            m->OnPositionChanged(&pos);
            self->movement->SetPosition(nullptr, &pos, nullptr);
        }
    }
    fn_71010d1850(self->movement, dt);

    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && fn_710117b348(animation, fn_7100d10148())) {
        self->movement->field_0x10c = UnkQuad_l97091c();
        return;
    }
    self->movement->ClearVelocity(dt);

    f32 reach;
    if (self->config->field_0x1c8) {
        UnkActor_l97091c* actor = self->owner->actor;
        UnkActor_l97091c* character = fn_710009d50c(actor->refl_GetDynamicClass(), fn_71011abbd4()) ? actor : nullptr;
        reach = character->field_0x144;
    } else {
        reach = -1.0f;
    }
    fn_71010cc940(reinterpret_cast<char*>(self->movement));
    fn_7100978c24(reinterpret_cast<UnkMoveBody_l9698f8*>(body), self->movement->field_0x1d8,
                  self->movement->field_0x208, reach);

    UnkOwner_l97091c* owner = self->owner;
    animation = owner->animation;
    frozen = owner->frozen;
    UnkAI_l97091c* holder = owner->aiHolder->ai;
    UnkAI_l97091c* ai = fn_710009d50c(holder->refl_GetDynamicClass(), fn_7100408b2c()) ? holder : nullptr;
    void** keyObject = ai->GetKeyObject(self->owner);
    bool blocked;
    if (fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation), (*reinterpret_cast<void***>(keyObject))[0x30 / 8],
                      nullptr))
        blocked = fn_710117b348(animation, CCharClassAllowInterpolationTurnTrack::refl_GetClass());
    else
        blocked = true;
    if (frozen && blocked)
        blocked = !fn_71007f9f20(frozen);

    if (fn_71010ca5d8(self->movement)) {
        bool canMove = self->movement->CanMove(false);
        if (!blocked && canMove) {
            base::math::CVector3D angle = body->xform.GetAngle();
            body->xform2.SetAngle(angle);
        }
    }
    if (!self->movement->IsDone())
        self->movement->Advance(dt, body);

    {
        base::math::CVector3D next = body->xform2.GetTranslation();
        base::math::CVector3D prev = next;
        base::math::CVector3D from = body->xform.GetTranslation();
        bool ok = self->movement->Constrain(&from, &prev, &next);
        body->xform2.SetTranslation(next);
        if (!ok) {
            self->movement->field_0x6f8 = 6;
        }
        base::math::CVector3D translation = body->xform2.GetTranslation();
        self->movement->FollowTranslation(&translation);
        body->xform2.SetTranslation(translation);
    }
    if (self->movement->IsTurning() && !self->movement->CanTurn())
        return;
    if (frozen && fn_71007f9f20(frozen))
        return;
    base::math::CVector3D turn = body->xform2.GetAngle();
    self->movement->FollowAngle(&turn, dt);
    body->xform2.SetAngle(turn);
}
