// CPoisonFlyDiveAttack's unit: aims the dive. A direction flatter than the tunable's angle is bent to that angle
// (kept only when the swept body hits nothing on the way), then the owner's navigation is sent a point target:
// the owner's position plus the dive's length along the direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassPoisonFlyAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CPoisonFlyDiveAttack.h"
#include "game/QueryCollisionTreeForTransformedShapeOverlaps.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU365.h"
#include "game_s2/UnkParams.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkBvhShape;
struct UnkBvhTree;

char* fn_7100633aa0(char* p0);
extern void* g_unk_7101a25b60[];

// The two sides the fly can face, picked by the way its model looks.
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164a35c;
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164a368;

struct UnkHitObject_l632aac : base::RefCounted {};

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_l632aac {
    UnkHitObject_l632aac* ptr;

    UnkHitRef_l632aac() : ptr(nullptr) {}
    ~UnkHitRef_l632aac() {
        if (UnkHitObject_l632aac* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l632aac& operator=(const UnkHitRef_l632aac& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkHitVec_l632aac {
    f32 x, y, z;

    UnkHitVec_l632aac(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l632aac& operator=(const UnkHitVec_l632aac& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two
// vectors and flags.
struct UnkHit_l632aac {
    UnkHitRef_l632aac object;
    UnkHitRef_l632aac field_0x8;
    s32 id;
    UnkHitVec_l632aac point;
    UnkHitVec_l632aac field_0x20;
    UnkHitVec_l632aac normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l632aac()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_l632aac& operator=(const UnkHit_l632aac& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkHit_l632aac) == 0x48, "UnkHit_l632aac layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_l632aac {
    void** vtable;
    UnkHit_l632aac hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l632aac(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l632aac() { vtable = g_unk_7101a20ed8 + 2; }
};

// The dive's tunables: how close the fly has to get, the flattest angle (degrees) and the length.
struct UnkPoisonFlyTunable_l631c90 : UnkTunable {
    u8 pad_0x8[0x2c];
    f32 radius;  // 0x34
    u8 pad_0x38[0xc];
    f32 min_angle;  // 0x44
    f32 length;     // 0x48
};

struct UnkPoisonFlyMovement_l631c90 {
    u8 pad_0x0[0x3cc];
    u32 layers;  // 0x3cc
};

struct UnkPoisonFlyOwner_l631c90 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    UnkPoisonFlyMovement_l631c90* movement;  // 0x218
    u8 pad_0x220[0x298 - 0x220];
    void* navigation;  // 0x298

    CVector3D Pos() const { return {transform.m[3], transform.m[7], transform.m[11]}; }
};

struct UnkPoisonFlyDiveAttack_l631c90 {
    u8 pad_0x0[8];
    UnkPoisonFlyOwner_l631c90* owner;
    u8 pad_0x10[0x38];
    CVector3D dir;  // 0x48: from the target to the fly
};

// CAIGotoPointNavigationState::SPointTarget: a point to go to.
struct UnkPointTarget_l631c90 {
    void** vtable;
    CVector3D point;

    explicit UnkPointTarget_l631c90(const CVector3D& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

struct UnkGotoPair_l631c90 {
    u64 first;
    u64 second;
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkGotoParams_l631c90 {
    void** vtable;
    Vector3 dir;         // 0x8
    bool has_direction;  // 0x14
    u8 pad_0x15[3];
    f32 radius;       // 0x18
    bool has_radius;  // 0x1c
    u8 pad_0x1d[3];
    void* context;             // 0x20
    char* (*callback)(char*);  // 0x28
    bool has_callback;         // 0x30
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38[4];
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[7];
    UnkGotoPair_l631c90 field_0x48;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    UnkGotoParams_l631c90() : dir(0.0f, 0.0f, 0.0f) {
        has_direction = false;
        has_radius = false;
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        value = base::reflection::refl_EmptyValue();
        field_0x58 = false;
        has_value = false;
        field_0x34 = 1;
        field_0x3d = true;
        field_0x3e = true;
        field_0x48 = UnkGotoPair_l631c90();
    }
    ~UnkGotoParams_l631c90() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};
static_assert(__builtin_offsetof(UnkGotoParams_l631c90, value) == 0x70, "layout");

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// The way the fly looks along x while it dives along `dir`: against it, or as its model stands when it dives
// straight down.
static inline Vector3 FacingSide(UnkPoisonFlyDiveAttack_l631c90* self, f32 dir_x) {
    Vector3 side(0.0f, 0.0f, 0.0f);
    if (dir_x + 1e-7f >= 0.0f && dir_x - 1e-7f <= 0.0f)
        side = fn_710002614c(&self->owner->transform).m[2] > 0.0f ? g_unk_710164a35c : g_unk_710164a368;
    else
        side.x = Sign(-dir_x);
    return side;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100631c90(void* attack) {
    auto* self = static_cast<UnkPoisonFlyDiveAttack_l631c90*>(attack);
    const auto& tunable = static_cast<const UnkPoisonFlyTunable_l631c90&>(g_tunable_char_class_poison_fly_ai_component);
    CVector3D dir = -self->dir;
    f32 length = tunable.length;
    f32 min_angle = tunable.min_angle * 0.017453292f;
    if (asinf(dir.y) < min_angle) {
        f32 bent_x = length * cosf(min_angle) * Sign(dir.x);
        f32 bent_y = length * sinf(min_angle);
        CVector3D bent = {bent_x, bent_y, 0.0f};
        UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
        UnkBvhTree* tree = sub ? static_cast<UnkBvhTree*>(sub->field_0x820) : nullptr;
        UnkPoisonFlyMovement_l631c90* movement = self->owner->movement;
        u32 layers = movement->layers;
        UnkSegmentQuery_l632aac query(self->owner->Pos());
        UnkShape* shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(movement));
        CVector2D delta;
        fn_710007b430(&delta, &bent);
        if (!fn_7100d5b720(tree, layers, reinterpret_cast<UnkBvhShape*>(shape), &delta, &query)) {
            CVector3D free_way = {bent.x, bent.y, bent.z};
            dir = Normalized(free_way);
        }
    }

    Vector3 side = FacingSide(self, dir.x);
    void* navigation = self->owner->navigation;
    UnkGotoParams_l631c90 params;
    UnkPointTarget_l631c90 target(self->owner->Pos() + dir * length);
    params.field_0x3d = false;
    params.field_0x3e = true;
    params.radius = tunable.radius;
    params.has_radius = true;
    params.dir = side;
    params.has_direction = true;
    params.has_value = true;
    params.SetValue(fn_7100701c54(), &target);
    params.context = self;
    params.callback = fn_7100633aa0;
    params.has_callback = true;
    fn_71006f4b0c(navigation, &params, 1);
}
