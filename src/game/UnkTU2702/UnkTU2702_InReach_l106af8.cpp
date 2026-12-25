// Unit 2702 (hint CAIComponent): whether the AI, moving along its path, has its target within reach: by the
// distance from the path, or by the place on the path nearest the target and a circle or box ahead of it.
// Gives also the path edge and the point found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU55.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "reflected/CCharClassAIComponent.h"
#include "reflected/ENavigablePathType.h"
#include "types.h"
#include "game/GetPathSegmentEntryOrFallback.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkMtx44;
struct UnkShape;
struct UnkCollisionContainer_l864e34;
struct UnkFunction_l115fe8;
void fn_7101115fe8(UnkFunction_l115fe8* self, UnkFunction_l115fe8* other);
bool fn_7100864e34(UnkCollisionContainer_l864e34* self, u32 mask, UnkShape* shape, const UnkMtx44* xf, void* filter,
                   u32 flags);

// The path the AI follows: a 2D polygon (src/base/spatial/UnkPolygon2D.cpp).
struct UnkReachPath_l106af8 {
    CVector3D* vertices;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;
    f32 length;   // 0x28
    u8 closed;    // 0x2c
    bool dirty;   // 0x2d
    u64 bounds_min;  // 0x30, two floats
    u64 bounds_max;  // 0x38, two floats
    u32 state;       // 0x40

    UnkReachPath_l106af8(const UnkReachPath_l106af8& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(this), reinterpret_cast<const UnkPart0*>(&other));
        length = other.length;
        closed = other.closed;
        dirty = true;
        bounds_min = 0x7f7fffff7f7fffffull;
        bounds_max = 0xff7fffffff7fffffull;
        state = other.state;
    }
    ~UnkReachPath_l106af8() { reinterpret_cast<base::global::CRntVector<base::math::Vector3>*>(this)->Free(); }

    u32 EdgeCount() const {
        u32 n = count;
        bool open = closed == 0;
        return n - ((n != 0) & open);
    }
    const CVector2D& Point(u32 i) const { return *reinterpret_cast<const CVector2D*>(&vertices[i]); }
    // The end of edge `i`: the next vertex, or the first one after the last.
    const CVector2D& EdgeEnd(u32 i) const { return count - 1 == i ? Point(0) : Point(i + 1); }
    UnkSegment2D Edge(u32 i) const { return UnkSegment2D(Point(i), EdgeEnd(i)); }
};
static_assert(sizeof(UnkReachPath_l106af8) == 0x48, "UnkReachPath_l106af8 layout");

// The edge visitor of the reach test: the class's two cut settings and the path by value.
struct UnkReachVisitor_l106af8 {
    f32 max_segment_dot;
    f32 cut_distance;
    UnkReachPath_l106af8 path;

    UnkReachVisitor_l106af8(f32 max_segment_dot_, f32 cut_distance_, const UnkReachPath_l106af8& path_)
        : max_segment_dot(max_segment_dot_), cut_distance(cut_distance_), path(path_) {}
};

extern char g_unk_7101cb2648[] __attribute__((visibility("hidden")));

// std::function's holder of the visitor (vtable g_unk_7101cb2648).
struct UnkReachCallable_l106af8 {
    void* vtable;
    UnkReachVisitor_l106af8 visitor;

    explicit UnkReachCallable_l106af8(const UnkReachVisitor_l106af8& v) : vtable(g_unk_7101cb2648), visitor(v) {}
};
static_assert(sizeof(UnkReachCallable_l106af8) == 0x58, "UnkReachCallable_l106af8 layout");

struct UnkCallableBase_l106af8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkCallableBase_l106af8* dst);
    virtual void Destroy();
    virtual void DestroyDeallocate();
};

// A std::function made from the visitor, with its members spelled out.
struct UnkReachFunction_l106af8 {
    alignas(16) u8 buffer[0x20];
    UnkCallableBase_l106af8* callable;  // 0x20

    explicit UnkReachFunction_l106af8(UnkReachVisitor_l106af8 visitor) {
        callable = reinterpret_cast<UnkCallableBase_l106af8*>(new UnkReachCallable_l106af8(visitor));
    }
    ~UnkReachFunction_l106af8() {
        if (reinterpret_cast<void*>(callable) == buffer)
            callable->Destroy();
        else if (callable)
            callable->DestroyDeallocate();
    }
    void Swap(UnkEdgeVisitor& other) {
        fn_7101115fe8(reinterpret_cast<UnkFunction_l115fe8*>(this), reinterpret_cast<UnkFunction_l115fe8*>(&other));
    }
};

// std::function's assignment from the visitor.
static inline void SetVisitor(UnkEdgeVisitor& function, const UnkReachVisitor_l106af8& visitor) {
    UnkReachFunction_l106af8(visitor).Swap(function);
}

struct UnkReachBox_l106af8 {
    CVector3D min;
    CVector3D max;
};

// A movement's collision shape and where it is placed.
struct UnkReachShape_l106af8 {
    struct VTable {
        void* unk_0x0[5];
        UnkReachBox_l106af8 (*bounds)(UnkReachShape_l106af8* self, const void* xform);  // 0x28
    };
    VTable* vtable;
    u8 xform[0x40];  // 0x8
};

// A shape with where it is placed.
struct UnkPlacedShape_l106af8 {
    UnkReachShape_l106af8* shape;
    const void* xform;

    explicit UnkPlacedShape_l106af8(UnkReachShape_l106af8* s) : shape(s), xform(s->xform) {}
    UnkReachBox_l106af8 Bounds() const { return shape->vtable->bounds(shape, xform); }
};

struct UnkReachBody_l106af8 {
    u8 pad_0x0[0x158];
    UnkReachShape_l106af8* shape;  // 0x158
};

// A character movement: its two bodies, the first in use when it is set.
struct UnkReachMovement_l106af8 {
    u8 pad_0x0[0x3b8];
    UnkReachBody_l106af8* body;      // 0x3b8
    UnkReachBody_l106af8* override;  // 0x3c0

    UnkReachShape_l106af8* Shape() const {
        UnkReachBody_l106af8* b = override ? override : body;
        return b ? b->shape : nullptr;
    }
};

// The owner, with its size past the actor's shared members.
struct UnkReachOwner_l106af8 : UnkActor {
    f32 size;  // 0x380
};
static_assert(sizeof(UnkReachOwner_l106af8) == 0x388, "UnkReachOwner_l106af8 layout");

struct UnkReachAI_l106af8;
struct UnkReachVTable_l106af8 {
    void* unk_0x0[0x79];
    f32 (*half_width)(UnkReachAI_l106af8* self);  // 0x3c8
    void* unk_0x3d0[0x6d];
    void (*adjust_own_size)(UnkReachAI_l106af8* self, CVector3D* size);     // 0x738
    void (*adjust_target_size)(UnkReachAI_l106af8* self, CVector3D* size);  // 0x740
    void* unk_0x748;
    bool (*can_reach)(UnkReachAI_l106af8* self);    // 0x750
    bool (*other_reach)(UnkReachAI_l106af8* self);  // 0x758
};
static_assert(__builtin_offsetof(UnkReachVTable_l106af8, half_width) == 0x3c8, "layout");
static_assert(__builtin_offsetof(UnkReachVTable_l106af8, adjust_own_size) == 0x738, "layout");

struct UnkReachAI_l106af8 {
    UnkReachVTable_l106af8* vtable;
    u8 pad_0x8[0x28];
    UnkReachOwner_l106af8* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkReachPath_l106af8 path;  // 0x68
    u8 pad_0xb0[0x1560];
    CCharClassAIComponent* char_class;  // 0x1610
};
static_assert(__builtin_offsetof(UnkReachAI_l106af8, char_class) == 0x1610, "UnkReachAI_l106af8 layout");

// The bounds the player's movement keeps, updated when out of date.
struct UnkReachBounds_l106af8 {
    struct VTable {
        void* unk_0x0[0x13];
        void (*update)(UnkReachBounds_l106af8* self);  // 0x98
    };
    VTable* vtable;
    u8 pad_0x8[0x38];
    CVector2D min;  // 0x40
    CVector2D max;  // 0x48
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60

    CVector2D Center() {
        if (dirty)
            vtable->update(this);
        return (min + max) * 0.5f;
    }
};

// The actor's nav-mesh tracker (+0x1f8).
struct UnkReachTracked_l106af8 {
    struct VTable {
        void* unk_0x0[0x5b];
        UnkNavMeshHit (*hit)(UnkReachTracked_l106af8* self);  // 0x2d8
    };
    VTable* vtable;
};

// A rotated box on the stack.
struct UnkReachOBox_l106af8 {
    u8 body[0xd8];

    explicit UnkReachOBox_l106af8(const UnkRotatedShapeDesc_a48fe0& desc) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this), &desc);
    }
    ~UnkReachOBox_l106af8() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
};

// A 3D vector's x and y, as a temporary.
struct UnkReachPoint_l106af8 : CVector2D {
    explicit UnkReachPoint_l106af8(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline const CVector2D& AsVector(const UnkVec2Result& v) { return reinterpret_cast<const CVector2D&>(v); }

static inline CVector2D operator*(f32 s, const CVector2D& v) { return CVector2D{s * v.x, s * v.y}; }

// fn_710035e53c answers a bool, which its declaration (shared with other files) has as a u8.
static inline bool PathTest(UnkReachPath_l106af8* path) {
    return reinterpret_cast<bool (*)(char*)>(fn_710035e53c)(reinterpret_cast<char*>(path));
}

template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// Copies the vector word by word, as base::math::Vector3's assignment does.
static inline void Copy(CVector2D& to, const CVector2D& from) {
    reinterpret_cast<a_u32&>(to.x) = reinterpret_cast<const a_u32&>(from.x);
    reinterpret_cast<a_u32&>(to.y) = reinterpret_cast<const a_u32&>(from.y);
}

// The angle from `up` to `v`, in [0, 2 pi).
static inline f32 AngleFrom(const UnkVec2Result& v, const CVector2D& up) {
    f32 cosine = v.x * up.x + v.y * up.y;
    f32 upper = !(cosine >= 1.0f) ? cosine : 1.0f;
    bool above_min = !(cosine <= -1.0f);
    f32 angle = acosf(above_min ? upper : -1.0f);
    if (v.x * up.y + v.y * up.x > 0.0f)
        angle = 6.2831855f - angle;
    return angle;
}

// The matrix that moves by a vector.
struct UnkReachTranslation_l106af8 {
    f32 m[16];

    UnkReachTranslation_l106af8(f32 x, f32 y, f32 z) {
        for (int i = 0; i < 16; ++i)
            m[i] = 0.0f;
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
        m[3] = x;
        m[7] = y;
        m[11] = z;
    }
};

// The distance from `point` to the path's edges and the edge it is at.
static inline bool FindOnPath(UnkReachAI_l106af8* self, const CVector2D* point, f32& distance, s32& edge, f32 reach) {
    return fn_71001176e8(reinterpret_cast<UnkShakernautArea_b65a4*>(&self->path), point,
                         reinterpret_cast<u32*>(&distance), &edge, self->char_class->path_distance_mode, reach);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7101106af8(UnkReachAI_l106af8* self, bool* out_near, bool* out_reached, s32* out_edge, CVector2D* out_pos) {
    s32 edge = -1;
    CVector2D pos;
    fn_710007b430(&pos, AddressOf(Position(self->owner)));

    bool near;
    bool reached;
    if (UnkActor* target = fn_7100d7c990(self->owner)) {
        fn_710007b444(&pos, reinterpret_cast<const UnkVec3*>(AddressOf(Position(target))));
        if (self->path.EdgeCount() == 0) {
            near = true;
            reached = true;
        } else {
            near = false;
            reached = false;
            CVector3D target_pos = Position(target);
            UnkReachShape_l106af8* own_shape = nullptr;
            ReflectedObject* movement = static_cast<ReflectedObject*>(self->owner->field_0x1f0);
            if (movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100975b3c()))
                own_shape = reinterpret_cast<UnkReachMovement_l106af8*>(movement)->Shape();

            UnkPlacedShape_l106af8 own(own_shape);

            f32 reach = 0.0f;
            f32 height = 0.0f;
            f32 half_size = 0.0f;
            UnkReachMovement_l106af8* target_movement =
                reinterpret_cast<UnkReachMovement_l106af8*>(target->field_0x200);
            UnkPlacedShape_l106af8 other(target_movement ? target_movement->Shape() : nullptr);
            if (own.shape && other.shape) {
                UnkReachBox_l106af8 own_box = own.Bounds();
                CVector3D own_size = own_box.max - own_box.min;
                own_size.x = self->vtable->half_width(self) * 2.0f;
                UnkReachBox_l106af8 target_box = other.Bounds();
                CVector3D target_size = target_box.max - target_box.min;
                self->vtable->adjust_own_size(self, &own_size);
                self->vtable->adjust_target_size(self, &target_size);
                height = own_size.y + fn_7100977bec(reinterpret_cast<UnkFlagged*>(target_movement));
                reach = own_size.x * 0.5f + target_size.x * 0.5f;
                half_size = (own_size.x > own_size.y ? own_size.x : own_size.y) * 0.5f;
            }
            if (target->field_0x208 && fn_71009e12d0(target->field_0x208))
                height += self->char_class->hanging_target_extra_path_distance;

            if (self->char_class->eNavigablePathType == ENavigablePathType::GROUND) {
                f32 distance = FLT_MAX;
                if (FindOnPath(self, AddressOf(UnkReachPoint_l106af8(target_pos)), distance, edge, reach)) {
                    if (distance > height) {
                        if (UnkReachTracked_l106af8* tracked =
                                static_cast<UnkReachTracked_l106af8*>(target->field_0x1f8)) {
                            UnkNavMeshHit hit = tracked->vtable->hit(tracked);
                            f32 hit_distance = 0.0f;
                            bool found = FindOnPath(self, &hit.point, hit_distance, edge, reach);
                            reached = hit_distance <= reach && found && self->vtable->can_reach(self);
                        }
                    } else {
                        // On the path and no further from it than the height: within reach.
                        near = true;
                        reached = true;
                    }
                }
            } else if (self->char_class->eNavigablePathType == ENavigablePathType::STICKY) {
                reached = PathTest(&self->path);
                if (self->path.EdgeCount() != 0) {
                    UnkEdgeVisitor visit;
                    if (self->char_class->fReachableSegmentCutDistance > 0.0f) {
                        SetVisitor(visit, UnkReachVisitor_l106af8(self->char_class->fReachableMaxSegmentDotToCut,
                                                                  self->char_class->fReachableSegmentCutDistance,
                                                                  self->path));
                    }
                    f32 t = 0.0f;
                    Copy(pos, UnkReachPoint_l106af8(Position(self->owner)));
                    f32 distance = FLT_MAX;
                    fn_7100117f98(reinterpret_cast<const UnkPolygon2D*>(&self->path),
                                  AddressOf(UnkReachPoint_l106af8(target_pos)), &edge, &t, &pos, &distance, false,
                                  UnkPointFilter(), visit);
                    bool touching = false;
                    UnkCollisionContainer* own_container = self->owner->field_0x2a0;
                    UnkCollisionContainer* container = target->field_0x2a0;
                    if (own_container && container) {
                        UnkSegment2D segment = self->path.Edge(edge);
                        UnkVec2Result normal = fn_7100125e78(&segment);
                        const CVector2D& ahead = AsVector(normal);
                        if (self->char_class->bReachableUseRadius) {
                            f32 radius = half_size;
                            if (self->char_class->fTargetReachableRadius >= 0.0f)
                                radius = self->char_class->fTargetReachableRadius;
                            UnkReachPoint_l106af8 at(target_pos);
                            if (target->field_0x200) {
                                if (UnkReachBounds_l106af8* bounds =
                                        static_cast<UnkReachBounds_l106af8*>(fn_71010d7aac(target->field_0x200)))
                                    static_cast<CVector2D&>(at) = bounds->Center();
                            }
                            if (self->char_class->bTargetReachableRadiusIgnoreSegmentNormal ||
                                Dot(at - pos, ahead) > -0.001f) {
                                CVector2D center = pos + self->owner->size * ahead * 0.5f;
                                touching = !(LengthSq(at - center) > radius * radius);
                            }
                        } else {
                            f32 whole = half_size * 2.0f;
                            CVector2D size = {whole, whole};
                            if (self->char_class->fTargetReachableWidth >= 0.0f)
                                size.x = self->char_class->fTargetReachableWidth;
                            if (self->char_class->fTargetReachableHeight >= 0.0f)
                                size.y = self->char_class->fTargetReachableHeight;
                            CVector2D center = pos + ahead * size.y * 0.5f;
                            UnkVec2Result up = fn_7100125e78(&segment);
                            f32 angle = AngleFrom(up, CVector2D{0.0f, 1.0f});
                            UnkRotatedShapeDesc_a48fe0 desc;
                            Copy(desc.center, g_unk_7101647780);
                            desc.axis_x = {cosf(angle), sinf(angle)};
                            desc.axis_y = {-sinf(angle), cosf(angle)};
                            Copy(desc.size, size);
                            desc.angle = angle;
                            desc.field_0x24 = 0;
                            UnkReachOBox_l106af8 box(desc);
                            UnkReachTranslation_l106af8 xform(center.x + 0.0f, center.y + 0.0f, 0.0f);
                            touching = fn_7100864e34(
                                reinterpret_cast<UnkCollisionContainer_l864e34*>(container), 0x20,
                                reinterpret_cast<UnkShape*>(&box), reinterpret_cast<const UnkMtx44*>(&xform), nullptr,
                                0);
                        }
                        reached = reached || touching;
                    }
                    if (touching)
                        near = true;
                }
            } else {
                near = true;
                reached = true;
            }
        }
    } else {
        near = false;
        reached = false;
    }
    *out_near = near || (self->char_class->bCheckWeaponReachable && self->vtable->other_reach(self));
    *out_reached = reached;
    *out_edge = edge;
    Copy(*out_pos, pos);
}
