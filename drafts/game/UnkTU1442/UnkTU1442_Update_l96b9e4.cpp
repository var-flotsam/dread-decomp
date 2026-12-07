// Unit 1442 of tools/tu_map.py: updates the movement state. It steps the body's transform, copies its
// translation and angles to the movement, follows the position and turn track and tells the owner's
// AI of the new position. Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/CForcedMovementAreaComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkTU362.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkUnit1442Turn;
struct UnkPathAI_ovb0146;
struct UnkIdKindKey;
struct UnkMovement3_ovb0048;
struct UnkState_l96b9e4;
struct UnkMovement_l96b9e4;

const base::reflection::CClass* fn_7100c308a8();  // CCharClassIgnoreInterpolationTurnTrack::refl_GetClass
const base::reflection::CClass* fn_7100bfc078();  // CCharClassAllowInterpolationTurnTrack::refl_GetClass

struct UnkBody_l96b9e4 {
    u32 field_0x0;
    Transform xform;  // 0x284
    base::math::CVector3D offset;   // 0x2e0
    base::math::CVector3D offset2;  // 0x2ec
    base::math::CVector3D field_0x2f8;
    u8 pad_0x304[0x34];
    Transform xform2;  // 0x338
};

struct UnkMovement_l96b9e4 {
    void** vtable;
    u8 pad_0x8[0x7c];
    base::math::CVector3D translation;  // 0x84
    base::math::CVector3D angle;        // 0x90
    u8 pad_0x9c[0x5d];
    u8 field_0xf9;
    u8 pad_0xfa[0x12];
    f32 field_0x10c[4];
    u8 pad_0x11c[0x164];
    UnkBody_l96b9e4 body;  // 0x280

    void SetTranslation(const base::math::CVector3D& t) { translation = t; }
    void SetAngle(const base::math::CVector3D& a) { angle = a; }
    bool IsTurning() { return reinterpret_cast<bool (*)(UnkMovement_l96b9e4*)>(vtable[0x170 / 8])(this); }
    void SetPosition(void* a, base::math::CVector3D* pos, void* b) {
        reinterpret_cast<void (*)(UnkMovement_l96b9e4*, void*, base::math::CVector3D*, void*)>(vtable[0x1f0 / 8])(this, a, pos, b);
    }
    void OnPositionChanged(base::math::CVector3D* pos) {
        reinterpret_cast<void (*)(UnkMovement_l96b9e4*, base::math::CVector3D*)>(vtable[0x208 / 8])(this, pos);
    }
    base::math::CVector3D GetPosition() { return reinterpret_cast<base::math::CVector3D (*)(UnkMovement_l96b9e4*)>(vtable[0x210 / 8])(this); }
    base::math::CVector3D TurnToward(base::math::CVector3D* from, f32 dt) {
        return reinterpret_cast<base::math::CVector3D (*)(UnkMovement_l96b9e4*, base::math::CVector3D*, f32)>(vtable[0x248 / 8])(this, from, dt);
    }
    UnkNavMeshHit GetHit() { return reinterpret_cast<UnkNavMeshHit (*)(UnkMovement_l96b9e4*)>(vtable[0x2d8 / 8])(this); }
    bool CanTurn() { return reinterpret_cast<bool (*)(UnkMovement_l96b9e4*)>(vtable[0x378 / 8])(this); }
    void FollowAngle(base::math::CVector3D* a, f32 dt) {
        reinterpret_cast<void (*)(UnkMovement_l96b9e4*, base::math::CVector3D*, f32)>(vtable[0x380 / 8])(this, a, dt);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l96b9e4, body) == 0x280, "UnkMovement_l96b9e4 layout");
static_assert(__builtin_offsetof(UnkMovement_l96b9e4, field_0x10c) == 0x10c, "UnkMovement_l96b9e4 layout");

struct UnkAI_l96b9e4 {
    void** vtable;
    u8 pad_0x8[0x68];
    u32 count;  // 0x70
    u8 pad_0x74[0x20];
    u8 field_0x94;

    bool vf_0x1b8() { return reinterpret_cast<bool (*)(UnkAI_l96b9e4*)>(vtable[0x1b8 / 8])(this); }
};

struct UnkSpeed_l96b9e4 {
    u8 pad_0x0[0x6c];
    u32 mode;    // 0x6c
    u8 pad_0x70[4];
    f32 speed;   // 0x74
};

struct UnkOwner_l96b9e4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x18c];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x10];
    UnkSpeed_l96b9e4* speed;  // 0x238
    UnkAI_l96b9e4* ai;        // 0x240
};
static_assert(__builtin_offsetof(UnkOwner_l96b9e4, animation) == 0x220, "UnkOwner_l96b9e4 layout");

struct UnkConfig_l96b9e4 {
    u8 pad_0x0[0x134];
    bool field_0x134;
    u8 pad_0x135[3];
    f32 field_0x138;
    u8 pad_0x13c[0x75];
    bool field_0x1b1;
};

struct UnkState_l96b9e4 {
    u8 pad_0x0[0x30];
    UnkOwner_l96b9e4* owner;        // 0x30
    UnkMovement_l96b9e4* movement;  // 0x38
    UnkConfig_l96b9e4* config;      // 0x40
    u8 pad_0x48[0x44];
    f32 field_0x8c[3];
    u8 pad_0x98[0x10];
    bool field_0xa8;
};
static_assert(__builtin_offsetof(UnkState_l96b9e4, field_0xa8) == 0xa8, "UnkState_l96b9e4 layout");

void fn_710096b720(UnkUnit1442Turn* self);
void fn_710096c038(UnkState_l96b9e4* self, UnkBody_l96b9e4* body);
void fn_71010cc6bc(UnkMovement_l96b9e4* movement, UnkBody_l96b9e4* body);
void fn_71010d1850(char* p0, f32 f0);
void fn_71010d1e88(UnkMovement3_ovb0048* self, void* a, void* b, f32 t, void* c, void* d, void* e);
void fn_71011104c0(UnkPathAI_ovb0146* self, UnkIdKindKey* key, f32* p);

inline bool Near_l96b9e4(f32 a, f32 b) {
    return a - 1e-5f <= b && a + 1e-5f >= b;
}

void fn_710096b9e4(UnkState_l96b9e4* self, f32 dt) {
    UnkAI_l96b9e4* guard = self->owner->ai;
    if (guard) {
        u32 count = guard->count;
        bool open = guard->field_0x94 == 0;
        if (count == ((count != 0) & open))
            return;
    }
    if (self->owner->animation && fn_7101179c3c(self->owner->animation, 0xf4061ff25a2163d6))
        return;

    UnkMovement_l96b9e4* movement = self->movement;
    UnkBody_l96b9e4* body = &movement->body;
    fn_7100978aa8(reinterpret_cast<UnkBody_l9e13b4*>(body), reinterpret_cast<UnkOwner_l9e13b4*>(self->owner), dt);
    self->movement->SetTranslation(body->xform.GetTranslation());
    self->movement->SetAngle(body->xform.GetAngle());

    base::math::CVector3D pos(0.0f, 0.0f, 0.0f);
    fn_71010d1e88(reinterpret_cast<UnkMovement3_ovb0048*>(self->movement), &body->xform2, &body->offset, dt,
                  &body->offset2, &body->field_0x2f8, &pos);
    fn_71010cc6bc(self->movement, body);
    fn_710096c038(self, body);

    {
        base::math::CVector3D current = self->movement->GetPosition();
        if (!(Near_l96b9e4(pos.x, current.x) && Near_l96b9e4(pos.y, current.y) &&
              Near_l96b9e4(pos.z, current.z))) {
            self->movement->OnPositionChanged(&pos);
            self->movement->SetPosition(nullptr, &pos, nullptr);
        }
    }
    fn_71010d1850(reinterpret_cast<char*>(self->movement), dt);

    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && fn_710117b348(animation, fn_7100d10148())) {
        for (int i = 0; i < 4; i++)
            self->movement->field_0x10c[i] = 0.0f;
        return;
    }

    fn_710096b720(reinterpret_cast<UnkUnit1442Turn*>(self));
    if (!self->movement->IsTurning() || self->movement->CanTurn()) {
        UnkAnimationComponent* turnAnimation = self->owner->animation;
        base::math::CVector3D angle = body->xform2.GetAngle();
        bool follow = !turnAnimation;
        if (turnAnimation && !fn_710117b348(turnAnimation, fn_7100c308a8())) {
            if (!fn_710117b348(turnAnimation, fn_7100d2b3a8()) || fn_710117b348(turnAnimation, fn_7100bfc078())) {
                if (!self->field_0xa8 && !fn_71007ea32c(self->owner)) {
                    UnkAI_l96b9e4* ai = self->owner->ai;
                    follow = ai && !ai->vf_0x1b8();
                }
            }
        }
        if (follow) {
            base::math::CVector3D from = self->owner->xform.GetAngle();
            angle = self->movement->TurnToward(&from, dt);
        }
        self->movement->FollowAngle(&angle, dt);
        body->xform2.SetAngle(angle);

        if (UnkSpeed_l96b9e4* speed = self->owner->speed) {
            if (fn_7101179870(reinterpret_cast<UnkStateSet_1441*>(self->owner->animation))) {
                speed->mode = 2;
            } else {
                speed->mode = 0;
                if (self->movement->field_0xf9 ||
                    fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self->movement))) {
                    speed->speed = self->config->field_0x134 ? self->config->field_0x138 : 3.0f;
                } else {
                    speed->speed = 6.0f;
                }
            }
        }
    } else if (!self->config->field_0x1b1 && !fn_71010cab0c(self->movement)) {
        base::math::CVector3D bodyAngle = body->xform.GetAngle();
        base::math::CVector3D turnAngle = body->xform2.GetAngle();
        body->xform2.SetAngle(base::math::CVector3D(turnAngle.x, bodyAngle.y, bodyAngle.z));
    }

    if (UnkAI_l96b9e4* ai = self->owner->ai) {
        UnkNavMeshHit hit = self->movement->GetHit();
        fn_71011104c0(reinterpret_cast<UnkPathAI_ovb0146*>(ai), reinterpret_cast<UnkIdKindKey*>(&hit), self->field_0x8c);
    }
}
