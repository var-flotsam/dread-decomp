// CPoisonFlyDiveAttack's unit: fn_7100631650, while the flag at +0x58 is set, keeps the owner at its distance
// from its target. When it is too close (or crowded by the registry's other actors) its navigation is sent a
// point away from the target, cut short where the swept body hits something; otherwise the owner is only
// turned towards the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCharClassPoisonFlyAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/QueryCollisionTreeForTransformedShapeOverlaps.h"
#include "game/UnkActor.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU365.h"
#include "game_s2/UnkParams.h"
#include "types.h"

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

// The registry of diving actors (UnkManager_71726af468 +0x80).
struct UnkNearestRegistry_A4_b71;
struct UnkNearestActor_A4_b71;
struct UnkUnit958List;
struct UnkUnit958Entry;
struct UnkNearSelf_l63ab04;
struct UnkNearEntity_l63ab04;
f32 fn_710063c10c(UnkNearestRegistry_A4_b71* self, const UnkNearestActor_A4_b71* ref);
UnkUnit958Entry* fn_710063b770(UnkUnit958List* self, void* key);
bool fn_710063ab04(UnkNearSelf_l63ab04* self, const CVector3D* pos, UnkNearEntity_l63ab04* ignore);

extern void* g_unk_7101a25b60[];
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a35c;  // to the right
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a368;  // to the left

namespace {

// An entry of the registry: the offset from its target that the actor holds.
struct UnkOffsetEntry_l631650 {
    u8 pad_0x0[0x14];
    CVector3D offset;  // 0x14
};

// The dive tunables read here.
struct UnkPoisonFlyTunable_l631650 : UnkTunable {
    u8 pad_0x8[0x2c];
    u32 field_0x34;
    f32 min_move;       // 0x38
    f32 back_distance;  // 0x3c
    f32 near_distance;  // 0x40
};
static_assert(__builtin_offsetof(UnkPoisonFlyTunable_l631650, near_distance) == 0x40, "UnkPoisonFlyTunable_l631650 layout");

struct UnkPoisonFlyMovement_l631650 {
    u8 pad_0x0[0x3cc];
    u32 layers;  // 0x3cc
};

// The kind-5 block (game_s2/UnkParams.h) carrying a direction.
struct UnkFaceParams_l631650 {
    void** vtable;
    CVector3D direction;  // 0x8
    bool has_direction;   // 0x14
    u8 pad_0x15[3];
    u32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    void* context;      // 0x20
    void* callback;     // 0x28
    bool has_callback;  // 0x30
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;

    UnkFaceParams_l631650() {
        kind = 5;
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        field_0x18 = 0;
        field_0x1c = true;
    }
};
static_assert(__builtin_offsetof(UnkFaceParams_l631650, kind) == 0x34, "UnkFaceParams_l631650 layout");

// CAIGotoPointNavigationState::SPointTarget: a point to go to.
struct UnkPointTarget_l631650 {
    void** vtable;
    CVector3D point;

    explicit UnkPointTarget_l631650(const CVector3D& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

// The navigation parameter block of the vtable-0x7101a25b38 kind, carrying a reflected target.
struct UnkGotoParams_l631650 {
    void** vtable;
    CVector3D side;  // 0x8
    bool field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    void* context;      // 0x20
    void* callback;     // 0x28
    bool has_callback;  // 0x30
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

    UnkGotoParams_l631650() {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
        field_0x14 = false;
        field_0x1c = false;
        kind = 1;
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        value = base::reflection::refl_EmptyValue();
        field_0x58 = false;
        field_0x88 = false;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
    }
    ~UnkGotoParams_l631650() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    void SetSide(const CVector3D& v) {
        side.x = v.x;
        side.y = v.y;
        side.z = v.z;
        field_0x14 = true;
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
static_assert(__builtin_offsetof(UnkGotoParams_l631650, value) == 0x70, "UnkGotoParams_l631650 layout");

}  // namespace

struct UnkPoisonFlyDive_l6325d0 {
    u8 pad_0x0[8];
    UnkActor* owner;
    u8 pad_0x10[0x48];
    bool field_0x58;
};

static inline CVector3D Position(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline f32 Facing(const UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)).m[2];
}

static inline CVector3D To3D(const CVector2D& v) {
    return {v.x, v.y, 0.0f};
}

static inline u8* DiveRegistry() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager->field_0x80;
}

// Turns an actor towards one side.
static inline void Face(void* navigation, const CVector3D& side) {
    UnkFaceParams_l631650 params;
    params.direction = side;
    params.has_direction = true;
    fn_71006f4b0c(navigation, &params, 1);
}

static inline void Normalize(CVector3D& v) {
    const f32 inv = InvLengthEps(v);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
}

// The squared distance in the plane from a projected point to a point.
static inline f32 PlanarDistanceSq(const CVector2D& from, const CVector3D& to) {
    CVector2D projected;
    fn_710007b430(&projected, &to);
    return LengthSq(from - projected);
}

// Sweeps the movement's shape along the step through the world.
static inline bool Sweep(UnkBvhTree* tree, u32 layers, UnkShape* shape, const CVector3D& step,
                         UnkSegmentQuery_l632aac* query) {
    CVector2D delta;
    fn_710007b430(&delta, &step);
    return fn_7100d5b720(tree, layers, reinterpret_cast<UnkBvhShape*>(shape), &delta, query);
}

void fn_7100631650(UnkPoisonFlyDive_l6325d0* self) {
    if (!self->field_0x58)
        return;

    const UnkActor* target = fn_7100d7c990(self->owner);
    const CVector3D targetPosition = Position(target);
    const CVector3D toTarget = targetPosition - Position(self->owner);
    CVector3D step = toTarget;
    u8* registry = DiveRegistry();
    const f32 radius = self->owner->field_0x37c;
    const UnkPoisonFlyTunable_l631650& tunable =
        static_cast<const UnkPoisonFlyTunable_l631650&>(g_tunable_char_class_poison_fly_ai_component);
    const f32 distanceSq = LengthSq(toTarget);
    const f32 back = tunable.back_distance;
    const f32 near = tunable.near_distance;
    const f32 backSq = back * back;
    const f32 nearestSq = fn_710063c10c(reinterpret_cast<UnkNearestRegistry_A4_b71*>(registry),
                                        reinterpret_cast<const UnkNearestActor_A4_b71*>(self->owner));
    const UnkOffsetEntry_l631650* entry = reinterpret_cast<const UnkOffsetEntry_l631650*>(
        fn_710063b770(reinterpret_cast<UnkUnit958List*>(registry), self->owner));
    const CVector3D place = targetPosition + entry->offset;
    const bool taken = fn_710063ab04(reinterpret_cast<UnkNearSelf_l63ab04*>(registry), &place,
                                     reinterpret_cast<UnkNearEntity_l63ab04*>(self->owner));
    const bool sameSide = Facing(self->owner) * Facing(target) > 0.0f;
    const bool isNear = distanceSq < near * near;
    const bool closing = isNear && sameSide;
    const f32 reach = radius * 2.0f;
    if (taken || distanceSq < backSq || nearestSq < reach * reach || closing) {
        const CVector3D direction = toTarget * (1.0f / (sqrtf(distanceSq) + 0.0001f));
        const f32 minMoveSq = tunable.min_move * tunable.min_move;
        void* navigation = self->owner->field_0x298;
        UnkGotoParams_l631650 params;
        CVector3D point;
        CVector2D from;
        const CVector3D& side = direction.x > 0.0f ? g_unk_710164a35c : g_unk_710164a368;
        {
            const CVector3D position = Position(self->owner);
            point = position - direction * back;
            fn_710007b430(&from, &position);
        }
        step = point - To3D(from);
        self->field_0x58 = false;

        UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
        UnkBvhTree* tree = sub ? static_cast<UnkBvhTree*>(sub->field_0x820) : nullptr;
        UnkPoisonFlyMovement_l631650* movement =
            static_cast<UnkPoisonFlyMovement_l631650*>(self->owner->field_0x218);
        const u32 layers = movement->layers;
        UnkSegmentQuery_l632aac query(Position(self->owner));
        if (Sweep(tree, layers, fn_7100976588(reinterpret_cast<UnkFlagged*>(movement)), step, &query)) {
            CVector2D hit;
            fn_710007b430(&hit, reinterpret_cast<const CVector3D*>(&query.hit.point));
            if (LengthSq(hit - from) < backSq) {
                Normalize(step);
                point = To3D(hit) - step * self->owner->field_0x37c * 2.0f;
            }
        }

        if (PlanarDistanceSq(from, point) >= minMoveSq) {
            params.field_0x3d = false;
            params.field_0x3e = true;
            const UnkPointTarget_l631650 pointTarget(point);
            params.field_0x18 = tunable.field_0x34;
            params.field_0x1c = true;
            params.SetSide(side);
            params.field_0x88 = true;
            params.SetValue(fn_7100701c54(), &pointTarget);
            fn_71006f4b0c(navigation, &params, 1);
        }
    } else {
        const UnkActor* other = fn_7100d7c990(self->owner);
        const UnkActor* owner = self->owner;
        Face(owner->field_0x298,
             other->field_0x44 - owner->field_0x44 > 0.0f ? g_unk_710164a35c : g_unk_710164a368);
    }
}
