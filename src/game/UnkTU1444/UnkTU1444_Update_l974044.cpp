// Unit 1444 of tools/tu_map.py: updates the movement state. It steps the body's transform, copies
// its translation and angles to the movement, moves along the smart link and follows the result
// with the movement's position, turn and second transform. Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CFrozenComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassIgnoreSmartLinkMovementTrack.h"
#include "types.h"

struct UnkBody_l9e13b4;
struct UnkOwner_l9e13b4;
struct UnkMovement3_ovb0048;
struct UnkMoveBody_l9698f8;

// The body the state moves: a transform, the link's offsets and the second transform.
struct UnkBody_l974044 {
    u32 field_0x0;
    Transform xform;     // 0x284
    base::math::CVector3D offset;    // 0x2e0
    base::math::CVector3D offset2;   // 0x2ec
    base::math::CVector3D field_0x2f8;
    u8 pad_0x304[0x34];
    Transform xform2;    // 0x338
};

struct UnkMovement_l974044 {
    void** vtable;
    u8 pad_0x8[0x50];
    base::math::CVector3D position;  // 0x58
    u8 pad_0x64[0x20];
    base::math::CVector3D translation;  // 0x84
    base::math::CVector3D angle;        // 0x90
    u8 pad_0x9c[0x13c];
    u8 field_0x1d8[0x30];
    u8 field_0x208[0x78];
    UnkBody_l974044 body;  // 0x280

    void SetTranslation(const base::math::CVector3D& t) { translation = t; }
    void SetAngle(const base::math::CVector3D& a) { angle = a; }
    bool IsTurning() { return reinterpret_cast<bool (*)(UnkMovement_l974044*)>(vtable[0x170 / 8])(this); }
    void FollowTranslation(base::math::CVector3D* t) {
        reinterpret_cast<void (*)(UnkMovement_l974044*, base::math::CVector3D*)>(vtable[0x190 / 8])(this, t);
    }
    void SetPosition(void* a, base::math::CVector3D* pos, void* b) {
        reinterpret_cast<void (*)(UnkMovement_l974044*, void*, base::math::CVector3D*, void*)>(vtable[0x1f0 / 8])(this, a, pos, b);
    }
    void OnPositionChanged(base::math::CVector3D* pos) {
        reinterpret_cast<void (*)(UnkMovement_l974044*, base::math::CVector3D*)>(vtable[0x208 / 8])(this, pos);
    }
    bool CanTurn() { return reinterpret_cast<bool (*)(UnkMovement_l974044*)>(vtable[0x378 / 8])(this); }
    void FollowAngle(base::math::CVector3D* angle, f32 dt) {
        reinterpret_cast<void (*)(UnkMovement_l974044*, base::math::CVector3D*, f32)>(vtable[0x380 / 8])(this, angle, dt);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l974044, body) == 0x280, "UnkMovement_l974044 layout");
static_assert(__builtin_offsetof(UnkMovement_l974044, body.xform2) == 0x338, "UnkBody_l974044 layout");

struct UnkActor_l974044 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x13c];
    f32 field_0x144;
};

struct UnkOwner_l974044 {
    u8 pad_0x0[0x28];
    UnkActor_l974044* actor;  // 0x28
    u8 pad_0x30[0x1f0];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0xa0];
    void* frozen;  // 0x2c8
};

struct UnkConfig_l974044 {
    u8 pad_0x0[0x1c8];
    bool field_0x1c8;
};

// The stored object's working copy (fn_71002b57bc builds it, fn_71002b6094 destroys it).
struct UnkPayload_l974044 {
    u8 pad_0x0[2];
    s16 field_0x2;
    u8 pad_0x4[0x1a];
    s16 field_0x1e;
    u8 pad_0x20[0xe0];

    UnkPayload_l974044() { fn_71002b57bc(Object()); }
    ~UnkPayload_l974044() { fn_71002b6094(Object()); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
};

struct UnkState_l974044 {
    u8 pad_0x0[0x30];
    UnkOwner_l974044* owner;           // 0x30
    UnkMovement_l974044* movement;     // 0x38
    UnkConfig_l974044* config;         // 0x40
    u8 pad_0x48[0x88];
    UnkObject_0x100 stored;            // 0xd0
    bool hasStored;                    // 0x1d0
    u8 pad_0x1d1[7];
    base::math::CVector3D delta;                    // 0x1d8
    u8 pad_0x1e4[0x19];
    bool field_0x1fd;
};
static_assert(__builtin_offsetof(UnkState_l974044, field_0x1fd) == 0x1fd, "UnkState_l974044 layout");

void fn_7100978c24(UnkMoveBody_l9698f8*, void*, void*, f32);
void fn_71010d1e88(UnkMovement3_ovb0048* self, void* a, void* b, f32 t, void* c, void* d, void* e);
void fn_71010cc940(char* p0);

inline bool Near_l974044(f32 a, f32 b) {
    return a - 1e-5f <= b && a + 1e-5f >= b;
}

inline bool IsTurnTrack_l974044(UnkAnimationComponent* animation) {
    return animation && fn_710117b348(animation, fn_7100d2b3a8());
}

void fn_7100974044(UnkState_l974044* self, f32 dt) {
    if (self->owner->animation && fn_7101179c3c(self->owner->animation, 0xf4061ff25a2163d6))
        return;
    if (self->owner->frozen && fn_71007f9f20(self->owner->frozen))
        return;

    UnkBody_l974044* body = &self->movement->body;
    fn_7100978aa8(reinterpret_cast<UnkBody_l9e13b4*>(body), reinterpret_cast<UnkOwner_l9e13b4*>(self->owner), dt);
    self->movement->SetTranslation(body->xform.GetTranslation());
    self->movement->SetAngle(body->xform.GetAngle());

    UnkPayload_l974044 payload;
    if (self->hasStored)
        fn_71002b5c90(payload.Object(), &self->stored);
    if (payload.field_0x2 == -1 || payload.field_0x1e == -1)
        return;

    base::math::CVector3D pos(0.0f, 0.0f, 0.0f);
    fn_71010d1e88(reinterpret_cast<UnkMovement3_ovb0048*>(self->movement), &body->xform2, &body->offset, dt,
                  &body->offset2, &body->field_0x2f8, &pos);

    UnkTrackQuery query;
    query.cls = CCharClassIgnoreSmartLinkMovementTrack::refl_GetClass();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(self->owner->animation, &query);
    UnkAnimationComponent* animation = self->owner->animation;
    if (query.result || IsTurnTrack_l974044(animation) || self->field_0x1fd) {
        body->offset = base::math::CVector3D(0.0f, 0.0f, 0.0f);
        body->offset2 = base::math::CVector3D(0.0f, 0.0f, 0.0f);
    } else {
        body->offset.x = self->delta.x + body->offset.x;
        body->offset.y = self->delta.y + body->offset.y;
        body->offset.z = self->delta.z + body->offset.z;
        body->offset2.x = self->delta.x + body->offset2.x;
        body->offset2.y = self->delta.y + body->offset2.y;
        body->offset2.z = self->delta.z + body->offset2.z;
        self->delta = base::math::CVector3D(0.0f, 0.0f, 0.0f);
    }

    UnkMovement_l974044* movement = self->movement;
    if (!(Near_l974044(pos.x, movement->position.x) && Near_l974044(pos.y, movement->position.y) &&
          Near_l974044(pos.z, movement->position.z))) {
        movement->OnPositionChanged(&pos);
        self->movement->SetPosition(nullptr, &pos, nullptr);
    }

    f32 reach;
    if (self->config->field_0x1c8) {
        UnkActor_l974044* actor = self->owner->actor;
        UnkActor_l974044* character =
            fn_710009d50c(actor->refl_GetDynamicClass(), fn_71011abbd4()) ? actor : nullptr;
        reach = character->field_0x144;
    } else {
        reach = -1.0f;
    }
    fn_71010cc940(reinterpret_cast<char*>(self->movement));
    fn_7100978c24(reinterpret_cast<UnkMoveBody_l9698f8*>(body), self->movement->field_0x1d8, self->movement->field_0x208, reach);

    if (animation && !fn_710117b348(animation, fn_7100d2b3a8())) {
        base::math::CVector3D translation = body->xform2.GetTranslation();
        self->movement->FollowTranslation(&translation);
        body->xform2.SetTranslation(translation);
    }

    if (!self->movement->IsTurning() || self->movement->CanTurn()) {
        base::math::CVector3D angle = body->xform2.GetAngle();
        self->movement->FollowAngle(&angle, dt);
        body->xform2.SetAngle(angle);
    }
}
