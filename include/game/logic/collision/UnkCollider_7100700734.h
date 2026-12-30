#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkBoxTransform.h"
#include "game/UnkCollisionHit48.h"
#include "game/logic/collision/UnkColliderRefOf.h"
#include "game/logic/collision/UnkPolygonShape_ee29a0.h"
#include "types.h"

// The transform's last column, its translation.
static inline base::math::CVector3D TranslationOf_7100700734(const UnkBoxTransform& t) {
    return {t.m[0][3], t.m[1][3], t.m[2][3]};
}

// A collider (game::logic::collision::CCollider) with the return type of its slot 0x70 and its shape at +0x158.
// Other views of one are in game/UnkCollider.h and game/logic/collision/UnkBvhTree.h (UnkBvhCollider).
struct UnkCollider_7100700734 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const UnkBoxTransform* vf_0x70();
    u8 pad_0x8[0x8];
    void* field_0x10;
    u8 pad_0x18[0x158 - 0x18];
    UnkShape_ee29a0* shape;  // 0x158
};

// The first reference of a hit, on a collider.
static inline UnkColliderRefOf<UnkCollider_7100700734>* ColliderRefOf_7100700734(const UnkCollisionHit48* hit) {
    return reinterpret_cast<UnkColliderRefOf<UnkCollider_7100700734>*>(hit->object.ptr);
}
