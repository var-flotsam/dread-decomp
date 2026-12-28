// CSamusMagnetGloveMovementState::CParams' unit (tools/tu_map.py unit 1466): looks for a magnet surface around the
// point and fills the request with it: which of the edges in reach she holds on to, whether it is a wall, a ceiling
// or a slope, where on it she hangs and what it belongs to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitArray_l9ebbd8.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/malloc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::math::operator+;
using base::reflection::ReflectedObject;

struct UnkMagnetPolygons_l9a755c;
UnkSegment2D fn_71009a755c(UnkNoArg, const UnkSegment2D* seg, UnkMagnetPolygons_l9a755c* polygons, const u32* handle,
                           const s32* surface);
char* fn_7100d61924(char* p0, char* p1);  // moves a circle by a 2D offset
extern CVector2D g_unk_710164b3b0 __attribute__((visibility("hidden")));
extern CVector2D g_unk_710164b3b8 __attribute__((visibility("hidden")));

struct UnkMagnetState_l9a64cc;
// Where on the fitted segment she hangs. The flags say how the point had to be moved to fit.
UnkVec2Result fn_71009a768c(UnkMagnetState_l9a64cc* self, const CVector2D* point, const UnkSegment2D* edge,
                            const UnkSegment2D* fitted, const s32* surface, bool* past_start, bool* past_end,
                            bool* fits);

enum : s32 {
    kWall = 0,
    kCeiling = 1,
    kSlope = 2,
    kNoSurface = 0x7fffffff,
};

// Up to N elements in place, their count first.
template <class T, u32 N>
struct UnkInlineVector_l9a64cc {
    u32 count;
    u8 storage[N * sizeof(T)];

    UnkInlineVector_l9a64cc() : count(0) {}
    UnkInlineVector_l9a64cc(UnkInlineVector_l9a64cc&& other) {
        __builtin_memcpy(storage, other.storage, other.count * sizeof(T));
        count = other.count;
        other.count = 0;
    }
    ~UnkInlineVector_l9a64cc() { count = 0; }

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
    T& operator[](u32 i) { return begin()[i]; }
    void Add(const T& value) {
        new (end()) T(value);
        ++count;
    }
};

typedef UnkInlineVector_l9a64cc<UnkHitEntry_l9ebbd8*, 4> UnkEdgeHits_l9a64cc;

// The hits by the edge they are on.
struct UnkHitsByEdge_l9a64cc : base::global::CRntSmallDictionary<u32, UnkEdgeHits_l9a64cc> {
    UnkHitsByEdge_l9a64cc() : CRntSmallDictionary(0xe) {}
    ~UnkHitsByEdge_l9a64cc() {
        Clear();
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }

    void Reserve(u32 new_capacity) {
        if (count >= new_capacity)
            return;
        UnkEdgeHits_l9a64cc* new_values =
            static_cast<UnkEdgeHits_l9a64cc*>(allocator->Allocate((u64)new_capacity * sizeof(*values), 8, flags));
        u32* new_keys = static_cast<u32*>(allocator->Allocate((u64)new_capacity * sizeof(*keys), 8, flags));
        if (UnkEdgeHits_l9a64cc* from = values) {
            UnkEdgeHits_l9a64cc* to = new_values;
            for (u32 i = 0; i < count; ++i, ++to, ++from) {
                new (to) UnkEdgeHits_l9a64cc(static_cast<UnkEdgeHits_l9a64cc&&>(*from));
                from->~UnkEdgeHits_l9a64cc();
            }
            allocator->Free(values);
        }
        if (keys) {
            __builtin_memcpy(new_keys, keys, (u64)count * sizeof(*keys));
            allocator->Free(keys);
        }
        values = new_values;
        keys = new_keys;
        capacity = new_capacity;
    }

    struct Iterator {
        UnkEdgeHits_l9a64cc* value;

        bool operator!=(const Iterator& other) const { return value != other.value; }
        UnkEdgeHits_l9a64cc& operator*() const { return *value; }
        Iterator& operator++() {
            ++value;
            return *this;
        }
    };

    Iterator begin() { return {values}; }
    Iterator end() { return {values + count}; }

    UnkEdgeHits_l9a64cc* Back() {
        UnkEdgeHits_l9a64cc* last = &values[count];
        return count ? last - 1 : values;
    }

    // Adds an empty entry under the key.
    UnkEdgeHits_l9a64cc* Add(const u32& key) {
        if (count == capacity)
            Reserve(capacity + step);
        u32* new_key = &keys[count];
        UnkEdgeHits_l9a64cc* new_value = &values[count];
        new (new_key) u32(key);
        new (new_value) UnkEdgeHits_l9a64cc();
        ++count;
        return Back();
    }
};

// Up to eight hits, collected by the query.
struct UnkHitList_l9a64cc {
    void** vtable;
    u32 count;
    u8 storage[8 * sizeof(UnkHitEntry_l9ebbd8)];  // 0xc

    UnkHitList_l9a64cc() : vtable(g_unk_7101a23478 + 2), count(0) {}
    ~UnkHitList_l9a64cc() {
        vtable = g_unk_7101a23478 + 2;
        for (u64 i = 0; i < count; ++i)
            begin()[i].~UnkHitEntry_l9ebbd8();
    }
    UnkHitEntry_l9ebbd8* begin() { return reinterpret_cast<UnkHitEntry_l9ebbd8*>(storage); }
    UnkHitEntry_l9ebbd8* end() { return begin() + count; }
};

// A circle around a point, the collision tree's query shape.
struct UnkCircle_l9a64cc {
    u8 storage[0xb0];

    UnkCircle_l9a64cc(const void* centre, f32 radius) { fn_7100d6169c(Shape(), centre, radius); }
    ~UnkCircle_l9a64cc() { fn_7100d61750(Shape()); }
    UnkLavaDropsShape_A2_b71* Shape() { return reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this); }
    void Move(CVector2D& offset) {
        fn_7100d61924(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&offset));
    }
    bool Query(UnkTree* tree, UnkHitList_l9a64cc* hits) {
        return QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x20000, reinterpret_cast<UnkShape*>(this),
                                                             reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), hits,
                                                             0);
    }
};

// A point in the plane the game is played in, from one in space.
struct UnkPlanePoint_l9a64cc : CVector2D {
    explicit UnkPlanePoint_l9a64cc(const CVector3D& v) { fn_710007b430(this, &v); }
    explicit UnkPlanePoint_l9a64cc(const UnkHitVec_ld5b268& v) {
        fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v));
    }
};

// A collision shape. Kind 0x10 is the one made of polygons.
struct UnkPolygonShape_l9a64cc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();  // 0x18
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual Vector3 GetOffset();  // 0x68
    u8 pad_0x8[0xa8 - 0x8];
    u8 polygons[8];  // 0xa8

    UnkSegment2D Edge(u32 handle) {
        return fn_710012436c(reinterpret_cast<UnkPolygonCollection2D*>(polygons), handle);
    }
};

struct UnkCollisionPart_l9a64cc : ReflectedObject {
    u8 pad_0x8[0x18 - 0x8];
    ReflectedObject* owner;  // 0x18
};

struct UnkCollider_l9a64cc : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const Matrix44& GetTransform();  // 0x70
    u8 pad_0x8[0x8];
    UnkCollisionPart_l9a64cc* component;  // 0x10
    u8 pad_0x18[0x158 - 0x18];
    UnkPolygonShape_l9a64cc* shape;  // 0x158
};

struct UnkMagnetOwner_l9a64cc {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38
    u8 pad_0x68[0x2a0 - 0x68];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x2e0 - 0x2a8];
    UnkAbilitySet* abilities;  // 0x2e0
    u8 pad_0x2e8[0x37c - 0x2e8];
    f32 reach;  // 0x37c

    Vector3 Position() const { return Vector3(transform[0][3], transform[1][3], transform[2][3]); }
};

struct UnkMagnetMovement_l9a64cc {
    void** vtable;
    u8 pad_0x8[0x10c - 0x8];
    CVector3D velocity;  // 0x10c
    f32 speed;           // 0x118
    u8 pad_0x11c[0x3cc - 0x11c];
    u32 mask;  // 0x3cc

    // Slot 64: whether the shape fits at the point.
    bool FitsAt(const Vector3* point, void* arg, u32 layers, UnkPolygonShape_l9a64cc* shape, u32 flags) {
        return reinterpret_cast<bool (*)(UnkMagnetMovement_l9a64cc*, const Vector3*, void*, u32,
                                         UnkPolygonShape_l9a64cc*, u32)>(vtable[0x200 / 8])(this, point, arg, layers,
                                                                                           shape, flags);
    }
};

struct UnkMagnetState_l9a64cc {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l9a64cc* owner;        // 0x30
    UnkMagnetMovement_l9a64cc* movement;  // 0x38
};

struct UnkMagnetRequest_l9a64cc {
    u8 pad_0x0[0x48];
    s32 surface;             // 0x48
    Vector3 point;           // 0x4c
    Vector3 normal;          // 0x58
    UnkSegment2D segment;    // 0x64
    u32 field_0x78;          // the edge's handle
    WeakHandle* entity;      // 0x80, what the surface belongs to
    WeakHandle* collider;    // 0x88
    Vector3 entity_position;  // 0x90
    bool at_end;             // 0x9c

    void SetSurface(s32 kind, const Vector3& direction) {
        normal = direction;
        surface = kind;
    }
};
static_assert(__builtin_offsetof(UnkMagnetRequest_l9a64cc, at_end) == 0x9c, "layout");

static inline UnkCollider_l9a64cc* ColliderOf(const UnkHitEntry_l9ebbd8* hit) {
    return static_cast<UnkCollider_l9a64cc*>(reinterpret_cast<WeakHandle*>(hit->object.ptr)->target);
}

static inline UnkPolygonShape_l9a64cc* PolygonsOf(const UnkHitEntry_l9ebbd8* hit) {
    UnkPolygonShape_l9a64cc* shape = ColliderOf(hit)->shape;
    return shape->GetKind() == 0x10 ? shape : nullptr;
}

inline CVector3D Sum_l9a64cc(const Vector3& a, const Vector3& b) {
    return CVector3D{a.x + b.x, a.y + b.y, a.z + b.z};
}

inline f32 Dot_l9a64cc(const CVector3D& a, const UnkHitVec_ld5b268& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline bool IsNear_l9a64cc(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline bool IsSameDirection(const UnkHitVec_ld5b268& a, const UnkHitVec_ld5b268& b) {
    return a.x - 0.001f <= b.x && a.x + 0.001f >= b.x && a.y - 0.001f <= b.y && a.y + 0.001f >= b.y &&
           a.z - 0.001f <= b.z && a.z + 0.001f >= b.z;
}

// Whether she is booster running, which is state 6 of the ability.
static inline bool IsSpeedBoosting(UnkMagnetOwner_l9a64cc* owner) {
    CAbility* ability = reinterpret_cast<CAbility*>(fn_71003012f8(owner->abilities, fn_710033b6a4()));
    return ability && fn_710009d50c(ability->GetClass(), fn_710033a31c()) && ability->State() == 6;
}

static inline s32 SurfaceKind(const CVector2D& normal) {
    if (IsNear_l9a64cc(fabsf(Dot(normal, CVector2D{1.0f, 0.0f})), 1.0f, 0.1f))
        return kWall;
    f32 down = Dot(normal, CVector2D{0.0f, -1.0f});
    if (IsNear_l9a64cc(down, 1.0f, 0.1f))
        return kCeiling;
    if (IsNear_l9a64cc(acosf(down), 0.78539819f, 0.1f))
        return kSlope;
    return kNoSurface;
}

inline Vector3 HangDirection(s32 surface, const UnkSegment2D& edge) {
    switch (surface) {
    case kWall:
    case kCeiling: {
        UnkVec2Result normal = fn_7100125e78(&edge);
        return Vector3(-normal.x, -normal.y, 0.0f);
    }
    case kSlope:
        return Vector3(0.0f, 1.0f, 0.0f);
    }
    return Vector3(0.0f, 0.0f, 0.0f);
}

// `offset` and `check_running` are flags.
bool fn_71009a64cc(UnkAirMoveState_B71a6* state, const UnkAirWords_B71a6* words, s32 offset,
                   UnkAirRequest_B71a6* req, s32 check_running) {
    UnkMagnetState_l9a64cc* self = reinterpret_cast<UnkMagnetState_l9a64cc*>(state);
    const CVector3D* position = reinterpret_cast<const CVector3D*>(words);
    UnkMagnetRequest_l9a64cc* request = reinterpret_cast<UnkMagnetRequest_l9a64cc*>(req);

    if ((check_running & 1) && fn_71009ebe04(reinterpret_cast<UnkSamusMovementB47*>(self->movement)))
        return false;
    if (IsSpeedBoosting(self->owner))
        return false;
    if (!g_unk_7101d47310->field_0x608)
        return false;

    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkHitList_l9a64cc hits;
    UnkCircle_l9a64cc reach(position, self->owner->reach * 1.1f);
    UnkCircle_l9a64cc close(position, 20.0f);
    if (offset & 1) {
        reach.Move(g_unk_710164b3b0);
        close.Move(g_unk_710164b3b8);
    }
    bool is_close = close.Query(tree, &hits);
    bool in_reach = reach.Query(tree, &hits);
    if (!is_close && !in_reach)
        return false;

    UnkHitsByEdge_l9a64cc by_edge;
    for (UnkHitEntry_l9ebbd8* hit = hits.begin(); hit != hits.end(); ++hit) {
        u32 handle = hit->id;
        UnkEdgeHits_l9a64cc* edge_hits = by_edge.Find(handle);
        if (edge_hits == by_edge.End())
            edge_hits = by_edge.Add(handle);
        edge_hits->Add(hit);
    }

    // One hit for each edge: several on one edge become their middle, with the normal turned around.
    UnkInlineVector_l9a64cc<UnkHitEntry_l9ebbd8*, 2> candidates;
    for (UnkEdgeHits_l9a64cc& edge : by_edge) {
        UnkHitEntry_l9ebbd8* first;
        if (edge.count != 1) {
            UnkHitVec_ld5b268 middle(0.0f, 0.0f, 0.0f);
            for (UnkHitEntry_l9ebbd8* hit : edge) {
                middle.x += hit->point.x;
                middle.y += hit->point.y;
                middle.z += hit->point.z;
            }
            f32 n = edge.count;
            first = edge[0];
            first->flags |= 0x28;
            first->point = UnkHitVec_ld5b268(middle.x / n, middle.y / n, middle.z / n);
            first->field_0x20 = UnkHitVec_ld5b268(-first->normal.x, -first->normal.y, -first->normal.z);
        } else {
            first = edge[0];
        }
        candidates.Add(first);
    }
    if (candidates.count == 0)
        return false;

    UnkPlanePoint_l9a64cc point(*position);
    UnkHitEntry_l9ebbd8* hit = nullptr;
    switch (candidates.count) {
    case 1:
        hit = candidates[0];
        break;
    case 2: {
        hit = candidates[0];
        UnkHitEntry_l9ebbd8* other = candidates[1];
        if (IsSameDirection(hit->normal, other->normal))
            break;
        // At a corner: the edge she is beside, or the one she moves more towards.
        UnkPolygonShape_l9a64cc* shape = PolygonsOf(hit);
        UnkPolygonShape_l9a64cc* other_shape = PolygonsOf(other);
        UnkSegment2D edge = shape->Edge(hit->id);
        UnkSegment2D other_edge = other_shape->Edge(other->id);
        bool beside = fn_7100126018(&edge, &point, nullptr, 0.0f);
        bool beside_other = fn_7100126018(&other_edge, &point, nullptr, 0.0f);
        if (beside && beside_other) {
            bool on = fn_7100125c64(&edge, &point, false, 1e-5f);
            bool on_other = fn_7100125c64(&other_edge, &point, false, 1e-5f);
            if (on != on_other)
                hit = on ? hit : other;
        } else if (beside && !beside_other) {
            break;
        } else if (beside_other && !beside) {
            hit = other;
        } else {
            UnkMagnetMovement_l9a64cc* movement = self->movement;
            f32 speed = movement->speed;
            if (speed <= 0.0f)
                return false;
            f32 inverse = 1.0f / speed;
            CVector3D dir = {inverse * movement->velocity.x, inverse * movement->velocity.y,
                             inverse * movement->velocity.z};
            f32 along = Dot_l9a64cc(dir, hit->normal);
            f32 along_other = Dot_l9a64cc(dir, other->normal);
            hit = fabsf(along) >= fabsf(along_other) ? hit : other;
        }
        break;
    }
    }

    UnkPolygonShape_l9a64cc* shape = PolygonsOf(hit);
    UnkSegment2D edge = shape->Edge(hit->id);
    {
        // The edge is given relative to the shape.
        const Matrix44& transform = ColliderOf(hit)->GetTransform();
        Vector3 origin(transform.m[3], transform.m[7], transform.m[11]);
        UnkPlanePoint_l9a64cc shape_position(Sum_l9a64cc(origin, shape->GetOffset()));
        edge.start = shape_position + edge.start;
        edge.end = shape_position + edge.end;
    }

    s32 surface = SurfaceKind(UnkPlanePoint_l9a64cc(hit->normal));
    if (surface == kNoSurface)
        return false;
    if (surface != kWall) {
        Vector3 at = self->owner->Position();
        if (Dot_l9a64cc(CVector3D{at.x - hit->point.x, at.y - hit->point.y, at.z - hit->point.z}, hit->normal) <= 0.0f)
            return false;
    }

    request->SetSurface(surface, HangDirection(surface, edge));
    {
        // The definition leaves its first parameter unread; this call passes the state in it.
        u32 handle = hit->id;
        UnkSegment2D fitted = reinterpret_cast<UnkSegment2D (*)(UnkMagnetState_l9a64cc*, const UnkSegment2D*,
                                                                UnkPolygonShape_l9a64cc*, const u32*, const s32*)>(
            fn_71009a755c)(self, &edge, shape, &handle, &surface);
        fn_7100125b44(&request->segment, &fitted);
    }

    bool past_start = false;
    bool past_end = false;
    bool fits = false;
    {
        const UnkVec2Result& hang =
            fn_71009a768c(self, &(const CVector2D&)UnkPlanePoint_l9a64cc(hit->point), &edge, &request->segment,
                          &surface, &past_start, &past_end, &fits);
        request->point.x = hang.x;
        request->point.y = hang.y;
        request->point.z = 0.0f;
    }
    request->at_end = past_start || past_end;

    if (!self->movement->FitsAt(
            &request->point, nullptr, self->movement->mask,
            reinterpret_cast<UnkCollider_l9a64cc*>(
                fn_71008640a4(self->owner->collision, &(const CStrId&)CStrId("CharacterNotSupported", true)))
                ->shape,
            3))
        return false;

    CVector2D hang_point;
    fn_710007b430(&hang_point, reinterpret_cast<const CVector3D*>(&request->point));
    if (!IsNear_l9a64cc(fn_7100125fbc(&request->segment), 0.0f, 0.001f)) {
        fn_71009a768c(self, &hang_point, &edge, &request->segment, &surface, &past_start, &past_end, &fits);
        if (!fits)
            return false;
    }

    UnkCollisionPart_l9a64cc* component = ColliderOf(hit)->component;
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        return false;
    if (!component->owner || !fn_710009d50c(component->owner->refl_GetDynamicClass(), fn_7100d70c20()))
        return false;
    AssignRef(&request->entity, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(component->owner)));
    AssignRef(&request->collider, GetWeakHandle(ColliderOf(hit)));
    request->entity_position = reinterpret_cast<UnkMagnetOwner_l9a64cc*>(request->entity->target)->Position();
    request->field_0x78 = hit->id;
    return true;
}
