// CPoisonFlyDiveAttack's unit: aims the dive. A direction too steep for the tunable's angle is bent to
// that angle (and kept only when the swept body hits nothing), then the owner's navigation is sent a
// point target (the owner's position plus the dive length along it). Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassPoisonFlyAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU365.h"
#include "game_s2/UnkParams.h"
#include "types.h"

extern "C" float asinf(float);
extern "C" float cosf(float);
extern "C" float sinf(float);

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CType;
using base::reflection::UnkReflValue;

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

struct UnkBvhTree;
struct UnkBvhShape;
bool fn_7100d5b720(UnkBvhTree* self, u32 layers, UnkBvhShape* shape, const CVector2D* delta, void* arg);

char* fn_7100633aa0(char* p0);

extern void* g_unk_7101a25b60[];
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a35c;
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a368;

// The dive tunables: the word handed on with the target, the steepest angle (degrees) and the length.
struct UnkPoisonFlyTunable_l631c90 : UnkTunable {
    u8 pad_0x8[0x2c];
    u32 field_0x34;
    u8 pad_0x38[0xc];
    f32 max_angle;  // 0x44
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
};

struct UnkPoisonFlyDiveAttack_l631c90 {
    u8 pad_0x0[8];
    UnkPoisonFlyOwner_l631c90* owner;
    u8 pad_0x10[0x38];
    CVector3D dir;  // 0x48
};

// CAIGotoPointNavigationState::SPointTarget: a point to go to.
struct UnkPointTarget_l631c90 {
    void** vtable;
    f32 x, y, z;

    UnkPointTarget_l631c90(f32 x_, f32 y_, f32 z_) : vtable(g_unk_7101a25b60 + 2), x(x_), y(y_), z(z_) {}
};

// The navigation parameter block of the vtable-0x7101a25b38 kind, carrying a reflected target.
struct UnkPointParams_l631c90 {
    void** vtable;
    CVector3D side;  // 0x8
    bool field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    void* callback_object;      // 0x20
    char* (*callback)(char*);   // 0x28
    bool has_callback;          // 0x30
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38[4];
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkPointParams_l631c90() {
        has_callback = false;
        value = base::reflection::refl_EmptyValue();
        callback_object = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        field_0x88 = false;
        kind = 1;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        field_0x3d = false;
        field_0x3e = true;
    }
    ~UnkPointParams_l631c90() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    void SetTarget(const UnkPointTarget_l631c90* target) {
        const CType* type = fn_7100701c54();
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(type) + 0x48) != nullptr
                             : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, target);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, target, false);
        }
    }
};

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline CVector3D Pos(const UnkPoisonFlyOwner_l631c90* owner) {
    return {owner->transform.m[3], owner->transform.m[7], owner->transform.m[11]};
}

void fn_7100631c90(UnkPoisonFlyDiveAttack_l631c90* self) {
    const UnkPoisonFlyTunable_l631c90& tunable = static_cast<const UnkPoisonFlyTunable_l631c90&>(g_tunable_char_class_poison_fly_ai_component);
    f32 dx = -self->dir.x;
    f32 dy = -self->dir.y;
    f32 dz = -self->dir.z;
    f32 max_angle = tunable.max_angle * 0.017453292f;
    f32 length = tunable.length;
    if (asinf(dy) < max_angle) {
        f32 bent_x = length * cosf(max_angle) * Sign(dx);
        f32 bent_y = length * sinf(max_angle);
        CVector3D bent = {bent_x, bent_y, 0.0f};
        UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
        UnkBvhTree* tree = sub ? static_cast<UnkBvhTree*>(sub->field_0x820) : nullptr;
        UnkPoisonFlyOwner_l631c90* owner = self->owner;
        UnkPoisonFlyMovement_l631c90* movement = owner->movement;
        u32 layers = movement->layers;
        UnkSegmentQuery_l632aac query(Pos(owner));
        UnkShape* shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(movement));
        CVector2D delta;
        fn_710007b430(&delta, &bent);
        if (!fn_7100d5b720(tree, layers, reinterpret_cast<UnkBvhShape*>(shape), &delta, &query)) {
            CVector3D free_dir = {bent.x, bent.y, bent.z};
            f32 inv = InvLengthEps(free_dir);
            dx = free_dir.x * inv;
            dy = free_dir.y * inv;
            dz = free_dir.z * inv;
        }
    }
    CVector3D side;
    if (dx + 1e-7f >= 0.0f && dx + -1e-7f <= 0.0f) {
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        side = m.m[2] > 0.0f ? g_unk_710164a35c : g_unk_710164a368;
    } else {
        side.x = Sign(-dx);
        side.y = 0.0f;
        side.z = 0.0f;
    }
    UnkPoisonFlyOwner_l631c90* owner = self->owner;
    void* navigation = owner->navigation;
    UnkPointParams_l631c90 params;
    UnkPointTarget_l631c90 target(length * dx + owner->transform.m[3], length * dy + owner->transform.m[7],
                                  length * dz + owner->transform.m[11]);
    params.field_0x18 = tunable.field_0x34;
    params.field_0x1c = true;
    params.side = side;
    params.field_0x14 = true;
    params.field_0x88 = true;
    params.SetTarget(&target);
    params.callback_object = self;
    params.callback = fn_7100633aa0;
    params.has_callback = true;
    fn_71006f4b0c(navigation, &params, 1);
}
