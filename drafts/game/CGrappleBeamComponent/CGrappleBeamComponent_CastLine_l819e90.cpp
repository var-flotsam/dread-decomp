// CGrappleBeamComponent unit (tools/tu_map.py unit 1277): casts the beam along a segment. It goes through the hits
// in order, takes the first that is not passed through (a grapple point, or what the hit handler answers for) and
// stores the distance to it; with nothing struck at full reach it notes whether the beam should give up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGrappleBeamComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU315.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

extern void* g_unk_7101a75520[];

struct UnkGrappleBeam_l81bf14;
struct UnkGrappleContact_l81bf14;
struct UnkGrappleMessage_l81bf14;
struct UnkGrappleBeamHit_ovb0047;
struct UnkGrappleHitData_ovb0047;
struct UnkTargetHit_l81bb50;

struct UnkGrappleTarget_l81bb50 {
    u64 kind;
    ReflectedObject* point;
};

// What a hit struck: 0 no grapple point, 1 a grapple point, 2 the part of one the beam goes through.
UnkGrappleTarget_l81bb50 fn_710081bb50(UnkTargetHit_l81bb50* hit);
// Handles a hit; whether the beam ends there.
bool fn_710081bcd0(UnkGrappleBeamHit_ovb0047* self, void* a, void* b, UnkGrappleHitData_ovb0047* hit);
// Whether the grapple gives way to the struck point's owner.
bool fn_710081bf14(UnkGrappleBeam_l81bf14* self, const UnkGrappleContact_l81bf14* contact,
                   const UnkGrappleMessage_l81bf14* msg);

struct UnkBeamStruck_l819e90 {
    u32 kind;
    void* point;
};

struct UnkBeamShape_l819e90 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 vf_0x18();  // the shape's type
};

struct UnkBeamHitOwner_l819e90 {
    u8 pad_0x0[0x1b8];
    void* field_0x1b8;
};

struct UnkBeamCollider_l819e90 : ReflectedObject {
    u8 pad_0x8[0x10];
    void* actor;  // 0x18
    u8 pad_0x20[0x10];
    UnkBeamHitOwner_l819e90* owner;  // 0x30
    u8 pad_0x38[0x120];
    UnkBeamShape_l819e90* shape;  // 0x158
};

struct UnkBeamHitLink_l819e90 {
    u8 pad_0x0[0x10];
    UnkBeamCollider_l819e90* object;  // 0x10
};

struct UnkBeamHitShape_l819e90 {
    u8 pad_0x0[0x158];
    UnkBeamShape_l819e90* shape;  // 0x158
};

// What a hit's first reference counts: a handle on the shape hit, which leads to its component.
struct UnkBeamHitObject_l819e90 : base::RefCounted {
    union {
        UnkBeamHitLink_l819e90* link;    // 0x10
        UnkBeamHitShape_l819e90* shape;  // 0x10
    };
};

// A reference to a counted object, released when the count drops to zero; assigned out of line.
template <class T>
struct UnkBeamHitRef_l819e90 {
    T* ptr;

    UnkBeamHitRef_l819e90() : ptr(nullptr) {}
    UnkBeamHitRef_l819e90(const UnkBeamHitRef_l819e90& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkBeamHitRef_l819e90() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkBeamHitRef_l819e90& operator=(const UnkBeamHitRef_l819e90& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }

    void Set(T* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (T* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
};

struct UnkBeamHitVec_l819e90 {
    f32 x, y, z;

    UnkBeamHitVec_l819e90(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkBeamHitVec_l819e90(const UnkBeamHitVec_l819e90& o) : x(o.x), y(o.y), z(o.z) {}
    UnkBeamHitVec_l819e90& operator=(const UnkBeamHitVec_l819e90& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): two references, an id, three vectors, how far along the segment it is and flags.
struct UnkBeamHit_l819e90 {
    UnkBeamHitRef_l819e90<UnkBeamHitObject_l819e90> object;
    UnkBeamHitRef_l819e90<base::RefCounted> field_0x8;
    s32 id;
    UnkBeamHitVec_l819e90 point;  // 0x14
    UnkBeamHitVec_l819e90 field_0x20;
    UnkBeamHitVec_l819e90 normal;  // 0x2c
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkBeamHit_l819e90()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0.0f),
          flags(0), field_0x40(0) {}
    UnkBeamHit_l819e90(const UnkBeamHit_l819e90& o)
        : object(o.object), field_0x8(o.field_0x8), id(o.id), point(o.point), field_0x20(o.field_0x20),
          normal(o.normal), fraction(o.fraction), flags(o.flags), field_0x40(o.field_0x40) {}
    UnkBeamHit_l819e90& operator=(const UnkBeamHit_l819e90& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        fraction = o.fraction;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }

    bool HasObject() const { return object.ptr && object.ptr->link; }
};
static_assert(sizeof(UnkBeamHit_l819e90) == 0x48, "UnkBeamHit_l819e90 layout");

// The hits of one query, up to 16.
struct UnkBeamHitList_l819e90 {
    void** vtable;
    base::FixedVector<UnkBeamHit_l819e90, 16> hits;  // 0x8

    ~UnkBeamHitList_l819e90() { vtable = g_unk_7101a75548 + 2; }
};

// The query's callback object: every hit so far and the segment's origin.
struct UnkBeamQuery_l819e90 : UnkBeamHitList_l819e90 {
    Vector3 origin;     // 0x48c
    u32 field_0x498;
    u32 field_0x49c;

    explicit UnkBeamQuery_l819e90(const Vector3& from) {
        vtable = g_unk_7101a75520 + 2;
        origin = from;
        field_0x498 = 1;
        field_0x49c = 0x20000;
    }
    ~UnkBeamQuery_l819e90() { field_0x498 = 0; }
};
static_assert(__builtin_offsetof(UnkBeamQuery_l819e90, origin) == 0x48c, "UnkBeamQuery_l819e90 layout");

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkBeamSegment_l819e90 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;
    u8 pad_0x18[0x18];  // not set here

    UnkBeamSegment_l819e90(const Vector3& from, const Vector3& to) {
        CVector2D from_2d;
        fn_710007b430(&from_2d, reinterpret_cast<const CVector3D*>(&from));
        CVector2D to_2d;
        fn_710007b430(&to_2d, reinterpret_cast<const CVector3D*>(&to));
        start.x = from_2d.x;
        start.y = from_2d.y;
        end.x = to_2d.x;
        end.y = to_2d.y;
        delta = to_2d - from_2d;
    }
};

struct UnkBeamLink_l819e90 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkBeam_l819e90 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x230 - 0x38];
    UnkBeamLink_l819e90* link;  // 0x230
    u8 pad_0x238[0x538 - 0x238];
    f32 length;  // 0x538
    f32 previous_length;
    f32 field_0x540;  // how far the beam reaches
    u8 pad_0x544[0x714 - 0x544];
    bool field_0x714;
};
static_assert(__builtin_offsetof(UnkBeam_l819e90, field_0x714) == 0x714, "UnkBeam_l819e90 layout");

// The grapple point, asked whether it takes a hit from an actor's beam.
struct UnkBeamPoint_l819e90 {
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
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual bool vf_0x180(UnkActor* actor, const UnkBeamHit_l819e90* hit);
};

namespace {

UnkTree* CollisionTree() {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    return sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
}

bool IsCollider(UnkBeamCollider_l819e90* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_710085fc44());
}

UnkBeamCollider_l819e90* ObjectOf(const UnkBeamHit_l819e90& hit) {
    if (UnkBeamHitObject_l819e90* handle = hit.object.ptr) {
        if (UnkBeamHitLink_l819e90* link = handle->link)
            return link->object;
    }
    return nullptr;
}

// Whether the beam goes on through a floor: one whose owner has nothing at +0x1b8.
bool GoesThrough(const UnkBeamHit_l819e90& hit) {
    UnkBeamCollider_l819e90* object = ObjectOf(hit);
    if (object && IsCollider(object)) {
        if (UnkBeamHitOwner_l819e90* owner = object->owner)
            return owner->field_0x1b8 == nullptr;
    }
    return true;
}

bool HandleHit(UnkBeam_l819e90* self, Vector3* from, Vector3* delta, UnkBeamHit_l819e90* hit) {
    return fn_710081bcd0(reinterpret_cast<UnkGrappleBeamHit_ovb0047*>(self), from, delta,
                         reinterpret_cast<UnkGrappleHitData_ovb0047*>(hit));
}

// Whether the component that was hit still accepts the beam.
bool Accepts(UnkBeam_l819e90* self, const UnkBeamHit_l819e90& hit) {
    UnkBeamCollider_l819e90* object = hit.object.ptr->link->object;
    if (!object || !IsCollider(object))
        return false;
    auto* point = reinterpret_cast<UnkBeamPoint_l819e90*>(fn_710034dd54(object->actor));
    return point && point->vf_0x180(self->link ? self->link->actor : nullptr, &hit);
}

}  // namespace

static inline bool IsCloseBehind_l819e90(const UnkBeamHit_l819e90& hit, const UnkBeamHit_l819e90& best, f32 first, f32 length) {
    return 40.0f / length + first + best.fraction >= hit.fraction;
}

static inline Vector3 Position_7100819e90(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

void fn_7100819e90(UnkGrappleBeam_l8199a0* beam, const Vector3* __attribute__((noescape)) end,
                   const Vector3* __attribute__((noescape)) origin, bool flag, f32 sx, f32 sy, f32 sz) {
    UnkBeam_l819e90* self = reinterpret_cast<UnkBeam_l819e90*>(beam);
    UnkTree* tree = CollisionTree();
    Vector3 from = *end;
    Vector3 to = *origin;
    Vector3 delta = to - from;
    UnkBeamQuery_l819e90 query(from);
    UnkBeamSegment_l819e90 segment(from, to);
    bool done = !flag;
    bool gives_way = false;
    if (fn_7100d5c518(tree, 0x81c81, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        const f32 first = query.hits.At(0).fraction;
        const f32 reach = sx / sy;
        const f32 margin = 40.0f / sy + first;
        UnkBeamHit_l819e90 best;
        bool handled = false;     // best has been handled already
        bool found = false;       // best is a hit
        bool found_point = false;  // on a grapple point
        bool through = true;
        for (UnkBeamHit_l819e90* it = query.hits.items(); through && it != query.hits.items() + query.hits.count; ++it) {
            through = false;
            UnkBeamHit_l819e90 hit(*it);
            if (hit.object.ptr->shape->shape->vf_0x18() == 16)
                hit.point.z = end->z;
            UnkGrappleTarget_l81bb50 target = fn_710081bb50(reinterpret_cast<UnkTargetHit_l81bb50*>(&hit));
            const u32 kind = reinterpret_cast<const UnkBeamStruck_l819e90&>(target).kind;
            if (hit.fraction <= reach) {
                if (kind == 2) {
                    through = true;
                } else {
                    const bool floor = kind == 0 && hit.normal.y < -0.9f && GoesThrough(hit);
                    through = floor;
                    if (!best.HasObject() || (kind == 1 && margin + best.fraction >= hit.fraction)) {
                        if (kind != 0) {
                            best = hit;
                            found = true;
                            found_point = true;
                        } else if (!gives_way && !floor) {
                            if (HandleHit(self, &from, &delta, &hit)) {
                                best = hit;
                                found = false;
                                handled = true;
                            } else {
                                through = true;
                            }
                        } else {
                            best = hit;
                            found = true;
                        }
                    }
                }
            }
            if (kind != 0) {
                const bool agreed = fn_710081bf14(reinterpret_cast<UnkGrappleBeam_l81bf14*>(self),
                                                  reinterpret_cast<const UnkGrappleContact_l81bf14*>(&hit),
                                                  reinterpret_cast<const UnkGrappleMessage_l81bf14*>(&target));
                const bool stays = !agreed || !through;
                gives_way |= !stays;
                if (!stays)
                    done = true;
            }
        }

        bool struck = handled;
        if (found) {
            bool slips = found_point && gives_way;
            if (slips) {
                best.normal = UnkBeamHitVec_l819e90(0.0f, -1.0f, 0.0f);
                best.flags |= 0x10;
            }
            struck = (!slips && gives_way) || HandleHit(self, &from, &delta, &best);
        }
        if (struck && best.HasObject()) {
            const Vector3& at = reinterpret_cast<const Vector3&>(best.point);
            self->field_0x540 = Length(Position_7100819e90(self->owner) - at);
        }
    }
    if (!done && self->length >= sz) {
        if (query.hits.count == 0 || !IsPositionOnScreen(g_unk_7101d47300, &query.hits.items()[0].point, 0, 0) ||
            !Accepts(self, query.hits.items()[0]))
            self->field_0x714 = true;
    }
}
