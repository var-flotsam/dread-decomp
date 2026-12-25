// CGooplotAIComponent (tools/tu_map.py unit 851): attaches to what a jump hit: works out the place to stand and
// the angle there from the side of the navigation mesh that was hit (on a door, from the ground below), and keeps
// both at +0x14874.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkDestructors.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CGooplotAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_l59aec4 {
    base::RefCounted* ptr;

    UnkHitRef_l59aec4() : ptr(nullptr) {}
    ~UnkHitRef_l59aec4() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l59aec4& operator=(const UnkHitRef_l59aec4& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkHitVec_l59aec4 {
    f32 x, y, z;

    UnkHitVec_l59aec4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l59aec4& operator=(const UnkHitVec_l59aec4& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two
// vectors and flags.
struct UnkHit_l59aec4 {
    UnkHitRef_l59aec4 object;
    UnkHitRef_l59aec4 field_0x8;
    s32 id;
    UnkHitVec_l59aec4 point;
    UnkHitVec_l59aec4 field_0x20;
    UnkHitVec_l59aec4 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l59aec4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_l59aec4& operator=(const UnkHit_l59aec4& o) {
        if (&o == this)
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
static_assert(sizeof(UnkHit_l59aec4) == 0x48, "UnkHit_l59aec4 layout");

struct UnkGooplotAI_l59aec4;
struct UnkJumpHit_l594d5c;
bool fn_710059aec4(UnkGooplotAI_l59aec4* self, UnkHit_l59aec4* out_hit);
bool fn_71008d9638(char* p0);
bool fn_71008d9b14(char* p0);

// The collider a hit names, and the component it belongs to.
struct UnkHitCollider_l59a45c {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkHitObject_l59a45c {
    u8 pad_0x0[0x10];
    UnkHitCollider_l59a45c* collider;  // 0x10
};

struct UnkHitComponent_l59a45c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

struct UnkGooplotOwner_l59a45c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkFlagged* movement;  // 0x218
};

// The movement state in the component.
struct UnkGooplotState_l59a45c {
    bool attached;  // 0x0
    u8 pad_0x1[0x11];
    bool field_0x12;
    u8 pad_0x13[0x128 - 0x13];
    UnkSource_7100286798* nav_source;  // 0x128
};

struct UnkGooplotAI_l59a45c {
    u8 pad_0x0[0x30];
    UnkGooplotOwner_l59a45c* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkGooplotState_l59a45c state;  // 0x146c8
    u8 pad_0x147f8[0x14873 - 0x147f8];
    bool field_0x14873;
    Vector3 angle;  // 0x14874
    Vector3 pos;    // 0x14880
};
static_assert(__builtin_offsetof(UnkGooplotAI_l59a45c, pos) == 0x14880, "layout");

// A 2D point copied word by word, as base::math::Vector3 is.
struct UnkPoint_l59a45c : CVector2D {
    UnkPoint_l59a45c(const CVector2D& v) : CVector2D(v) {}
    // The point without its z.
    explicit UnkPoint_l59a45c(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
    UnkPoint_l59a45c& operator=(const UnkPoint_l59a45c& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        return *this;
    }
};

// A probe through the mesh: its two ends and the vector between them.
struct UnkProbe_l59a45c {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkProbe_l59a45c(const CVector2D& s, const CVector2D& e) : start(s), end(e), delta{e.x - s.x, e.y - s.y} {}
};

struct UnkProbePoint_l59a45c {
    f32 x;
    f32 y;
};

// fn_7100ebfa7c's result: no cell (0xffff), no side (0xff), points cleared.
struct UnkProbeResult_l59a45c {
    u16 cell;
    u8 side;
    UnkProbePoint_l59a45c points[5];
    f32 distance;

    UnkProbeResult_l59a45c()
        : cell(0xffff), side(0xff),
          points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, distance(0.0f) {}
};
static_assert(sizeof(UnkProbeResult_l59a45c) == 0x30, "layout");

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// The object when it is of the class, else null.
static inline ReflectedObject* CastTo(ReflectedObject* object, const base::reflection::CClass* (*get_class)()) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), get_class()) ? object : nullptr;
}

// Whether the hit is on the collision of a door (of one of two kinds).
static inline bool IsDoor(const UnkHit_l59aec4* hit) {
    ReflectedObject* collision =
        CastTo(reinterpret_cast<UnkHitObject_l59a45c*>(hit->object.ptr)->collider->component, fn_710085fc44);
    if (!collision)
        return false;
    ReflectedObject* life =
        CastTo(static_cast<ReflectedObject*>(reinterpret_cast<UnkHitComponent_l59a45c*>(collision)->owner->field_0x1b8),
               fn_71008cb078);
    if (!life)
        return false;
    return fn_71008d9b14(reinterpret_cast<char*>(life)) || fn_71008d9638(reinterpret_cast<char*>(life));
}

// The ends of the cell's side.
static inline UnkNavMeshSidePair SideEnds(UnkNavMeshCell* cell, u8 side) {
    return fn_71002afe60(cell, &side);
}

static inline const CVector2D& Vertex(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

static inline CVector3D Position(const UnkGooplotOwner_l59a45c* owner) {
    return {owner->xform.m[0][3], owner->xform.m[1][3], owner->xform.m[2][3]};
}

void fn_710059a45c(UnkGooplotAI_l59a45c* self, UnkJumpHit_l594d5c* jump_hit) {
    const f32 half_pi = 1.57079637f;
    const UnkHit_l59aec4* hit = reinterpret_cast<const UnkHit_l59aec4*>(jump_hit);
    self->field_0x14873 = true;

    if (IsDoor(hit)) {
        UnkHit_l59aec4 ground;
        if (fn_710059aec4(reinterpret_cast<UnkGooplotAI_l59aec4*>(self), &ground)) {
            self->pos = self->owner->xform.GetTranslation();
            self->angle = Vector3(0.0f, half_pi, 0.0f);
            // The result is dropped in the original.
            WrapAngles3ToPi(&self->angle);
            self->state.attached = true;
        } else {
            self->state.attached = false;
            self->state.field_0x12 = true;
            fn_710059b0c0(reinterpret_cast<UnkGooplotAI_l59b0c0*>(self),
                          reinterpret_cast<const CVector3D*>(&hit->normal), false, false);
        }
        return;
    }

    UnkNavMeshManager* manager = NavMeshManager();
    UnkProbeResult_l59a45c result;
    CVector3D dir = base::math::Normalized(Position(self->owner) - reinterpret_cast<const CVector3D&>(hit->point));
    f32 width = fn_7100977bec(self->owner->movement);
    // From the owner's width before it to the same past the hit.
    CVector3D pos = Position(self->owner);
    CVector3D step = dir * width;
    CVector3D near_end = step + pos;
    CVector3D far_end = reinterpret_cast<const CVector3D&>(hit->point) - step;
    UnkProbe_l59a45c probe(CVector2D{near_end.x, near_end.y}, CVector2D{far_end.x, far_end.y});
    if (fn_7100ebfa7c(manager, reinterpret_cast<const UnkSweep2D*>(&probe), reinterpret_cast<Result*>(&result), width,
                      fn_7100413fd0(self->state.nav_source), -1.0f)) {
        UnkNavMesh* mesh = manager->navmesh;
        UnkNavMeshSidePair ends = SideEnds(fn_710027a328(mesh, result.cell), result.side);
        const CVector2D& a = Vertex(mesh, ends.a);
        const CVector2D& b = Vertex(mesh, ends.b);
        UnkSegment2D side(a, b);
        UnkVec2Result normal = fn_7100125e78(&side);
        f32 angle = -(atan2f(-normal.y, -normal.x) + half_pi);

        UnkPoint_l59a45c point(self->owner->xform.GetTranslation());
        CVector2D along = side.end - side.start;
        base::math::Normalize(along);
        CVector2D middle = (side.start + side.end) * 0.5f;
        f32 reach = width + base::math::Length(point - middle);
        if (reach + fn_7100125fbc(&side) * -0.5f > 0.0f) {
            // Past an end of the side: stand its width in from the nearer end.
            f32 to_start = base::math::LengthSq(side.start - point);
            f32 to_end = base::math::LengthSq(side.end - point);
            CVector2D out{width * normal.x, width * normal.y};
            CVector2D in = along * width;
            UnkPoint_l59a45c from_start(in + (side.start + out));
            UnkPoint_l59a45c from_end((side.end + out) - in);
            point = to_start < to_end ? from_start : from_end;
            if (self->state.attached) {
                CVector3D pos = Position(self->owner);
                f32 to_point = base::math::DistanceSq(pos, CVector3D{point.x, point.y, 0.0f});
                // Keep the place it has when that is farther off.
                if (base::math::DistanceSq(pos, reinterpret_cast<const CVector3D&>(self->pos)) > to_point) {
                    point = UnkPoint_l59a45c(self->pos);
                    angle = self->angle.x;
                }
            }
            self->pos = Vector3(point.x, point.y, 0.0f);
        } else {
            self->pos = self->owner->xform.GetTranslation();
        }
        self->angle = Vector3(angle, half_pi, 0.0f);
        // The result is dropped in the original.
        WrapAngles3ToPi(&self->angle);
    } else {
        fn_710059aa2c(reinterpret_cast<UnkGooplotAI*>(self));
    }
    self->state.attached = true;
}
