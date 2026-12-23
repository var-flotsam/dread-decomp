// CEmmyAIComponent unit (UnkTU811): updates the E.M.M.I.'s colliders for the floor slide tunnels, then whether it
// sees its target, and points the target's highlight at the E.M.M.I. while it does.
// Names and layouts are placeholders.
#include <math.h>

#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU363.h"
#include "game/UnkTU365.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector4D;

struct UnkShape;
struct UnkMtx44;
struct UnkCollisionContainer_l864e34;
bool fn_7100864e34(UnkCollisionContainer_l864e34* self, u32 mask, UnkShape* shape, const UnkMtx44* xf, void* filter,
                   u32 flags);

// The names of the three colliders used in tunnels, and of the four that touch the target.
extern const CStrId g_unk_71726e1f70[3] __attribute__((visibility("hidden")));
extern const CStrId g_unk_71726e1fe0[4] __attribute__((visibility("hidden")));

// A collider, as far as its collision mask is set here.
struct UnkCollider_l54fcd4 {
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
    virtual void SetMask(u32 mask);  // 0x60
};

// A reference to a counted object (base::RefCounted), released when the count drops to zero.
struct UnkHitRefA_l54fcd4 {
    base::RefCounted* ptr;

    UnkHitRefA_l54fcd4() : ptr(nullptr) {}
    ~UnkHitRefA_l54fcd4() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
struct UnkHitRefB_l54fcd4 {
    base::RefCounted* ptr;

    UnkHitRefB_l54fcd4() : ptr(nullptr) {}
    ~UnkHitRefB_l54fcd4() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l54fcd4 {
    f32 x, y, z;

    UnkHitVec_l54fcd4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkCollisionHit_l54fcd4 {
    UnkHitRefA_l54fcd4 object;
    UnkHitRefB_l54fcd4 field_0x8;
    s32 id;
    UnkHitVec_l54fcd4 point;
    UnkHitVec_l54fcd4 field_0x20;
    UnkHitVec_l54fcd4 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l54fcd4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l54fcd4) == 0x48, "UnkCollisionHit_l54fcd4 layout");

// The overlap query's callback object: the hit it found.
struct UnkOverlapQuery_l54fcd4 {
    void** vtable;
    UnkCollisionHit_l54fcd4 hit;

    UnkOverlapQuery_l54fcd4() : vtable(g_unk_7101a20ed8 + 2) {}
    ~UnkOverlapQuery_l54fcd4() { vtable = g_unk_7101a20ed8 + 2; }
};

// What the movement reports about the floor's edge.
struct UnkFloorEdge_l54fcd4 {
    s16 cell;
    u8 side;
    u8 pad_0x3[9];
    f32 angle;  // 0xc

    UnkFloorEdge_l54fcd4() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkFloorEdge_l54fcd4() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};

struct UnkBody_l54fcd4 {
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
    virtual const UnkMtx44* GetTransform();  // 0x70
    u8 pad_0x8[0x150];
    UnkShape* shape;  // 0x158
};

struct UnkMovement_l54fcd4 {
    void** vtable;

    UnkBody_l54fcd4* GetBody() {
        return reinterpret_cast<UnkBody_l54fcd4* (*)(UnkMovement_l54fcd4*)>(vtable[0x2a8 / 8])(this);
    }
    void FindFloorEdge(UnkFloorEdge_l54fcd4* front, bool* front_flag, UnkFloorEdge_l54fcd4* back, bool* back_flag) {
        reinterpret_cast<void (*)(UnkMovement_l54fcd4*, UnkFloorEdge_l54fcd4*, bool*, UnkFloorEdge_l54fcd4*, bool*)>(
            vtable[0x2e8 / 8])(this, front, front_flag, back, back_flag);
    }
};

struct UnkState_l54fcd4 {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
};

struct UnkStates_l54fcd4 {
    u8 pad_0x0[0x2d08];
    UnkState_l54fcd4* current;  // 0x2d08
};

// A material's colour constant.
struct UnkColorConst_l54fcd4 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

struct UnkMaterial_l54fcd4 {
    u8 pad_0x0[0x14c];
    CVector4D point;      // 0x14c
    CVector4D direction;  // 0x15c
    u8 pad_0x16c[0x1f0 - 0x16c];
    UnkColorConst_l54fcd4* point_const;      // 0x1f0
    UnkColorConst_l54fcd4* direction_const;  // 0x1f8

    void SetPoint(const CVector4D& v) {
        fn_710007b518(&point, &v);
        if (point_const)
            *point_const->value = v;
    }
    void SetDirection(const CVector4D& v) {
        fn_710007b518(&direction, &v);
        if (direction_const)
            *direction_const->value = v;
    }
};
static_assert(__builtin_offsetof(UnkMaterial_l54fcd4, point_const) == 0x1f0, "layout");

struct UnkMesh_l54fcd4 {
    u8 pad_0x0[0x2c];
    u32 material_count;  // 0x2c
    u8 pad_0x30[0x18];
    UnkMaterial_l54fcd4** materials;  // 0x48
};

struct UnkMeshOwner_l54fcd4 {
    u8 pad_0x0[0x78];
    UnkMesh_l54fcd4* mesh;  // 0x78
};

struct UnkModel_l54fcd4 {
    u8 pad_0x0[0x138];
    UnkMeshOwner_l54fcd4* meshes;  // 0x138

    u32 MaterialCount() const { return meshes->mesh->material_count; }
    UnkMaterial_l54fcd4* Material(u32 i) { return meshes->mesh->materials[i]; }
};

struct UnkModelComponent_l54fcd4 {
    u8 pad_0x0[0x50];
    UnkModel_l54fcd4* model;  // 0x50
};

struct UnkActor_l54fcd4 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f8 - 0x38 - sizeof(base::math::Matrix44)];
    UnkMovement_l54fcd4* movement;       // 0x1f8
    UnkPlayerMovementCache* cache;       // 0x200
    UnkStates_l54fcd4* states;           // 0x208
    u8 pad_0x210[0x8];
    void* enemy_movement;                // 0x218
    UnkAnimationComponent* animation;    // 0x220
    UnkModelComponent_l54fcd4* model;    // 0x228
    u8 pad_0x230[0x58];
    void* field_0x288;                   // 0x288
    u8 pad_0x290[0x10];
    UnkCollisionContainer* collision;    // 0x2a0

    base::math::Vector3 GetPosition() const {
        const f32* m = reinterpret_cast<const f32*>(&transform);
        return base::math::Vector3(m[3], m[7], m[11]);
    }
    f32 GetX() const { return reinterpret_cast<const f32*>(&transform)[3]; }
};
static_assert(__builtin_offsetof(UnkActor_l54fcd4, movement) == 0x1f8, "layout");
static_assert(__builtin_offsetof(UnkActor_l54fcd4, collision) == 0x2a0, "layout");

struct UnkHitComponent_l54fcd4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkActor_l54fcd4* owner;  // 0x30
};

struct UnkHitEntity_l54fcd4 {
    u8 pad_0x0[0x10];
    UnkHitComponent_l54fcd4* component;  // 0x10
};

struct UnkHitObject_l54fcd4 {
    u8 pad_0x0[0x10];
    UnkHitEntity_l54fcd4* entity;  // 0x10
};

// The reasons a condition holds for, by name: it holds while there is one.
struct UnkReasons_l54fcd4 {
    void* listeners;
    s32 count;
    void* head;
    void* tail;
    void* allocator;

    void Set(CStrId* reason, bool on) {
        if (on)
            fn_710002fd10(reinterpret_cast<UnkGuiKeyList*>(this), reason);
        else
            fn_710002ffb4(reinterpret_cast<UnkGuiKeyList*>(this), reason);
    }
    bool Any() { return fn_710002fb70(this); }
};

// The E.M.M.I.'s sight.
struct UnkSight_l54fcd4 {
    u8 pad_0x0[0x29];
    bool field_0x29;
    u8 pad_0x2a[0x494 - 0x2a];
    bool enabled;  // 0x494
};
struct UnkWatch_b0258w;
struct UnkWatchArg_b0258w;
bool fn_7100573a60(UnkWatch_b0258w* self, UnkWatchArg_b0258w* arg, f32 a, f32 b);

struct UnkEmmyAI_l54fcd4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor_l54fcd4* actor;  // 0x30
    u8 pad_0x38[0x14780 - 0x38];
    UnkSight_l54fcd4 sight;  // 0x14780
    u8 pad_after_sight[0x29350 - 0x14780 - sizeof(UnkSight_l54fcd4)];
    UnkReasons_l54fcd4 blind_reasons;  // 0x29350
    u8 pad_after_blind[0x29418 - 0x29350 - sizeof(UnkReasons_l54fcd4)];
    UnkReasons_l54fcd4 tunnel_reasons;  // 0x29418
    u8 pad_after_tunnel[0x294e0 - 0x29418 - sizeof(UnkReasons_l54fcd4)];
    u32 sides;  // 0x294e0
    u8 pad_0x294e4[0x29efc - 0x294e4];
    u32 state;  // 0x29efc
    u8 pad_0x29f00[0x25];
    bool field_0x29f25;
    bool in_tunnel;  // 0x29f26
    u8 pad_0x29f27[0x2a034 - 0x29f27];
    bool sees_target;  // 0x2a034

    bool vf_0x7d8() { return reinterpret_cast<bool (*)(UnkEmmyAI_l54fcd4*)>(vtable[0x7d8 / 8])(this); }
    bool IsInTunnel() { return tunnel_reasons.Any() || in_tunnel; }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l54fcd4, sides) == 0x294e0, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54fcd4, sees_target) == 0x2a034, "layout");

// The sides (a bit each) the E.M.M.I. reaches.
struct UnkSides_l54efb0 {
    u32 value;
    UnkSides_l54efb0(const UnkSides_l54efb0& other) : value(other.value) {}
};
struct UnkStaggerAI_l54efb0;
UnkSides_l54efb0 fn_7100550f34(UnkStaggerAI_l54efb0* self);

static inline UnkActor_l54fcd4* TargetOf(UnkActor_l54fcd4* actor) {
    return reinterpret_cast<UnkActor_l54fcd4*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(actor)));
}

static inline UnkCollider_l54fcd4* FindCollider(UnkCollisionContainer* collision, const CStrId& name) {
    return reinterpret_cast<UnkCollider_l54fcd4*>(fn_71008640a4(collision, &name));
}

// Whether the target slides on the floor and its body touches the actor.
static inline bool IsTargetSlidingInto(UnkActor_l54fcd4* const& actor) {
    UnkBody_l54fcd4* body = TargetOf(actor)->movement->GetBody();
    UnkStates_l54fcd4* states = TargetOf(actor)->states;
    if (!body || !states)
        return false;
    UnkOverlapQuery_l54fcd4 query;
    if (!fn_7100864e34(reinterpret_cast<UnkCollisionContainer_l864e34*>(actor->collision), 0x100000, body->shape,
                       body->GetTransform(), &query, 0))
        return false;
    UnkHitComponent_l54fcd4* component =
        reinterpret_cast<UnkHitObject_l54fcd4*>(query.hit.object.ptr)->entity->component;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()) && component->owner == actor) {
        UnkState_l54fcd4* state = TargetOf(component->owner)->states->current;
        return state && state->id == 3;
    }
    return false;
}

static inline bool IsNear(f32 value, f32 center, f32 margin) {
    return value - margin <= center && value + margin >= center;
}

void fn_710054fcd4(UnkEmmyAI_l54fcd4* self) {
    const bool sliding = IsTargetSlidingInto(self->actor);
    static CStrId s_tunnel("CMSK_FLOOR_SLIDE_TUNNEL", true);
    self->tunnel_reasons.Set(&s_tunnel, sliding);

    bool upright = false;
    if (self->IsInTunnel()) {
        UnkFloorEdge_l54fcd4 edge;
        self->actor->movement->FindFloorEdge(&edge, nullptr, nullptr, nullptr);
        upright = IsNear(edge.angle, 100.0f, 5.0f);
    }

    if (self->IsInTunnel() && self->actor->collision) {
        UnkCollider_l54fcd4* left = FindCollider(self->actor->collision, g_unk_71726e1f70[0]);
        UnkCollider_l54fcd4* right = FindCollider(self->actor->collision, g_unk_71726e1f70[2]);
        UnkCollider_l54fcd4* middle = FindCollider(self->actor->collision, g_unk_71726e1f70[1]);
        if (right) {
            if (left && middle) {
                if (sliding) {
                    left->SetMask(0);
                    right->SetMask(0);
                    middle->SetMask(0x100000);
                } else {
                    self->sides = fn_7100550f34(reinterpret_cast<UnkStaggerAI_l54efb0*>(self)).value;
                    middle->SetMask(0);
                    const bool ahead = TargetOf(self->actor)->GetX() > self->actor->GetX();
                    if (self->sides & (1 << ahead)) {
                        left->SetMask(upright ? 0 : 0x100000);
                        right->SetMask(upright ? 0x100000 : 0);
                    } else {
                        left->SetMask(!upright);
                        right->SetMask(upright);
                    }
                }
            }
        }
    }

    if (UnkCollisionContainer* collision = self->actor->collision) {
        UnkCollider_l54fcd4* front_low = FindCollider(collision, g_unk_71726e1fe0[0]);
        UnkCollider_l54fcd4* back_low = FindCollider(collision, g_unk_71726e1fe0[1]);
        UnkCollider_l54fcd4* front_high = FindCollider(collision, g_unk_71726e1fe0[2]);
        UnkCollider_l54fcd4* back_high = FindCollider(collision, g_unk_71726e1fe0[3]);
        if (front_low && back_low && front_high && back_high) {
            const bool falling = self->actor->enemy_movement && fn_71010cc3a4(self->actor->enemy_movement) == 4;
            const bool blocked = self->actor->enemy_movement && fn_7100979ef0(self->actor->enemy_movement);
            if (falling || (blocked | !self->IsInTunnel())) {
                front_low->SetMask(0);
                back_low->SetMask(0);
                back_high->SetMask(0);
                front_high->SetMask(0);
            } else if (reinterpret_cast<const f32*>(&fn_710002614c(&self->actor->transform))[2] > 0.0f) {
                back_low->SetMask(upright ? 0 : 8);
                front_low->SetMask(0);
                back_high->SetMask(upright ? 8 : 0);
                front_high->SetMask(0);
            } else {
                back_low->SetMask(0);
                front_low->SetMask(upright ? 0 : 8);
                back_high->SetMask(0);
                front_high->SetMask(upright ? 8 : 0);
            }
        }
    }

    UnkPlayerMovementCache* cache = TargetOf(self->actor)->cache;
    void* target = cache ? fn_71010d7a6c(cache) : nullptr;
    const bool saw_target = self->sees_target;
    self->sees_target = self->state != 3 && self->sight.enabled && !self->blind_reasons.Any() &&
                        self->actor->animation && !fn_710117b348(self->actor->animation, fn_7100c78d04()) &&
                        fn_7100573a60(reinterpret_cast<UnkWatch_b0258w*>(&self->sight),
                                      static_cast<UnkWatchArg_b0258w*>(target), 1.0f, -1.0f);

    if (self->sees_target && self->sight.field_0x29 && !self->field_0x29f25 && !self->vf_0x7d8()) {
        UnkActor_l54fcd4* seen = TargetOf(self->actor);
        if (seen->field_0x288) {
            const base::math::Vector3 position = self->actor->GetPosition();
            const base::math::Vector3 target_position = TargetOf(self->actor)->GetPosition();
            const base::math::Vector3 delta(position.x - target_position.x, position.y - target_position.y,
                                            position.z - target_position.z);
            const f32 length = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
            UnkModel_l54fcd4* model = seen->model->model;
            base::math::UnkVector4D point = fn_710054b4b0(reinterpret_cast<UnkEmmyAI_l54b93c*>(self));
            point.w = 0.3f;
            const f32 scale = 1.0f / (length + 0.0001f);
            const base::math::Vector3 direction(delta.x * scale, delta.y * scale, delta.z * scale);
            for (u32 i = 0; i < model->MaterialCount(); ++i) {
                model->Material(i)->SetPoint(point);
                model->Material(i)->SetDirection(CVector4D{direction.x, direction.y, direction.z, 1.0f});
            }
        }
        return;
    }

    if (self->sees_target != saw_target) {
        UnkActor_l54fcd4* seen = TargetOf(self->actor);
        if (seen->field_0x288) {
            UnkModel_l54fcd4* model = seen->model->model;
            for (u32 i = 0; i < model->MaterialCount(); ++i) {
                model->Material(i)->SetPoint(CVector4D{0.0f, 0.0f, 0.0f, 1.0f});
                model->Material(i)->SetDirection(CVector4D{0.0f, 0.0f, 0.0f, 0.0f});
            }
        }
    }
}
