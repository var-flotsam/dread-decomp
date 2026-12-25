// CNailuggerAcidBallsAttack's unit: launches one acid ball. Spawns the ball actor, and when its movement
// component has the acid ball's class, names it, places it at the mouth turned by the shot's angle and
// starts it; otherwise the spawned actor is dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkPowerUpLifeType_b52.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkEntity;
struct UnkGrappleAnswer_b50;
struct UnkNailAttack_ovb0134;
struct UnkNailPatternEntry_ovb0134;

// The acid ball actor's definition.
extern CStrId g_unk_71726f8570 __attribute__((visibility("hidden")));

void* fn_7100625618(void* owner);  // refl_FindTyped of "MOVEMENT".

struct UnkOwner_l6250c0 {
    u8 pad_0x0[0x228];
    void* model;  // 0x228
};

struct UnkAttack_l6250c0 {
    u8 pad_0x0[0x8];
    UnkOwner_l6250c0* owner;  // 0x8
};

struct UnkShot_l6250c0 {
    u8 pad_0x0[0x8];
    CStrId point;     // 0x8
    f32 angle;        // 0x10
    u32 field_0x14;
    u32 field_0x18;
};

struct UnkBall_l6250c0 {
    void** vtable;

    void SetPosition(const CVector3D* position, bool flag) {
        reinterpret_cast<void (*)(UnkBall_l6250c0*, const CVector3D*, bool)>(vtable[0xd0 / 8])(this, position, flag);
    }
    void SetRotation(const Vector3* angles, bool flag) {
        reinterpret_cast<void (*)(UnkBall_l6250c0*, const Vector3*, bool)>(vtable[0xd8 / 8])(this, angles, flag);
    }
    void Discard() { reinterpret_cast<void (*)(UnkBall_l6250c0*)>(vtable[0xe0 / 8])(this); }
};

struct UnkBallMovement_l6250c0 {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* def;  // 0x10
    u8 pad_0x18[0x28];
    Vector3 direction;  // 0x40
    u8 pad_0x4c[0x30];
    u32 field_0x7c;
    u8 pad_0x80[0x88];
    u32 field_0x108;
    u8 pad_0x10c[0x464];
    bool field_0x570;
    u8 pad_0x571[0x6f];
    CStrId name;   // 0x5e0
    CStrId point;  // 0x5e8
    f32 angle;  // 0x5f0
    u32 field_0x5f4;
    u32 field_0x5f8;
    s32 index;  // 0x5fc

    void SetName(CStrId id) { name = id; }
    void SetPoint(CStrId id) { point = id; }
    void Attach(UnkOwner_l6250c0* owner) {
        reinterpret_cast<void (*)(UnkBallMovement_l6250c0*, UnkOwner_l6250c0*)>(vtable[0x290 / 8])(this, owner);
    }
    void Launch() { reinterpret_cast<void (*)(UnkBallMovement_l6250c0*)>(vtable[0x2c0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkBallMovement_l6250c0, field_0x570) == 0x570, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l6250c0, index) == 0x5fc, "layout");

// Turns the matrix about z by `degrees`.
inline void RotateZ_l6250c0(Matrix44* m, f32 degrees) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100078e54(0.0f, 0.0f, degrees * 3.141592653589793 / 180.0), *m));
}

void fn_71006250c0(UnkNailAttack_ovb0134* attack, UnkNailPatternEntry_ovb0134* entry, u32 index,
                   base::UnkPooledString* name) {
    auto* self = reinterpret_cast<UnkAttack_l6250c0*>(attack);
    auto* shot = reinterpret_cast<UnkShot_l6250c0*>(entry);
    u64 point_key = shot->point.data->Key();
    f32 angle = shot->angle;
    UnkActorDefFactory* factory = g_unk_71726a0220;
    base::global::StringPoolEntry* def = g_unk_71726f8570.data;
    ++def->reads;
    const char* path = reinterpret_cast<const char*>(&def->string);
    UnkPowerUpLifeType_b52 type{g_unk_7172a0ba48};
    auto* ball = reinterpret_cast<UnkBall_l6250c0*>(fn_710119438c(
        factory, path, &g_unk_71726f8570, type, nullptr));
    if (!ball)
        return;
    auto* movement = static_cast<UnkBallMovement_l6250c0*>(fn_7100625618(ball));
    if (!movement || !movement->def || !fn_710009d50c(movement->def->refl_GetDynamicClass(), fn_7100625d88())) {
        ball->Discard();
        return;
    }
    movement->SetName(*reinterpret_cast<CStrId*>(name));
    movement->SetPoint(shot->point);
    movement->angle = shot->angle;
    movement->field_0x5f4 = shot->field_0x14;
    movement->field_0x5f8 = shot->field_0x18;
    movement->index = index + 1;

    Matrix44 m;
    fn_71011735e8(reinterpret_cast<UnkEntity*>(self->owner->model), &point_key, &m, 0);
    RotateZ_l6250c0(&m, angle);
    Vector3 direction(m.m[0], m.m[4], m.m[8]);
    CVector3D position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    fn_710117364c(self->owner->model, &point_key, reinterpret_cast<UnkGrappleAnswer_b50*>(&position));
    // fn_710007a7f0 reads the direction in place (UnkTU54.h declares it by value).
    Vector3 angles = reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(direction);
    ball->SetPosition(&position, true);
    ball->SetRotation(&angles, true);
    movement->field_0x570 = false;
    movement->field_0x7c = shot->field_0x18;
    movement->field_0x108 = shot->field_0x14;
    movement->direction = direction;
    movement->Attach(self->owner);
    movement->Launch();
}
