// Unit 1441: per-frame update of a movement driver. It moves the body, syncs the movement's
// position and angles, resolves its collision and turns the owner towards a goal facing.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/UnkMatrix44Words.h"
#include "game/CFrozenComponent.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkBody_l9e13b4;
struct UnkOwner_l9e13b4;
struct UnkMovement3_ovb0048;

UnkMatrix44Words CopyMatrixWithoutTranslation(const UnkMatrix44Words* src);
void fn_7100978aa8(UnkBody_l9e13b4* body, UnkOwner_l9e13b4* owner, f32 dt);
void fn_71010d1e88(UnkMovement3_ovb0048* self, void* a, void* b, f32 t, void* c, void* d, void* e);

struct UnkOwner_l9698f8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x2c8 - 0x78];
    UnkFrostbiteComponent* frozen;  // 0x2c8
};
static_assert(__builtin_offsetof(UnkOwner_l9698f8, frozen) == 0x2c8, "layout");

// The moving body: a word, then its transform.
struct UnkMoveBody_l9698f8 {
    u32 field_0x0;
    Transform xform;  // 0x4
};

struct UnkMovement_l9698f8;
struct UnkMovementVtable_l9698f8 {
    void* slots_0x0[0x170 / 8];
    bool (*vf_0x170)(UnkMovement_l9698f8* self);
    bool (*vf_0x178)(UnkMovement_l9698f8* self);
    void* slot_0x180;
    void (*vf_0x188)(UnkMovement_l9698f8* self, f32 dt);
    void (*vf_0x190)(UnkMovement_l9698f8* self, base::math::CVector3D* pos);
    void* slots_0x198[(0x1f0 - 0x198) / 8];
    void (*vf_0x1f0)(UnkMovement_l9698f8* self, void* a, base::math::CVector3D* v, void* b);
    void* slots_0x1f8[(0x208 - 0x1f8) / 8];
    void (*vf_0x208)(UnkMovement_l9698f8* self, base::math::CVector3D* v);
    void* slots_0x210[(0x2f8 - 0x210) / 8];
    void (*vf_0x2f8)(UnkMovement_l9698f8* self, UnkMoveBody_l9698f8* body, f32 dt);
    void* slots_0x300[(0x378 - 0x300) / 8];
    bool (*vf_0x378)(UnkMovement_l9698f8* self);
    void (*vf_0x380)(UnkMovement_l9698f8* self, base::math::CVector3D* angles, f32 dt);
    void* slot_0x388;
    bool (*vf_0x390)(UnkMovement_l9698f8* self, const base::math::CVector3D* from, const base::math::CVector3D* to, base::math::CVector3D* out);
};
static_assert(__builtin_offsetof(UnkMovementVtable_l9698f8, vf_0x2f8) == 0x2f8, "layout");
static_assert(__builtin_offsetof(UnkMovementVtable_l9698f8, vf_0x390) == 0x390, "layout");

struct UnkMovement_l9698f8 {
    UnkMovementVtable_l9698f8* vtable;
    u8 pad_0x8[0x58 - 0x8];
    base::math::CVector3D velocity;  // 0x58
    u8 pad_0x64[0x84 - 0x64];
    base::math::CVector3D position;  // 0x84
    base::math::CVector3D angle;     // 0x90
    u8 pad_0x9c[0x1d8 - 0x9c];
    u8 field_0x1d8[0x30];
    u8 field_0x208[0x78];
    UnkMoveBody_l9698f8 body;  // 0x280
    base::math::CVector3D field_0x2e0;
    base::math::CVector3D field_0x2ec;
    base::math::CVector3D field_0x2f8;
    u8 pad_0x304[0x338 - 0x304];
    Transform target;  // 0x338
    u8 pad_0x394[0x6f8 - 0x394];
    u32 state;  // 0x6f8

    void SetPosition(const base::math::CVector3D& v) { position = v; }
    void SetAngle(const base::math::CVector3D& v) { angle = v; }
    // Moves from one point towards another; out receives where it ends up.
    bool Resolve(const base::math::CVector3D& from, const base::math::CVector3D& to, base::math::CVector3D* out) {
        return vtable->vf_0x390(this, &from, &to, out);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l9698f8, body) == 0x280, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9698f8, target) == 0x338, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9698f8, state) == 0x6f8, "layout");

struct UnkSettings_l9698f8 {
    u8 pad_0x0[0x69];
    bool enabled;
};

struct UnkDriver_l9698f8 {
    u8 pad_0x0[0x30];
    UnkOwner_l9698f8* owner;          // 0x30
    UnkMovement_l9698f8* movement;    // 0x38
    UnkSettings_l9698f8* settings;    // 0x40
    u8 pad_0x48[0xfc - 0x48];
    f32 time;   // 0xfc
    f32 speed;  // 0x100
    u8 pad_0x104[0x10c - 0x104];
    base::math::CVector3D goal;  // 0x10c
};
static_assert(__builtin_offsetof(UnkDriver_l9698f8, time) == 0xfc, "layout");
static_assert(__builtin_offsetof(UnkDriver_l9698f8, goal) == 0x10c, "layout");

void fn_71010cc6bc(UnkMovement_l9698f8* self, UnkMoveBody_l9698f8* body);
void fn_71010cc940(char* p0);
void fn_7100978c24(UnkMoveBody_l9698f8* body, void* a, void* b, f32 t);

template <typename T>
static inline T* AddressOf(T&& value) {
    return &value;
}

// Blends from a towards b by t.
static inline base::math::CVector3D Lerp(const base::math::CVector3D& a, const base::math::CVector3D& b, f32 t) {
    f32 s = 1.0f - t;
    f32 x = s * a.x;
    f32 y = s * a.y;
    f32 z = s * a.z;
    return base::math::CVector3D(b.x * t + x, b.y * t + y, b.z * t + z);
}

// Whether two vectors are within eps of each other on every axis.
static inline bool IsNear(const base::math::CVector3D& a, const base::math::CVector3D& b, f32 eps) {
    return a.x + eps >= b.x && a.x - eps <= b.x && a.y + eps >= b.y && a.y - eps <= b.y && a.z + eps >= b.z &&
           a.z - eps <= b.z;
}

void fn_71009698f8(UnkDriver_l9698f8* self, f32 dt) {
    if (!self->movement || !self->settings || !self->settings->enabled)
        return;

    UnkFrostbiteComponent* frozen = self->owner->frozen;
    if (frozen && fn_71007f9f20(frozen) && !fn_71007f9fd0(frozen))
        return;

    UnkMovement_l9698f8* movement = self->movement;
    UnkMoveBody_l9698f8* body = &movement->body;
    fn_7100978aa8(reinterpret_cast<UnkBody_l9e13b4*>(body), reinterpret_cast<UnkOwner_l9e13b4*>(self->owner), dt);
    self->movement->SetPosition(body->xform.GetTranslation());
    self->movement->SetAngle(body->xform.GetAngle());

    base::math::CVector3D delta(0.0f, 0.0f, 0.0f);
    fn_71010d1e88(reinterpret_cast<UnkMovement3_ovb0048*>(self->movement), &movement->target,
                  &movement->field_0x2e0, dt, &movement->field_0x2ec, &movement->field_0x2f8, &delta);
    fn_71010cc6bc(self->movement, body);

    if (!IsNear(delta, self->movement->velocity, 0.00001f)) {
        self->movement->vtable->vf_0x208(self->movement, &delta);
        self->movement->vtable->vf_0x1f0(self->movement, nullptr, &delta, nullptr);
    }
    self->movement->vtable->vf_0x188(self->movement, dt);
    fn_71010cc940(reinterpret_cast<char*>(self->movement));
    fn_7100978c24(body, self->movement->field_0x1d8, self->movement->field_0x208, -1.0f);
    if (!self->movement->vtable->vf_0x178(self->movement))
        self->movement->vtable->vf_0x2f8(self->movement, body, dt);

    Transform* target = &movement->target;
    base::math::CVector3D resolved = target->GetTranslation();
    bool ok = self->movement->Resolve(body->xform.GetTranslation(), target->GetTranslation(), &resolved);
    target->SetTranslation(resolved);
    if (!ok)
        self->movement->state = 6;

    base::math::CVector3D pos = target->GetTranslation();
    self->movement->vtable->vf_0x190(self->movement, &pos);
    target->SetTranslation(pos);

    if (self->movement->vtable->vf_0x170(self->movement) && !self->movement->vtable->vf_0x378(self->movement))
        return;

    const f32 half_pi = 1.5707964f;
    base::math::CVector3D goal(0.0f, fn_710002614c(&self->owner->transform).m[2] > 0.0f ? half_pi : -half_pi, 0.0f);
    self->goal = goal;

    // The owner's rotation angles, from its matrix with the translation taken out.
    base::math::CVector3D angles = fn_7100079b18(reinterpret_cast<Transform*>(AddressOf(CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(
                                        &fn_710002614c(&self->owner->transform))))),
                                    0.0f);
    self->time += dt;
    base::math::CVector3D current = fn_7100079b18(reinterpret_cast<Transform*>(AddressOf(CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(
                                         &fn_710002614c(&self->owner->transform))))),
                                     0.0f);
    f32 t = self->time * self->speed;
    angles = !(t >= 1.0f) ? Lerp(current, goal, t) : goal;
    self->movement->vtable->vf_0x380(self->movement, &angles, dt);
    target->SetAngle(angles);
}
