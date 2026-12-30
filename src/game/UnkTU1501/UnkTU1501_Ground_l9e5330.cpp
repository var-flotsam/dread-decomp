// build-flags: debug-info
// UnkTU1501 (CSamusMovement's unit): after a step of the body, finds the floor it stands on (or the magnet contact it
// keeps), swaps the crouched body for the standing one where there is room, and lands or leaves the ground.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <algorithm>

#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBreakableTileGroup.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkQueryTag_b50.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2508.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU363.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "reflected/CCharClassBorderUpTrack.h"
#include "reflected/CCharClassCheckFloorHitExtraDistanceTrack.h"
#include "reflected/CCharClassIgnoreFallEndTrack.h"
#include "reflected/CCharClassLinkToFloorTrack.h"
#include "reflected/CCharClassMeleeSkippableTrack.h"
#include "reflected/CCharClassSetOnFloorTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkBreakableTile;
struct UnkCharacterMovementHit_ovb0021;
struct UnkCharacterMovement_ovb0021;
struct UnkContact_l9e6684;
struct UnkContactSet_l9e6454;
struct UnkContact_ovb0048;
struct UnkHolderArg_l0d9774;
struct UnkMoveContactState_ovb0021;
struct UnkMoveHitList_ovb0021;
struct UnkMovement_l9e6454;
struct UnkMovement_l9e6b00;
struct UnkRefHolder_l0d9774;
struct UnkSamusMovement_l9e6684;
struct UnkShape_l9e6454;
struct UnkStep_l9e6b00;
struct UnkWeakTarget;

// The collider a hit is against.
struct UnkHitCollider_l9e5330 {
    void** vtable;
    u8 pad_0x8[0x8];
    base::reflection::ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x6a - 0x18];
    bool field_0x6a;

    u32 vf_0x58() { return reinterpret_cast<u32 (*)(UnkHitCollider_l9e5330*)>(vtable[0x58 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkHitCollider_l9e5330, field_0x6a) == 0x6a, "layout");

struct UnkHitObject_l9e5330 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;                     // 0x8
    UnkHitCollider_l9e5330* collider;  // 0x10
};

// A counted reference to the object hit, assigned out of line.
struct UnkHitRef_l9e5330 {
    UnkHitObject_l9e5330* ptr;

    UnkHitRef_l9e5330() : ptr(nullptr) {}
    ~UnkHitRef_l9e5330() {
        if (UnkHitObject_l9e5330* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkHitRef_l9e5330& operator=(const UnkHitRef_l9e5330& other) asm("fn_71002a5d1c");

    UnkHitCollider_l9e5330* Get() const { return ptr ? ptr->collider : nullptr; }
    bool IsValid() const { return ptr && ptr->collider; }
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two normals and flags.
struct UnkHit_l9e5330 {
    UnkHitRef_l9e5330 object;
    UnkHitRef_l9e5330 field_0x8;
    s32 id;              // 0x10
    Vector3 point;       // 0x14
    Vector3 normal;      // 0x20
    Vector3 field_0x2c;  // the surface's own normal
    f32 fraction;        // 0x38: how far along the sweep the hit is
    u32 flags;
    u32 field_0x40;

    UnkHit_l9e5330()
        : id(-1), point(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x2c(0.0f, 0.0f, 0.0f), fraction(0.0f),
          flags(0), field_0x40(0) {}
    UnkHit_l9e5330& operator=(const UnkHit_l9e5330& o) {
        if (&o == this)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        normal = o.normal;
        field_0x2c = o.field_0x2c;
        fraction = o.fraction;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkHit_l9e5330) == 0x48, "");

struct UnkHitList_l9e5330 {
    UnkHit_l9e5330* data;
    u64 count;
};

// The hits kept for later, up to 32.
struct UnkKeptHits_l9e5330 {
    struct Slot {
        u8 data[0x48];
    };
    u32 count;
    u8 storage[32 * sizeof(Slot)];  // 0x4, the entries, constructed as they are added

    Slot* data() { return reinterpret_cast<Slot*>(storage); }
    void Add(const UnkHit_l9e5330& hit) {
        if (count < 32) {
            fn_7100331c7c(&data()[count], &hit);
            ++count;
        }
    }
};

struct UnkBounds_l9e5330 {
    CVector3D min;
    CVector3D max;
};
struct UnkCollisionShape_l9e5330 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();  // vf_0x18
    virtual void vf_0x20();
    virtual UnkBounds_l9e5330 GetBounds(const void* transform);  // vf_0x28
    u8 transform[0xa0];  // 0x8
    CVector2D offset;    // 0xa8
    CVector2D size;      // 0xb0

    UnkBounds_l9e5330 GetBounds() { return GetBounds(transform); }
};
static_assert(__builtin_offsetof(UnkCollisionShape_l9e5330, offset) == 0xa8, "layout");

struct UnkBody_l9e5330 {
    u8 pad_0x0[0x18];
    u64 id;  // 0x18
    u8 pad_0x20[0x158 - 0x20];
    UnkCollisionShape_l9e5330* shape;  // 0x158
};

// The step's settings: how many substeps it has and the layers it meets.
struct UnkContext_l9e5330 {
    u32 count;
    u8 pad_0x4[0x70 - 0x4];
    u32 mask;  // 0x70
};

struct UnkStart_l9e5330 {
    u32 field_0x0;
    Vector3 position;  // 0x4
};

struct UnkMotion_l9e5330 {
    u8 pad_0x0[0x28];
    Vector3 direction;  // 0x28
};

// Where the step has got the body.
struct UnkStep_l9e5330 {
    u8 pad_0x0[0x8];
    UnkBody_l9e5330* body;  // 0x8
    u32 index;              // 0x10
    Vector3 field_0x14;
    Vector3 field_0x20;
    Vector3 velocity;  // 0x2c
    Vector3 position;  // 0x38
    u8 pad_0x44[0x50 - 0x44];
    f32 time_left;  // 0x50
    u8 pad_0x54[0x960 - 0x54];
    UnkHit_l9e5330 ledge;  // 0x960

    void Stop() {
        field_0x14 = Vector3(0.0f, 0.0f, 0.0f);
        field_0x20 = Vector3(0.0f, 0.0f, 0.0f);
        velocity = Vector3(0.0f, 0.0f, 0.0f);
    }
};
static_assert(__builtin_offsetof(UnkStep_l9e5330, ledge) == 0x960, "layout");

struct UnkState_l9e5330 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkInput_l9e5330 {
    u8 pad_0x0[0x118];
    f32 field_0x118;
};

struct UnkOwner_l9e5330 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    UnkInput_l9e5330* input;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2e0 - 0x228];
    UnkAbilitySet* abilities;  // 0x2e0
};

// What a movement does with a surface.
struct UnkSurface_l9e5330 {
    enum : u32 { kSolid = 1, kPassable = 4 };
    u32 flags;

    UnkSurface_l9e5330(const UnkSurface_l9e5330& other);
    bool Breaks() const { return (flags & (kSolid | kPassable)) == kSolid; }
};

// The distance to an edge, constructed by fn_71002878dc and destroyed by fn_7100287954.
struct UnkProbe_l9e5330 {
    u8 pad_0x0[0xc];
    f32 distance;  // 0xc

    UnkProbe_l9e5330() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkProbe_l9e5330() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};

struct UnkMovement_l9e5330 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkOwner_l9e5330* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool falling;  // 0xf9
    u8 pad_0xfa[0x128 - 0xfa];
    UnkHit_l9e5330 floor;  // 0x128
    u8 pad_0x170[0x178 - 0x170];
    UnkHit_l9e5330 contact;  // 0x178
    u8 pad_0x1c0[0x3a8 - 0x1c0];
    bool grounded;  // 0x3a8
    u8 pad_0x3a9[0x3c8 - 0x3a9];
    u32 body_mask;  // 0x3c8
    u32 field_0x3cc;
    u32 floor_mask;  // 0x3d0
    u8 pad_0x3d4[0x6f4 - 0x3d4];
    bool field_0x6f4;
    u8 pad_0x6f5[0x2330 - 0x6f5];
    f32 field_0x2330;
    f32 field_0x2334;
    u8 pad_0x2338[0x23d8 - 0x2338];
    UnkKeptHits_l9e5330 kept;  // 0x23d8
    u8 pad_0x2cdc[0x2d08 - 0x2cdc];
    UnkState_l9e5330* state;  // 0x2d08
    u8 pad_0x2d10[0x35d0 - 0x2d10];
    char magnet[0x3c30 - 0x35d0];  // 0x35d0
    char field_0x3c30[0x51ac - 0x3c30];
    f32 field_0x51ac;
    u8 pad_0x51b0[0x51d8 - 0x51b0];
    UnkHit_l9e5330 grip;  // 0x51d8

    Vector3 vf_0x198(f32 distance, const Vector3* from, bool* found, void* arg) {
        return reinterpret_cast<Vector3 (*)(UnkMovement_l9e5330*, f32, const Vector3*, bool*, void*)>(
            vtable[0x198 / 8])(this, distance, from, found, arg);
    }
    void vf_0x200(Vector3* at, Vector3* offset, u32 mask, UnkCollisionShape_l9e5330* shape, s32 flags) {
        reinterpret_cast<void (*)(UnkMovement_l9e5330*, Vector3*, Vector3*, u32, UnkCollisionShape_l9e5330*, s32)>(
            vtable[0x200 / 8])(this, at, offset, mask, shape, flags);
    }
    void vf_0x218(const UnkHit_l9e5330* hit) {
        reinterpret_cast<void (*)(UnkMovement_l9e5330*, const UnkHit_l9e5330*)>(vtable[0x218 / 8])(this, hit);
    }
    void vf_0x220() { reinterpret_cast<void (*)(UnkMovement_l9e5330*)>(vtable[0x220 / 8])(this); }
    void vf_0x260() { reinterpret_cast<void (*)(UnkMovement_l9e5330*)>(vtable[0x260 / 8])(this); }
    void vf_0x298(UnkHit_l9e5330* hit, void* a1, void* a2, void* a3, void* a4, UnkStep_l9e5330* step) {
        reinterpret_cast<void (*)(UnkMovement_l9e5330*, UnkHit_l9e5330*, void*, void*, void*, void*, UnkStep_l9e5330*)>(
            vtable[0x298 / 8])(this, hit, a1, a2, a3, a4, step);
    }
    UnkBody_l9e5330* vf_0x2a8() {
        return reinterpret_cast<UnkBody_l9e5330* (*)(UnkMovement_l9e5330*)>(vtable[0x2a8 / 8])(this);
    }
    void vf_0x2b0(UnkBody_l9e5330* body) {
        reinterpret_cast<void (*)(UnkMovement_l9e5330*, UnkBody_l9e5330*)>(vtable[0x2b0 / 8])(this, body);
    }
    void vf_0x2b8() { reinterpret_cast<void (*)(UnkMovement_l9e5330*)>(vtable[0x2b8 / 8])(this); }
    void vf_0x2f0(const Vector3* from, bool arg, UnkProbe_l9e5330* front, bool* front_blocked, UnkProbe_l9e5330* back,
                  bool* back_blocked) {
        reinterpret_cast<void (*)(UnkMovement_l9e5330*, const Vector3*, bool, UnkProbe_l9e5330*, bool*,
                                  UnkProbe_l9e5330*, bool*)>(vtable[0x2f0 / 8])(this, from, arg, front, front_blocked,
                                                                                back, back_blocked);
    }
    UnkSurface_l9e5330 vf_0x3d8(const UnkHit_l9e5330* hit) {
        return reinterpret_cast<UnkSurface_l9e5330 (*)(UnkMovement_l9e5330*, const UnkHit_l9e5330*)>(
            vtable[0x3d8 / 8])(this, hit);
    }

    void SetFalling(bool value) {
        if (falling != value) {
            falling = value;
            vf_0x260();
        }
    }
    void SetGrounded(bool value) {
        if (grounded != value) {
            grounded = value;
            vf_0x2b8();
        }
    }
    void Set0x2330(f32 a, f32 b) {
        field_0x2330 = a;
        field_0x2334 = b;
    }
    bool InState(s32 kind) const { return state && state->kind == kind; }
};
static_assert(__builtin_offsetof(UnkMovement_l9e5330, contact) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9e5330, body_mask) == 0x3c8, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9e5330, state) == 0x2d08, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9e5330, grip) == 0x51d8, "layout");

struct UnkSettings_l9e5330 {
    u8 pad_0x0[0x40];
    f32 slope_speed;  // 0x40
    f32 ledge_speed;  // 0x44
    u8 pad_0x48[0x7c - 0x48];
    f32 field_0x7c;
};
static inline const UnkSettings_l9e5330& Settings() {
    return reinterpret_cast<const UnkSettings_l9e5330&>(g_tunable_samus_movement);
}

// The hit query the sweep fills.
struct UnkSweepQuery_l9e5330 {
    void** vtable;
    UnkHit_l9e5330 hit;
    bool field_0x50;

    UnkSweepQuery_l9e5330() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkSweepQuery_l9e5330() { vtable = g_unk_7101a20ed8 + 2; }
};

__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164b470;

void fn_7100977974(UnkCharacterMovementHit_ovb0021* self, UnkMoveHitList_ovb0021* hits, void*, void*, void*,
                   UnkMoveContactState_ovb0021* state);
void fn_7100979144(UnkCharacterMovement_ovb0021* self, UnkWeakTarget* target, f32 time);
bool fn_71009794ac(char* p0, char* p1);
bool fn_710097e3f4(char* p0);
u32 fn_710099cbe8(char* p0);
bool fn_71009e6454(UnkMovement_l9e6454* self, const UnkShape_l9e6454* shape, UnkContactSet_l9e6454* set, bool flag,
                   f32* side);
bool fn_71009e6684(UnkSamusMovement_l9e6684* self, UnkQueryTag_b50 unused, const UnkContact_l9e6684* contact);
bool fn_71009e69c4(UnkMove_b152* self);
bool fn_71009e6b00(UnkMovement_l9e6b00* self, UnkStep_l9e6b00* step);
void fn_7100c9fe00(UnkBreakableTile* self, s32 kind, s32 mode, bool flag, bool force);
char* fn_7100d60010(char* p0, char* p1, char* p2);
base::math::Vector3 fn_71010d252c(bool flag, const UnkContact_ovb0048* contact);
bool fn_71010d9774(UnkRefHolder_l0d9774* self, UnkHolderArg_l0d9774* arg, bool flag);
void fn_71010db764(char* p0);

// A capsule's offset and dimensions.
struct UnkCapsuleSize_l9e5330 {
    f32 x, y;
    f32 half_length;
    f32 radius;
};

// A capsule collision shape (0xc0 bytes) placed as another shape is.
struct UnkCapsule_l9e5330 {
    u8 data[0xc0];

    UnkCapsule_l9e5330(const void* transform, const UnkCapsuleSize_l9e5330& size) {
        fn_7100d60010(reinterpret_cast<char*>(this), static_cast<char*>(const_cast<void*>(transform)),
                      reinterpret_cast<char*>(const_cast<UnkCapsuleSize_l9e5330*>(&size)));
    }
    ~UnkCapsule_l9e5330() { fn_7100d6006c(this); }
};

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline f32 Larger(f32 a, f32 b) {
    return a > b ? a : b;
}

static inline f32 Smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

static inline base::reflection::ReflectedObject* CastTo(base::reflection::ReflectedObject* object,
                                                        const base::reflection::CClass* (*cls)()) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), cls()) ? object : nullptr;
}

// Whether a surface is a slope of about 45 degrees.
static inline bool IsSlope(const Vector3& normal) {
    return normal.y > 0.0f && IsNear(fabsf(normal.x), normal.y);
}

static inline bool IsAuraActive(const UnkMovement_l9e5330* self) {
    UnkAbilitySet* abilities = self->owner->abilities;
    if (!abilities)
        return false;
    base::reflection::ReflectedObject* aura = CastTo(
        reinterpret_cast<base::reflection::ReflectedObject*>(fn_71003013ec(abilities, fn_7100308c74())), fn_7100306914);
    return aura && fn_7100309568(reinterpret_cast<UnkAbility*>(aura)) - 3 < 4;
}

// Whether a contact is with something that still holds the body: not a tile group whose tile there is gone.
static inline bool Holds(UnkHit_l9e5330& contact) {
    UnkHitCollider_l9e5330* collider = contact.object.ptr->collider;
    if (!collider->field_0x6a)
        return false;
    base::reflection::ReflectedObject* group = CastTo(collider->component, fn_7100ca0484);
    return !group || fn_7100ca2048(group, &contact.point, 1) != nullptr;
}

static inline bool Sweep(UnkTree* tree, u32 mask, UnkCollisionShape_l9e5330* shape, const UnkMatrix44_7100078c9c& xf,
                         const CVector2D& delta, UnkSweepQuery_l9e5330* query) {
    return SweepShapeAgainstCollisionTree(tree, mask, reinterpret_cast<UnkShape*>(shape),
                                          reinterpret_cast<const UnkMtx44*>(&xf), reinterpret_cast<const Vec2*>(&delta),
                                          query, false);
}

static inline bool Overlaps(UnkTree* tree, u32 mask, UnkCapsule_l9e5330* shape, const UnkMatrix44_7100078c9c& xf) {
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(shape),
                                                         reinterpret_cast<const UnkMtx44*>(&xf), nullptr, 1);
}

void fn_71009e5330(UnkMovement_l9e5330* self, UnkHitList_l9e5330* hits, UnkContext_l9e5330* context,
                   UnkStart_l9e5330* start, UnkMotion_l9e5330* motion, UnkStep_l9e5330* step) {
    fn_7100977974(reinterpret_cast<UnkCharacterMovementHit_ovb0021*>(self),
                  reinterpret_cast<UnkMoveHitList_ovb0021*>(hits), context, start, motion,
                  reinterpret_cast<UnkMoveContactState_ovb0021*>(step));
    for (UnkHit_l9e5330* it = hits->data; it != hits->data + hits->count; ++it)
        self->kept.Add(*it);

    UnkBody_l9e5330* body = self->vf_0x2a8();
    if (step->ledge.object.IsValid()) {
        self->vf_0x218(&step->ledge);
        self->SetFalling(false);
    } else {
        self->vf_0x220();
    }

    const u32 index = step->index;
    const u32 count = context->count;
    UnkAnimationComponent* animation = self->owner->animation;

    UnkTrackQuery link = {CCharClassLinkToFloorTrack::refl_GetClass(), nullptr, -1.0f};
    f32 edge_distance = 0.0f;
    bool can_leave = true;
    if (animation) {
        const bool found = fn_710117b08c(animation, &link);
        const CCharClassLinkToFloorTrack* track = static_cast<const CCharClassLinkToFloorTrack*>(link.result);
        if (found && track) {
            edge_distance = std::max(track->fDistanceFromEdge, 38.5f);
            can_leave = false;
        }
    }

    UnkHit_l9e5330 hit;
    f32 floor_distance = 20.0f;
    UnkTrackQuery extra = {CCharClassCheckFloorHitExtraDistanceTrack::refl_GetClass(), nullptr, -1.0f};
    if (animation) {
        fn_710117b08c(animation, &extra);
        if (extra.result)
            floor_distance += static_cast<CCharClassCheckFloorHitExtraDistanceTrack*>(extra.result)->fExtraDistance;
    }

    const u32 mask = self->floor_mask;
    f32 height;
    if (self->InState(3))
        height = 10.0f;
    else
        height = step->body->shape->GetBounds().min.y - body->shape->GetBounds().min.y;
    const f32 probe_distance = height + (self->falling ? 0.001f : floor_distance);
    bool found = fn_7100977e50(reinterpret_cast<UnkCharacterMovement*>(step->body), -0.3f, probe_distance, 20.0f, 0.0f,
                               mask, reinterpret_cast<const CVector3D*>(&step->position), nullptr,
                               reinterpret_cast<UnkCollisionHit*>(&hit),
                               reinterpret_cast<const CVector3D*>(&g_unk_710164b470));

    if (edge_distance > 0.0f) {
        const Vector3 velocity = step->field_0x14 + step->field_0x20;
        if (!IsNear(LengthSq(velocity), 0.0f)) {
            const f32 side = Sign(velocity.x);
            UnkProbe_l9e5330 probe;
            bool blocked = false;
            const bool front = Sign(fn_710002614c(&self->owner->transform).m[2]) == side;
            UnkProbe_l9e5330* behind = front ? nullptr : &probe;
            UnkProbe_l9e5330* ahead = front ? &probe : nullptr;
            self->vf_0x2f0(&step->position, false, ahead, &blocked, behind, &blocked);
            if (!blocked && probe.distance < edge_distance)
                found = false;
        }
    }

    bool on_floor = found && hit.object.IsValid();
    const u32 next = index + 1;
    f32 slope;
    bool try_contact = true;
    bool landed = false;
    if ((self->InState(5) && fn_710099cbe8(self->magnet) == 3 && fn_710097e3f4(self->field_0x3c30)) ||
        fn_710099cbe8(self->magnet) == 2 || self->InState(13)) {
        slope = 0.0f;
    } else {
        slope = 0.0f;
        if ((next >= count || step->time_left <= 0.0f) && fn_71009e6454(reinterpret_cast<UnkMovement_l9e6454*>(self), reinterpret_cast<const UnkShape_l9e6454*>(start),
                          reinterpret_cast<UnkContactSet_l9e6454*>(step), on_floor, &slope)) {
            f32 speed;
            if (slope == Sign(step->velocity.x))
                speed = Larger(fabsf(step->velocity.x), fabsf(slope * Settings().slope_speed));
            else
                speed = Settings().slope_speed;
            step->velocity.x = slope * speed;
            self->Set0x2330(-slope * speed, 0.1f);
        }
        Vector3 normal;
        bool slides = false;
        if (on_floor) {
            if (fn_71009e6684(reinterpret_cast<UnkSamusMovement_l9e6684*>(self), UnkQueryTag_b50(),
                              reinterpret_cast<const UnkContact_l9e6684*>(&hit))) {
                normal = hit.field_0x2c;
                slides = true;
            }
        } else if (!self->InState(3)) {
            // In the air every surface hit has to be one; the last one's normal counts.
            slides = true;
            for (const UnkHit_l9e5330* it = hits->data; it != hits->data + hits->count; ++it) {
                normal = it->field_0x2c;
                if (!IsSlope(normal)) {
                    slides = false;
                    break;
                }
            }
            slides = slides && hits->count != 0;
        }
        if (slides) {
            step->velocity.x = Settings().ledge_speed * normal.x;
            step->velocity.y = Smaller(step->velocity.y, -Settings().ledge_speed);
            self->Set0x2330(-normal.x, 0.1f);
        } else if (on_floor) {
            try_contact = false;
            if (self->grounded || IsAuraActive(self) || Dot(hit.normal, motion->direction) >= 0.0f) {
                const UnkSurface_l9e5330 surface = self->vf_0x3d8(&hit);
                if (surface.Breaks()) {
                    if (probe_distance * hit.fraction <= 20.0f) {
                        UnkQueryObj* tile = fn_7100ca2048(
                            CastTo(hit.object.ptr->collider->component, fn_7100ca0484), &hit.point, 1);
                        if (tile && fn_7100c9e960(tile) == 7) {
                            fn_7100c9fe00(reinterpret_cast<UnkBreakableTile*>(tile), 0, 0, false, false);
                            self->field_0x51ac = Settings().field_0x7c;
                        }
                    }
                } else {
                    landed = true;
                }
            }
        }
    }

    if (try_contact && self->contact.object.IsValid() && !can_leave) {
        const bool holds = Holds(self->contact);
        if (self->contact.object.ptr->collider->vf_0x58() && holds) {
            step->position = start->position;
            step->Stop();
            self->vf_0x218(&self->contact);
            self->SetFalling(false);
            hit = self->contact;
            UnkTrackQuery melee = {CCharClassMeleeSkippableTrack::refl_GetClass(), nullptr, -1.0f};
            fn_710117b08c(self->owner->animation, &melee);
            if (melee.result && IsNear(self->owner->input->field_0x118, 0.0f))
                fn_7101178010(self->owner->animation, 0xf4061ff25a2163d6, false, melee.result->end);
            landed = true;
        }
    }

    if (landed && step->body->id == 0x1ef49968c98bbfb) {
        UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
        UnkTree* tree = scenario ? static_cast<UnkTree*>(scenario->field_0x820) : nullptr;
        // How far of `height` the body can go down, swept from 5 units above its place.
        f32 fraction = 0.0f;
        if (!step->ledge.object.IsValid()) {
            fraction = 1.0f;
            UnkSweepQuery_l9e5330 query;
            if (Sweep(tree, context->mask, step->body->shape,
                      BuildTranslationMatrixFromVec3(step->position + Vector3(0.0f, 5.0f, 0.0f)),
                      CVector2D{0.0f, -5.0f - height}, &query)) {
                const f32 margin = 5.0f / (height + 5.0f);
                f32 reached = query.hit.fraction;
                if (margin > 0.0f)
                    reached -= margin;
                fraction = (reached < 0.0f ? 0.0f : reached) / (1.0f - margin);
            }
        }
        Vector3 at = step->position;
        at.y += height * (1.0f - fraction);
        if (at.y + body->shape->GetBounds().min.y - hit.point.y <= floor_distance) {
            UnkCollisionShape_l9e5330* shape = body->shape;
            UnkCollisionShape_l9e5330* capsule = shape->GetKind() == 8 ? shape : nullptr;
            UnkCapsuleSize_l9e5330 size = {capsule->offset.x, capsule->offset.y, capsule->size.x, capsule->size.y};
            size.radius *= 0.99f;
            size.half_length *= 0.99f;
            UnkCapsule_l9e5330 room(capsule->transform, size);
            if (!Overlaps(tree, self->body_mask, &room, BuildTranslationMatrixFromVec3(at))) {
                step->position = at;
                step->body = body;
                self->vf_0x2b0(body);
            } else if (fn_71009794ac(reinterpret_cast<char*>(self), reinterpret_cast<char*>(&hit))) {
                fn_7100979144(reinterpret_cast<UnkCharacterMovement_ovb0021*>(self),
                              reinterpret_cast<UnkWeakTarget*>(hit.object.Get()), 0.5f);
                landed = false;
            } else {
                {
                    Vector3 back = start->position;
                    self->vf_0x200(&back, nullptr, self->body_mask, capsule, 5);
                    step->position = back;
                }
                step->Stop();
                step->body = body;
                self->vf_0x2b0(body);
            }
        } else {
            landed = false;
        }
    }

    if (!landed && fn_710117b348(self->owner->animation, CCharClassBorderUpTrack::refl_GetClass())) {
        hit = self->grip.object.IsValid() ? self->grip : self->contact;
        landed = hit.object.IsValid();
    }

    if (landed) {
        if (fn_710117b348(self->owner->animation, CCharClassSetOnFloorTrack::refl_GetClass())) {
            const Vector3 from = step->position;
            bool ok = false;
            const Vector3 at = self->vf_0x198(200.0f, &from, &ok, nullptr);
            if (ok)
                step->position = at;
        }
        if ((next >= count || step->time_left <= 0.0f) && !step->ledge.object.IsValid())
            self->vf_0x298(&hit, hits, context, start, motion, step);
        self->vf_0x218(&hit);
        self->SetGrounded(true);
        if ((next >= count || !self->field_0x6f4) &&
            !fn_710117b348(self->owner->animation, CCharClassIgnoreFallEndTrack::refl_GetClass())) {
            const Vector3 axis = fn_71010d252c(self->falling, reinterpret_cast<const UnkContact_ovb0048*>(&self->floor));
            step->field_0x20 = fn_7100d4dce4(step->field_0x20, axis, 0.0f);
            step->velocity = fn_7100d4dce4(step->velocity, axis, 0.0f);
        }
        fn_71010d9774(reinterpret_cast<UnkRefHolder_l0d9774*>(self),
                      reinterpret_cast<UnkHolderArg_l0d9774*>(self->floor.object.Get()), false);
    } else {
        self->SetGrounded(false);
        self->SetFalling(true);
        self->vf_0x220();
        if (fn_71009e69c4(reinterpret_cast<UnkMove_b152*>(self)) &&
            fn_71009e6b00(reinterpret_cast<UnkMovement_l9e6b00*>(self), reinterpret_cast<UnkStep_l9e6b00*>(step)))
            step->Stop();
    }
    fn_71010db764(reinterpret_cast<char*>(self));
}
