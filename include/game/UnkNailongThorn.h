#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "game/CNailongThornsAttack.h"
#include "game/UnkCollisionHit48.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkActor;
struct UnkLavaDropsShape_A2_b71;

// The actor at +0x8 of a CNailongThornsAttack; its +0x240 is cast to CNailongAIComponent.
struct UnkNailongActor_l60c720 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x194];
    void* field_0x228;
    u8 pad_0x230[0x10];
    base::reflection::ReflectedObject* field_0x240;
    u8 pad_0x248[0x130];
    u32 field_0x378;
};

// The thorn a CNailongThornsAttack spawns.
struct UnkThorn_l60c720 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38

    void vf_0xd0(const base::math::Vector3* pos, bool flag) {
        reinterpret_cast<void (*)(UnkThorn_l60c720*, const base::math::Vector3*, bool)>(vtable[0xd0 / 8])(this, pos, flag);
    }
    void vf_0xd8(const base::math::Vector3* angle, bool flag) {
        reinterpret_cast<void (*)(UnkThorn_l60c720*, const base::math::Vector3*, bool)>(vtable[0xd8 / 8])(this, angle, flag);
    }
};

// The thorn's collision object, looked up by its id (fn_71008640a4).
struct UnkThornCollisionObject {
    void** vtable;
    u8 pad_0x8[0x150];
    UnkLavaDropsShape_A2_b71* shape;  // 0x158

    void* vf_0x70() { return reinterpret_cast<void* (*)(UnkThornCollisionObject*)>(vtable[0x70 / 8])(this); }
};

// The thorn's movement component (fn_710060d778); its definition is a CCharClassNailongThornMovementComponent.
struct UnkThornMovement_l60c720 {
    void** vtable;
    u8 pad_0x8[0x8];
    base::reflection::ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x28];
    base::math::Vector3 field_0x40;
    u8 pad_0x4c[0x590];
    u32 field_0x5dc;

    void vf_0x290(UnkNailongActor_l60c720* actor) {
        reinterpret_cast<void (*)(UnkThornMovement_l60c720*, UnkNailongActor_l60c720*)>(vtable[0x290 / 8])(this, actor);
    }
    void vf_0x2c0() { reinterpret_cast<void (*)(UnkThornMovement_l60c720*)>(vtable[0x2c0 / 8])(this); }
    void vf_0x368(bool flag) {
        reinterpret_cast<void (*)(UnkThornMovement_l60c720*, bool)>(vtable[0x368 / 8])(this, flag);
    }
    void vf_0x328(const base::math::CVector3D& point, const base::math::Vector3& offset, const UnkCollisionHit48& hit,
                  UnkThornCollisionObject* collider) {
        reinterpret_cast<void (*)(UnkThornMovement_l60c720*, const base::math::CVector3D*, const base::math::Vector3*,
                                  const UnkCollisionHit48*, UnkThornCollisionObject*)>(vtable[0x328 / 8])(
            this, &point, &offset, &hit, collider);
    }
    void vf_0x330(UnkActor* target, const base::math::Vector3& pos, const base::math::Vector3& offset, const UnkCollisionHit48& hit,
                  UnkThornCollisionObject* collider) {
        reinterpret_cast<void (*)(UnkThornMovement_l60c720*, UnkActor*, const base::math::Vector3*, const base::math::Vector3*,
                                  const UnkCollisionHit48*, UnkThornCollisionObject*)>(vtable[0x330 / 8])(
            this, target, &pos, &offset, &hit, collider);
    }
};
