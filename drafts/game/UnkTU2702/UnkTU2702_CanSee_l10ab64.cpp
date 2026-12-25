// Unit 2702 (hint CAIComponent): whether the AI, from a place given beside it, sees its target: its position, the
// colliders named by the parts mask (chest, body, leg), both sides of the AI's own body, or the way there in steps.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "reflected/CCharacterMovement.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

// The component at the owner's +0x218: the collision layers its queries run against.
struct UnkSightBody_l10ab64 {
    u8 pad_0x0[0x3c8];
    u32 layers;  // 0x3c8
};

struct UnkSightSelf_l10ab64 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

struct UnkSightBounds_l10ab64 {
    CVector3D min;
    CVector3D max;
};

struct UnkSightShape_l10ab64 {
    struct VTable {
        void* unk_0x0[5];
        UnkSightBounds_l10ab64 (*bounds)(UnkSightShape_l10ab64* self, const void* xform);  // 0x28
    };
    VTable* vtable;
    u8 xform[0x40];  // 0x8

    UnkSightBounds_l10ab64 Bounds() { return vtable->bounds(this, xform); }
};

struct UnkSightCollider_l10ab64 {
    u8 pad_0x0[0x158];
    UnkSightShape_l10ab64* shape;  // 0x158
};

// The owner's movement; the two colliders only when it is a CCharacterMovement.
struct UnkSightMovement_l10ab64 {
    u8 pad_0x0[0x148];
    CVector3D down;  // 0x148
    u8 pad_0x154[0x10];
    u8 field_0x164_0 : 5;
    u8 on_surface : 1;  // 0x164, bit 5
    u8 field_0x164_6 : 2;
    u8 pad_0x165[0x253];
    UnkSightCollider_l10ab64* collider;       // 0x3b8
    UnkSightCollider_l10ab64* own_collider;  // 0x3c0
};
static_assert(__builtin_offsetof(UnkSightMovement_l10ab64, own_collider) == 0x3c0, "layout");

// Copies the vector word by word, as base::math::Vector3's assignment does.
static inline void Copy(CVector2D& to, const CVector2D& from) {
    reinterpret_cast<a_u32&>(to.x) = reinterpret_cast<const a_u32&>(from.x);
    reinterpret_cast<a_u32&>(to.y) = reinterpret_cast<const a_u32&>(from.y);
}

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSightLine_l10ab64 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSightLine_l10ab64(const CVector2D& s, const CVector2D& e) {
        Copy(start, s);
        Copy(end, e);
        delta = e - s;
    }
};

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline const CVector3D& Plain(const Vector3& v) { return reinterpret_cast<const CVector3D&>(v); }

static inline Vector3 Translation(const Matrix44& m) { return Vector3(m.m[3], m.m[7], m.m[11]); }

static inline Vector3 Turned(const Vector3& v, const Vector3& angle) {
    return fn_710007a450(const_cast<Vector3*>(&v), &angle);
}

// A place on the plane the game is played on.
struct UnkPlanePoint_l10ab64 : CVector2D {
    explicit UnkPlanePoint_l10ab64(const Vector3& v) { fn_710007b430(this, &Plain(v)); }
    explicit UnkPlanePoint_l10ab64(const CVector3D& v) { fn_710007b430(this, &v); }
};

// Whether something on the owner's layers is in the way.
static inline bool IsBlocked(UnkTree* tree, const UnkSightSelf_l10ab64* self, const UnkSightLine_l10ab64& line) {
    return fn_7100d5c518(tree, static_cast<UnkSightBody_l10ab64*>(self->owner->field_0x218)->layers,
                         reinterpret_cast<const UnkBox*>(&line), nullptr, 2);
}

bool fn_710110ab64(UnkSightSelf_l10ab64* self, u32 mode, const CVector2D& offset, const CVector2D& target_offset,
                   u32 steps, u32 parts, Vector3* seen, const Vector3* origin) {
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return false;

    UnkActor* owner = self->owner;
    Vector3 position = Position(owner);
    if (origin)
        position = *origin;
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;

    // The offset is given along the way the owner faces and its up direction.
    Vector3 dir = Turned(Vector3(0.0f, 0.0f, 1.0f), reinterpret_cast<Transform*>(owner->field_0x38)->GetAngle());
    UnkPlanePoint_l10ab64 facing(dir);
    CVector2D up = {-dir.y, dir.x};
    UnkSightMovement_l10ab64* movement = static_cast<UnkSightMovement_l10ab64*>(self->owner->field_0x1f0);
    if (movement && movement->on_surface) {
        UnkPlanePoint_l10ab64 down(movement->down);
        up = CVector2D{-down.x, -down.y};
    } else if (facing.x < 0.0f) {
        up = CVector2D{-up.x, -up.y};
    }
    const CVector2D from = {offset.x * facing.x + offset.y * facing.y, up.x * offset.x + up.y * offset.y};
    CVector2D to;
    Copy(to, target_offset);

    u32 visible = false;
    {
        base::global::CStrId leg_name("RightLeg003", true);
        base::global::CStrId chest_name("Chest001", true);
        UnkCollisionContainer* colliders = fn_7100d7c990(self->owner)->field_0x2a0;
        UnkShape* chest = reinterpret_cast<UnkShape*>(fn_71008640a4(colliders, &chest_name));
        UnkShape* body = reinterpret_cast<UnkShape*>(fn_71008640a4(colliders, &GameManagerIdTable().field_0x1650));
        UnkShape* leg = reinterpret_cast<UnkShape*>(fn_71008640a4(colliders, &leg_name));

        switch (mode) {
        case 1: {
            if (!self->owner->field_0x218)
                break;
            if (target->field_0x210) {
                UnkSightLine_l10ab64 line(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Position(target)) + to);
                visible = !IsBlocked(tree, self, line);
            } else {
                // The first of the parts asked for that it sees, and where that is.
                switch (parts) {
                case 1: {
                    UnkSightLine_l10ab64 line(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(chest))) + to);
                    visible = !IsBlocked(tree, self, line);
                    if (seen && visible)
                        *seen = Translation(fn_7100d36a2c(chest));
                    break;
                }
                case 2: {
                    UnkSightLine_l10ab64 line(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(leg))) + to);
                    visible = !IsBlocked(tree, self, line);
                    if (seen && visible)
                        *seen = Translation(fn_7100d36a2c(leg));
                    break;
                }
                case 1 | 2: {
                    UnkSightLine_l10ab64 line(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(chest))) + to);
                    visible = !IsBlocked(tree, self, line);
                    if (seen && visible) {
                        *seen = Translation(fn_7100d36a2c(chest));
                    } else if (!visible) {
                        UnkSightLine_l10ab64 second(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(leg))) + to);
                        visible = !IsBlocked(tree, self, second);
                        if (seen && visible)
                            *seen = Translation(fn_7100d36a2c(leg));
                    }
                    break;
                }
                case 4: {
                    UnkSightLine_l10ab64 line(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(body))) + to);
                    visible = !IsBlocked(tree, self, line);
                    if (seen && visible)
                        *seen = Translation(fn_7100d36a2c(body));
                    break;
                }
                case 1 | 4: {
                    UnkSightLine_l10ab64 line(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(chest))) + to);
                    visible = !IsBlocked(tree, self, line);
                    if (seen && visible) {
                        *seen = Translation(fn_7100d36a2c(chest));
                    } else if (!visible) {
                        UnkSightLine_l10ab64 second(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(body))) + to);
                        visible = !IsBlocked(tree, self, second);
                        if (seen && visible)
                            *seen = Translation(fn_7100d36a2c(body));
                    }
                    break;
                }
                case 2 | 4: {
                    UnkSightLine_l10ab64 line(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(body))) + to);
                    visible = !IsBlocked(tree, self, line);
                    if (seen && visible) {
                        *seen = Translation(fn_7100d36a2c(body));
                    } else if (!visible) {
                        UnkSightLine_l10ab64 second(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(leg))) + to);
                        visible = !IsBlocked(tree, self, second);
                        if (seen && visible)
                            *seen = Translation(fn_7100d36a2c(leg));
                    }
                    break;
                }
                case 1 | 2 | 4: {
                    UnkSightLine_l10ab64 line(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(chest))) + to);
                    visible = !IsBlocked(tree, self, line);
                    if (seen && visible) {
                        *seen = Translation(fn_7100d36a2c(chest));
                    } else if (!visible) {
                        UnkSightLine_l10ab64 second(from + UnkPlanePoint_l10ab64(position), UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(body))) + to);
                        visible = !IsBlocked(tree, self, second);
                        if (seen && visible) {
                            *seen = Translation(fn_7100d36a2c(body));
                        } else if (!visible) {
                            UnkSightLine_l10ab64 third(from + UnkPlanePoint_l10ab64(position),
                                                       UnkPlanePoint_l10ab64(Translation(fn_7100d36a2c(leg))) + to);
                            visible = !IsBlocked(tree, self, third);
                            if (seen && visible)
                                *seen = Translation(fn_7100d36a2c(leg));
                        }
                    }
                    break;
                }
                }
            }
            break;
        }
        case 2: {
            // From the front and the back of the owner's own shape.
            UnkSightMovement_l10ab64* own = static_cast<UnkSightMovement_l10ab64*>(self->owner->field_0x1f0);
            if (own && fn_710009d50c(reinterpret_cast<base::reflection::ReflectedObject*>(own)->refl_GetDynamicClass(),
                                     CCharacterMovement::refl_GetClass())) {
                UnkSightCollider_l10ab64* collider = own->own_collider ? own->own_collider : own->collider;
                if (collider && collider->shape) {
                    UnkSightBounds_l10ab64 bounds = collider->shape->Bounds();
                    f32 half = (bounds.max.x - bounds.min.x) * 0.5f;
                    const UnkActor* actor = self->owner;
                    CVector3D extent = {half * dir.x, half * dir.y, half * dir.z};
                    CVector3D center = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
                    f32 front_x = extent.x + center.x;
                    f32 back_x = center.x - extent.x;
                    f32 front_y = extent.y + center.y;
                    f32 back_y = center.y - extent.y;
                    f32 front_z = extent.z + center.z;
                    f32 back_z = center.z - extent.z;
                    CVector3D front = {front_x, front_y, front_z};
                    CVector3D back = {back_x, back_y, back_z};
                    UnkSightLine_l10ab64 line(from + UnkPlanePoint_l10ab64(front),
                                              UnkPlanePoint_l10ab64(Position(target)));
                    if (!IsBlocked(tree, self, line)) {
                        UnkSightLine_l10ab64 second(from + UnkPlanePoint_l10ab64(back),
                                                    UnkPlanePoint_l10ab64(Position(target)));
                        visible = !IsBlocked(tree, self, second);
                    }
                }
            }
            break;
        }
        case 3: {
            // Step by step from beside the owner to beside the target.
            if (self->owner->field_0x218) {
                UnkPlanePoint_l10ab64 start(Position(self->owner));
                static_cast<CVector2D&>(start) = from + start;
                UnkPlanePoint_l10ab64 end(Position(target));
                static_cast<CVector2D&>(end) = end + to;
                const CVector2D step = to * (1.0f / (f32)(steps - 1));
                visible = true;
                if (steps) {
                    u32 i = 1;
                    for (u32 left = steps;; --left) {
                        const CVector2D next = start + (end - start) * (1.0f / (f32)left);
                        end.x -= step.x;
                        end.y -= step.y;
                        UnkSightLine_l10ab64 line(start, next);
                        visible = !IsBlocked(tree, self, line);
                        static_cast<CVector2D&>(start) = next;
                        if (i++ >= steps || !visible)
                            break;
                    }
                }
            }
            break;
        }
        }
    }
    return visible != 0;
}
