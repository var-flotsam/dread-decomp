// CPoisonFlyDiveAttack's unit: fn_7100631650, while the flag at +0x58 is set, keeps the owner at its distance
// from its target. When it is too close (or crowded by the registry's other actors) its navigation is sent a
// point away from the target, cut short where the swept body hits something; otherwise the owner is only
// turned towards the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCharClassPoisonFlyAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/QueryCollisionTreeForTransformedShapeOverlaps.h"
#include "game/UnkActor.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitObject_l632aac.h"
#include "game/UnkHitRef_l632aac.h"
#include "game/UnkHitVec_l632aac.h"
#include "game/UnkHit_l632aac.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU365.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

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
bool fn_710063ab04(UnkNearSelf_l63ab04* self, base::math::Vector3 pos, UnkNearEntity_l63ab04* ignore);

extern void* g_unk_7101a25b60[];
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164a35c;  // to the right
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164a368;  // to the left

// An entry of the registry: the offset from its target that the actor holds.
struct UnkOffsetEntry_l631650 {
    u8 pad_0x0[0x14];
    CVector3D offset;  // 0x14
};

// The dive tunables read here.
struct UnkPoisonFlyTunable_l631650 : UnkTunable {
    u8 pad_0x8[0x2c];
    f32 radius;         // 0x34
    f32 min_move;       // 0x38
    f32 back_distance;  // 0x3c
    f32 near_distance;  // 0x40
};
static_assert(__builtin_offsetof(UnkPoisonFlyTunable_l631650, near_distance) == 0x40, "layout");

struct UnkPoisonFlyMovement_l631650 {
    u8 pad_0x0[0x3cc];
    u32 layers;  // 0x3cc
};

// A direction as the kind-5 block carries it: three words (the floats' bits), as the unit's other
// sources see it.
struct UnkDiveDir_l6325d0 {
    u32 x;
    u32 y;
    u32 z;
};

// The kind-5 block (game_s2/UnkParams.h) carrying a direction.
struct UnkDiveParams_l6325d0 {
    void** vtable;
    UnkDiveDir_l6325d0 direction;  // 0x8
    bool has_direction;            // 0x14
    u8 pad_0x15[3];
    u32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;

    UnkDiveParams_l6325d0() {
        field_0x30 = false;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
        field_0x18 = 0;
        field_0x1c = true;
    }
};
static_assert(__builtin_offsetof(UnkDiveParams_l6325d0, kind) == 0x34, "UnkDiveParams_l6325d0 layout");

// CAIGotoPointNavigationState::SPointTarget: a point to go to.
struct UnkPointTarget_l631650 {
    void** vtable;
    CVector3D point;

    explicit UnkPointTarget_l631650(const CVector3D& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

struct UnkGotoPair_l631650 {
    u64 first;
    u64 second;
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkGotoParams_l631650 {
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
    UnkGotoPair_l631650 field_0x48;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    UnkGotoParams_l631650() {
        context = nullptr;
        callback = nullptr;
        has_radius = false;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        has_direction = false;
        field_0x34 = 1;
        has_callback = false;
        field_0x3c = false;
        field_0x48 = UnkGotoPair_l631650();
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        value = base::reflection::refl_EmptyValue();
        vtable = g_unk_7101a25b38 + 2;
        has_value = false;
    }
    ~UnkGotoParams_l631650() {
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
static_assert(__builtin_offsetof(UnkGotoParams_l631650, value) == 0x70, "layout");

struct UnkPoisonFlyDive_l631650 {
    u8 pad_0x0[8];
    UnkActor* owner;
    u8 pad_0x10[0x48];
    bool field_0x58;
};

static inline CVector3D Position(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

inline f32 Facing_l631650(const UnkActor* actor) {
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

static inline const UnkDiveDir_l6325d0& Words(const Vector3& direction) {
    return reinterpret_cast<const UnkDiveDir_l6325d0&>(direction);
}

// Hands the owner's +0x298 the direction to face.
static inline void Face(UnkPoisonFlyDive_l631650* self, UnkDiveDir_l6325d0 direction) {
    void* sink = self->owner->field_0x298;
    UnkDiveParams_l6325d0 params;
    params.direction = direction;
    params.has_direction = true;
    fn_71006f4b0c(sink, &params, 1);
}

static inline CVector3D Scaled(const CVector3D& v, f32 s) {
    CVector3D result = {v.x * s, v.y * s, v.z * s};
    return result;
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
                         UnkNearestHitQuery<UnkHit_l632aac>* query) {
    CVector2D delta;
    fn_710007b430(&delta, &step);
    return fn_7100d5b720(tree, layers, reinterpret_cast<UnkBvhShape*>(shape), &delta, query);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100631650(UnkPoisonFlyDive_l631650* self) {
    if (!self->field_0x58)
        return;

    const UnkActor* target = fn_7100d7c990(self->owner);
    const CVector3D targetPosition = Position(target);
    CVector3D step = targetPosition - Position(self->owner);
    const CVector3D toTarget = step;
    u8* registry = DiveRegistry();
    const f32 radius = self->owner->field_0x37c;
    const f32 distanceSq = LengthSq(step);
    const UnkPoisonFlyTunable_l631650& tunable =
        static_cast<const UnkPoisonFlyTunable_l631650&>(g_tunable_char_class_poison_fly_ai_component);
    const f32 back = tunable.back_distance;
    const f32 near = tunable.near_distance;
    const f32 backSq = back * back;
    const f32 nearestSq = fn_710063c10c(reinterpret_cast<UnkNearestRegistry_A4_b71*>(registry),
                                          reinterpret_cast<const UnkNearestActor_A4_b71*>(self->owner));
    const UnkOffsetEntry_l631650* entry = reinterpret_cast<const UnkOffsetEntry_l631650*>(
        fn_710063b770(reinterpret_cast<UnkUnit958List*>(registry), self->owner));
    const bool taken = fn_710063ab04(reinterpret_cast<UnkNearSelf_l63ab04*>(registry),
                                     Vector3(targetPosition.x + entry->offset.x, targetPosition.y + entry->offset.y,
                                             targetPosition.z + entry->offset.z),
                                     reinterpret_cast<UnkNearEntity_l63ab04*>(self->owner));
    const f32 reach = radius * 2.0f;
    const bool sameSide = Facing_l631650(self->owner) * Facing_l631650(target) > 0.0f;
    const bool isNear = distanceSq < near * near;
    const bool closing = sameSide && isNear;
    if (!(distanceSq < backSq || nearestSq < reach * reach || closing || taken)) {
        const UnkActor* other = fn_7100d7c990(self->owner);
        Face(self, Words(other->field_0x44 - self->owner->field_0x44 > 0.0f ? g_unk_710164a35c : g_unk_710164a368));
        return;
    }
    const f32 inverse = 1.0f / (sqrtf(distanceSq) + 0.0001f);
    void* navigation = self->owner->field_0x298;
    const f32 minMove = tunable.min_move;
    UnkGotoParams_l631650 params;
    const CVector3D direction = Scaled(toTarget, inverse);
    const Vector3& side = direction.x > 0.0f ? g_unk_710164a35c : g_unk_710164a368;
    CVector3D point;
    CVector2D from;
    {
        const f32 x = self->owner->field_0x44;
        const f32 y = self->owner->field_0x54;
        const f32 z = self->owner->field_0x64;
        CVector3D position;
        const f32 off_x = direction.x * back;
        point.x = x - off_x;
        const f32 off_y = direction.y * back;
        point.y = y - off_y;
        const f32 off_z = direction.z * back;
        point.z = z - off_z;
        position.z = z;
        position.x = x;
        position.y = y;
        fn_710007b430(&from, &position);
    }
    const CVector3D start = To3D(from);
    step = point - start;
    self->field_0x58 = false;
    const f32 minMoveSq = minMove * minMove;
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkBvhTree* tree = sub ? static_cast<UnkBvhTree*>(sub->field_0x820) : nullptr;
    UnkPoisonFlyMovement_l631650* movement =
        static_cast<UnkPoisonFlyMovement_l631650*>(self->owner->field_0x218);
    const u32 layers = movement->layers;
    UnkNearestHitQuery<UnkHit_l632aac> query(Position(self->owner));
    if (Sweep(tree, layers, fn_7100976588(reinterpret_cast<UnkFlagged*>(movement)), step, &query)) {
        CVector2D hit;
        fn_710007b430(&hit, reinterpret_cast<const CVector3D*>(&query.hit.point));
        if (LengthSq(hit - from) < backSq) {
            Normalize(step);
            point = To3D(hit) - Scaled(step, self->owner->field_0x37c) * 2.0f;
        }
    }

    if (PlanarDistanceSq(from, point) >= minMoveSq) {
        params.field_0x3d = false;
        params.field_0x3e = true;
        const UnkPointTarget_l631650 pointTarget(point);
        params.radius = tunable.radius;
        params.has_radius = true;
        params.dir = side;
        params.has_direction = true;
        params.has_value = true;
        params.SetValue(fn_7100701c54(), &pointTarget);
        fn_71006f4b0c(navigation, &params, 1);
    }
}
