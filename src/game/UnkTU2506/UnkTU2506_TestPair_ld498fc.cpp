// Unit 2506: tests two collision shapes against each other: where the first moves, over the area it sweeps first, then
// where the shapes stand, then along the move; files each contact under both shapes, tells their handlers whether it
// is new, and notes that the two touch.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCountedArray.h"
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU55.h"
#include "game/UnkTargetArray_l9f0c34.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game_s2/UnkRefObject.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkDispatcher;
struct UnkEvent_d35cfc;
struct UnkGroupMap_ld481bc;
struct UnkOwner_ld47e48;
struct UnkOwner_ld48698;
struct UnkOwner_ld48914;
struct UnkPairRec_ovb0244;
struct UnkRec48_ovb0244;
struct UnkTargetSrc_b0244;

UnkWeakTarget* fn_710072bca8(void* owner);
bool fn_7100d47e48(UnkOwner_ld47e48* self, UnkWeakTarget* owner, UnkWeakTarget* target);
bool fn_7100d48698(UnkOwner_ld48698* self, UnkWeakTarget* owner, UnkWeakTarget* wanted);
void fn_7100d48914(UnkOwner_ld48914* self, UnkWeakTarget* owner, UnkWeakTarget* member);
void fn_7100d481bc(void* self, f32 value, UnkGroupMap_ld481bc* map, const UnkTargetSrc_b0244* src);
void fn_7100d4a740(UnkPairRec_ovb0244* self, UnkWeakTarget* first, UnkWeakTarget* second,
                   const UnkRec48_ovb0244* record, u32 a, u32 b);
UnkTargetArray_l9f0c34* fn_7100d4a544(UnkTargetArray_l9f0c34* self, const UnkTargetArray_l9f0c34* other);
s32 fn_7100d35cfc(UnkDispatcher* self, UnkEvent_d35cfc* event);
s32 fn_7100d35d98(UnkDispatcher* self, UnkEvent_d35cfc* event);

struct UnkBounds_ld47a40 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;

    UnkBounds_ld47a40(const UnkBounds_ld47a40& o) : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};

// The empty result (game/logic/collision/UnkColliderResult.h).
inline const UnkColliderResult& NoColliderResult() {
    static UnkColliderResult s_none;
    return s_none;
}

// A counted reference held by a contact.
struct UnkContactRef_ld498fc {
    UnkRefObject* object;

    ~UnkContactRef_ld498fc() {
        if (UnkRefObject* o = object) {
            if (--o->ref_count == 0)
                o->vf_0x10();
        }
    }
};

// Where two shapes touch: a target record (UnkTarget_l9f0c34) that lets go of its references.
#pragma pack(push, 4)
struct UnkContact_ld498fc {
    UnkContactRef_ld498fc refs[2];
    u32 words[13];  // 0x10
    u32 unk_0x44;

    UnkContact_ld498fc(const UnkContact_ld498fc& other) { fn_7100331c7c(this, &other); }
};
#pragma pack(pop)
static_assert(sizeof(UnkContact_ld498fc) == 0x48, "UnkContact_ld498fc layout");

// The same contact as the other shape sees it. The first argument is not passed.
UnkContact_ld498fc fn_7100d4a138(UnkNoArg self, const UnkContact_ld498fc& contact);

struct UnkContactList_ld498fc : base::UnkCountedArray<UnkContact_ld498fc, 16> {
    UnkContactList_ld498fc() { count = 0; }
    ~UnkContactList_ld498fc() { Clear(); }

    void Clear() {
        for (u64 i = 0; i < count; ++i)
            begin()[i].~UnkContact_ld498fc();
        count = 0;
    }
    void Add(const UnkContact_ld498fc& contact) {
        new (&begin()[count]) UnkContact_ld498fc(contact);
        ++count;
    }
    void Assign(const UnkContactList_ld498fc& other) {
        fn_7100d4a544(reinterpret_cast<UnkTargetArray_l9f0c34*>(this),
                      reinterpret_cast<const UnkTargetArray_l9f0c34*>(&other));
    }
};

// What the tests report to: the closest contact, or every contact, from an origin.
struct UnkClosestContact_ld498fc {
    void** vtable;
    UnkContact_ld498fc contact;  // 0x8
    bool found;                  // 0x50
    u32 field_0x54;
    Vector3 origin;  // 0x58
    u32 pad_0x64;
    u64 field_0x68;
};

struct UnkAllContacts_ld498fc {
    void** vtable;
    UnkContactList_ld498fc contacts;  // 0x8
    Vector3 origin;                   // 0x48c
};

struct UnkContactWorld_ld498fc {
    u8 pad_0x0[0xf0];
    u8 groups[0xb8];                    // 0xf0, by owner (UnkGroupMap_ld481bc)
    UnkClosestContact_ld498fc closest;  // 0x1a8
    UnkAllContacts_ld498fc all;         // 0x218

    void ClearAll() { all.contacts.Clear(); }
};
static_assert(__builtin_offsetof(UnkContactWorld_ld498fc, all.origin) == 0x6a4, "UnkContactWorld_ld498fc layout");

struct UnkTransform_ld498fc {
    f32 m[3][4];
};

// A shape in the collision world.
struct UnkCollider_ld498fc : ReflectedObject {
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 GetLayers();  // vf_0x58
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const UnkTransform_ld498fc* vf_0x70();
    virtual void vf_0x78();
    virtual const UnkTransform_ld498fc* vf_0x80();
    virtual const UnkTransform_ld498fc* vf_0x88();
    virtual void vf_0x90();
    virtual void UpdateBounds();  // vf_0x98

    u8 pad_0x8[0x8];
    ReflectedObject* owner;  // 0x10
    u8 pad_0x18[0x28];
    UnkBounds_ld47a40 bounds;  // 0x40
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60
    u8 pad_0x61[0x9];
    bool enabled;  // 0x6a
    bool moving;   // 0x6b

    const UnkBounds_ld47a40& Bounds() {
        if (dirty)
            UpdateBounds();
        return bounds;
    }
    UnkWeakTarget* Target() { return reinterpret_cast<UnkWeakTarget*>(this); }
    UnkDispatcher* Dispatcher() { return reinterpret_cast<UnkDispatcher*>(this); }
};
static_assert(__builtin_offsetof(UnkCollider_ld498fc, moving) == 0x6b, "UnkCollider_ld498fc layout");

// A contact between two shapes, with the masks each side was tested with.
struct UnkPair_ld498fc {
    UnkContactRef_ld498fc first;
    UnkContactRef_ld498fc second;
    u8 storage[sizeof(UnkContact_ld498fc)];  // 0x10
    u32 field_0x58;
    u32 field_0x5c;

    UnkPair_ld498fc(UnkCollider_ld498fc* a, UnkCollider_ld498fc* b, const UnkContact_ld498fc& contact, u32 mask,
                    u32 other_mask) {
        fn_7100d4a740(reinterpret_cast<UnkPairRec_ovb0244*>(this), a->Target(), b->Target(),
                      reinterpret_cast<const UnkRec48_ovb0244*>(&contact), mask, other_mask);
    }
    ~UnkPair_ld498fc() { reinterpret_cast<UnkContact_ld498fc*>(storage)->~UnkContact_ld498fc(); }
};
static_assert(sizeof(UnkPair_ld498fc) == 0x60, "UnkPair_ld498fc layout");

// The pair test's settings, held by reference as a capturing lambda would.
struct UnkPairTest_ld497b0 {
    UnkShape_ld47a40*& shape;
    u32& value;
    u32& layers;
    u16& flags;
    f32& time;
    const UnkBounds_ld47a40& bounds;
    UnkWorld_ld47a40* world;
};

static inline UnkCollider_ld498fc* AsCollider(UnkShape_ld47a40* shape) {
    return reinterpret_cast<UnkCollider_ld498fc*>(shape);
}

inline bool NearlyEqual_ld498fc(f32 a, f32 b, f32 margin) {
    return a - margin <= b && a + margin >= b;
}

inline bool IsZero_ld498fc(const CVector2D& v) {
    return NearlyEqual_ld498fc(v.x, 0.0f, 0.001f) && NearlyEqual_ld498fc(v.y, 0.0f, 0.001f);
}

// An area as four plain sides.
struct UnkArea_ld498fc {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

template <typename Area>
static inline bool Overlaps(const UnkBounds_ld47a40& a, const Area& b) {
    return a.max_x >= b.min_x && a.min_x <= b.max_x && a.max_y >= b.min_y && a.min_y <= b.max_y;
}

// Whether the shape belongs to an entity whose contacts are all kept.
static inline bool KeepsAllContacts(UnkCollider_ld498fc* shape) {
    ReflectedObject* owner = shape->owner;
    return owner && fn_710009d50c(owner->refl_GetDynamicClass(), fn_7100d70c20()) && fn_710072bca8(owner);
}

static inline CVector3D Translation(const UnkTransform_ld498fc* x) {
    CVector3D v;
    v.x = x->m[0][3];
    v.y = x->m[1][3];
    v.z = x->m[2][3];
    return v;
}

// The shape's move since its previous placement.
static inline void SetMove(CVector2D& move, UnkCollider_ld498fc* shape) {
    const CVector3D to = Translation(shape->vf_0x70());
    const CVector3D from = Translation(shape->vf_0x80());
    CVector3D delta;
    delta.x = to.x - from.x;
    delta.y = to.y - from.y;
    delta.z = to.z - from.z;
    fn_710007b444(&move, reinterpret_cast<const UnkVec3*>(&delta));
}

// Whether `shape` can touch `other`: a moving shape only when `other` lies in the area it swept to get where it is.
static inline bool CanTouch(UnkCollider_ld498fc* shape, UnkCollider_ld498fc* other, CVector2D& move) {
    if (!shape->moving)
        return true;
    SetMove(move, shape);
    if (IsZero_ld498fc(move))
        return true;
    const UnkBounds_ld47a40 at = shape->Bounds();
    const CVector2D step = move;
    const CVector2D old_min = {at.min_x - step.x, at.min_y - step.y};
    const CVector2D old_max = {at.max_x - step.x, at.max_y - step.y};
    UnkArea_ld498fc swept;
    swept.min_x = at.min_x < old_min.x ? at.min_x : old_min.x;
    swept.min_y = at.min_y < old_min.y ? at.min_y : old_min.y;
    swept.max_x = at.max_x > old_max.x ? at.max_x : old_max.x;
    swept.max_y = at.max_y > old_max.y ? at.max_y : old_max.y;
    return Overlaps(other->Bounds(), swept);
}

void fn_7100d498fc(UnkPairTest_ld497b0* test, UnkShape_ld47a40* shape) {
    UnkCollider_ld498fc* other = AsCollider(shape);
    if (!other || !other->enabled)
        return;
    auto* world = reinterpret_cast<UnkContactWorld_ld498fc*>(test->world);
    if (!(other->GetLayers() & test->value))
        return;
    if (AsCollider(test->shape) == other ||
        fn_7100d47e48(reinterpret_cast<UnkOwner_ld47e48*>(world), AsCollider(test->shape)->Target(), other->Target()))
        return;

    UnkColliderResult result = NoColliderResult();
    const UnkTransform_ld498fc* place = AsCollider(test->shape)->vf_0x88();
    const Vector3 origin(place->m[0][3], place->m[1][3], place->m[2][3]);
    UnkCollider_ld498fc* a = AsCollider(test->shape);
    UnkCollider_ld498fc* b = other;
    bool all = false;
    if (KeepsAllContacts(other)) {
        all = true;
    } else if (KeepsAllContacts(AsCollider(test->shape))) {
        a = other;
        b = AsCollider(test->shape);
        all = true;
    }
    void* contacts;
    if (all) {
        world->ClearAll();
        world->all.origin = origin;
        contacts = &world->all;
    } else {
        world->closest.found = false;
        world->closest.origin = origin;
        contacts = &world->closest;
    }

    CVector2D move = {0.0f, 0.0f};
    if (CanTouch(a, b, move)) {
        const UnkBounds_ld47a40& area = test->bounds;
        if (Overlaps(b->Bounds(), area))
            result.bits = fn_7100d5761c(a, b, test->layers, test->value, contacts, test->flags).bits;
        if (!(result.bits & 1) && !IsZero_ld498fc(move))
            result.bits = fn_7100d5823c(a, b, &move, test->layers, test->value, contacts, true).bits;
    }
    if (!(result.bits & 1))
        return;

    UnkContactList_ld498fc found;
    if (all)
        found.Assign(world->all.contacts);
    else
        found.Add(world->closest.contact);
    for (const UnkContact_ld498fc& contact : found) {
        const UnkContact_ld498fc flipped = fn_7100d4a138(UnkNoArg(), contact);
        UnkPair_ld498fc pair(a, b, contact, test->layers, test->value);
        UnkPair_ld498fc back(b, a, flipped, test->value, test->layers);
        if (fn_7100d48698(reinterpret_cast<UnkOwner_ld48698*>(world), a->Target(), b->Target())) {
            fn_7100d35d98(a->Dispatcher(), reinterpret_cast<UnkEvent_d35cfc*>(&pair));
            fn_7100d35d98(b->Dispatcher(), reinterpret_cast<UnkEvent_d35cfc*>(&back));
        } else {
            fn_7100d35cfc(a->Dispatcher(), reinterpret_cast<UnkEvent_d35cfc*>(&pair));
            fn_7100d35cfc(b->Dispatcher(), reinterpret_cast<UnkEvent_d35cfc*>(&back));
        }
        const f32 time = test->time;
        auto* groups = reinterpret_cast<UnkGroupMap_ld481bc*>(world->groups);
        fn_7100d481bc(world, time, groups, reinterpret_cast<const UnkTargetSrc_b0244*>(&pair));
        fn_7100d481bc(world, time, groups, reinterpret_cast<const UnkTargetSrc_b0244*>(&back));
        fn_7100d48914(reinterpret_cast<UnkOwner_ld48914*>(world), a->Target(), b->Target());
        fn_7100d48914(reinterpret_cast<UnkOwner_ld48914*>(world), b->Target(), a->Target());
    }
}
