// CWideBeamGun's unit (tools/tu_map.py): firing a wide shot. Like the power beam, it starts at the owner's
// position and goes along the animation bone's direction, but it probes the collision tree along three
// parallel segments (centre and both sides) and fires one shot per side, flagged when the probe ends on
// something solid.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/UnkDestructors.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "base/global/CStrId.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkBeamAnimation_ovb0138.h"
#include "game/UnkBeamIdHolder_ovb0138.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/UnkHyperBeamSoundHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkGrappleAnswer_b50;

// A reference to a counted object (base::RefCounted), released when the count drops to zero.
struct UnkHitRefA_ovb0198u {
    base::RefCounted* ptr;

    UnkHitRefA_ovb0198u() : ptr(nullptr) {}
    UnkHitRefA_ovb0198u(const UnkHitRefA_ovb0198u& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkHitRefA_ovb0198u() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRefA_ovb0198u& operator=(const UnkHitRefA_ovb0198u& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Set(base::RefCounted* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (base::RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
};
struct UnkHitRefB_ovb0198u {
    base::RefCounted* ptr;

    UnkHitRefB_ovb0198u() : ptr(nullptr) {}
    UnkHitRefB_ovb0198u(const UnkHitRefB_ovb0198u& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkHitRefB_ovb0198u() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRefB_ovb0198u& operator=(const UnkHitRefB_ovb0198u& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Set(base::RefCounted* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (base::RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
};

// A vector copied component by component.
struct UnkHitVec_ovb0198u {
    f32 x, y, z;

    UnkHitVec_ovb0198u() {}
    UnkHitVec_ovb0198u(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_ovb0198u(const UnkHitVec_ovb0198u& o) : x(o.x), y(o.y), z(o.z) {}
    UnkHitVec_ovb0198u& operator=(const UnkHitVec_ovb0198u& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, the
// reversed normal and the normal, and flags.
struct UnkCollisionHit_ovb0198u {
    UnkHitRefA_ovb0198u object;
    UnkHitRefB_ovb0198u field_0x8;
    s32 id;
    UnkHitVec_ovb0198u point;
    UnkHitVec_ovb0198u field_0x20;
    UnkHitVec_ovb0198u normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_ovb0198u()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    // The hit as seen from the other side: the id kept only when flag 0 says it is set, the
    // second vector the reversed normal, flags 0x21 added.
    struct Reversed {};
    UnkCollisionHit_ovb0198u(const UnkCollisionHit_ovb0198u& o, Reversed)
        : object(o.object), field_0x8(o.field_0x8), id(o.flags & 1 ? o.id : -1), point(o.point), normal(o.normal),
          field_0x38(o.field_0x38), flags(o.flags | 0x21), field_0x40(o.field_0x40) {
        field_0x20 = UnkHitVec_ovb0198u(-normal.x, -normal.y, -normal.z);
    }
    UnkCollisionHit_ovb0198u& operator=(const UnkCollisionHit_ovb0198u& o) {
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
static_assert(sizeof(UnkCollisionHit_ovb0198u) == 0x48, "UnkCollisionHit_ovb0198u layout");

// The segment query's callback object: the closest hit so far and the segment's origin. The
// vtables (reached through the GOT) are the callback's and its base's.
struct UnkSegmentHitQuery_ovb0198u {
    void** vtable;
    UnkCollisionHit_ovb0198u hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_ovb0198u(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_ovb0198u() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_ovb0198u {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_ovb0198u(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkHitComponent_ovb0198u;
struct UnkHitEntity_ovb0198u {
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
    virtual u32 GetFlags();  // 0x58
    u8 pad_0x8[0x8];
    UnkHitComponent_ovb0198u* component;  // 0x10
};

struct UnkHitObject_ovb0198u {
    u8 pad_0x0[0x10];
    UnkHitEntity_ovb0198u* entity;  // 0x10
};

struct UnkWideBeamTuning {
    u8 pad_0x0[0x2c];
    f32 side;   // 0x2c
    f32 back;   // 0x30
    f32 front;  // 0x34
};
extern UnkWideBeamTuning g_tunable_wide_beam;

struct UnkWideBeamOwner {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x220 - 0x68];
    ReflectedObject* animation;  // 0x220
    void* field_0x228;
    u8 pad_0x230[0x2b0 - 0x230];
    void* field_0x2b0;
};

struct UnkWideBeamShot {
    u32 field_0x0;
    bool field_0x4;
};

struct UnkWideBeamGun {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual bool vf_0x48();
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
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual u32 vf_0x198();

    u8 pad_0x8[0x10];
    UnkWideBeamOwner* owner;  // 0x18
    u8 pad_0x20[0x1874 - 0x20];
    u32 field_0x1874;
    u8 pad_0x1878[0x8];
    bool field_0x1880;
};

void fn_71008538e8(UnkWideBeamGun* self, UnkWideBeamShot* shot, const CVector3D* pos, const CVector3D* dir,
                   const CVector3D* side, u32 id, bool flag, f32 a, f32 b);
struct UnkWideBeamHit_ovb0088;
bool fn_7100869734(void* self, UnkWideBeamHit_ovb0088* hit);

static inline CVector2D Plane(f32 x, f32 y) {
    CVector2D v;
    v.x = x;
    v.y = y;
    return v;
}

bool fn_7100868f00(UnkWideBeamGun* self, UnkWideBeamShot* shot) {
    if (!self->owner || !self->vf_0x48())
        return false;
    self->field_0x1880 = false;
    UnkWideBeamOwner* owner = self->owner;
    CVector3D pos;
    pos.x = owner->x;
    pos.y = owner->y;
    pos.z = owner->z;
    if (void* target = owner->field_0x228) {
        const base::global::CStrId& key =
            *reinterpret_cast<const base::global::CStrId*>(reinterpret_cast<u8*>(&GameManagerIdTable()) + 0xd58);
        u64 id = key.data->Key();
        fn_710117364c(target, &id, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
    }
    CVector3D dir;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    u32 id = 0;
    if (ReflectedObject* animation = self->owner->animation) {
        if (fn_710009d50c(animation->refl_GetDynamicClass(), fn_7100713bb0()))
            id = static_cast<UnkBeamAnimation_ovb0138*>(animation)->field_0x530;
        fn_710034f54c(self->owner->field_0x2b0, id, reinterpret_cast<UnkBeamVec_ovb0138*>(&dir));
    }
    CVector3D side = {-dir.y, dir.x, dir.z};

    const UnkWideBeamTuning& t = g_tunable_wide_beam;
    CVector3D back = {pos.x - dir.x * t.back, pos.y - dir.y * t.back, pos.z - dir.z * t.back};
    CVector3D front = {pos.x + dir.x * t.front, pos.y + dir.y * t.front, pos.z + dir.z * t.front};
    CVector3D left = {pos.x + side.x * t.side, pos.y + side.y * t.side, pos.z + side.z * t.side};
    CVector3D right = {pos.x - side.x * t.side, pos.y - side.y * t.side, pos.z - side.z * t.side};

    u32 gunFlags = self->vf_0x198();
    UnkGameManager* gm = g_unk_7101d47310;
    UnkTree* tree = static_cast<UnkTree*>(gm->field_0x608->field_0x820);

    // The centre probe decides whether the sides are blocked.
    UnkSegmentHitQuery_ovb0198u centreQuery(pos);
    UnkHitSegment_ovb0198u centre(Plane(back.x, back.y), Plane(front.x, front.y));
    bool blocked;
    bool open;
    if (fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&centre), &centreQuery, 2)) {
        u32 f = reinterpret_cast<UnkHitObject_ovb0198u*>(centreQuery.hit.object.ptr)->entity->GetFlags();
        blocked = ((gunFlags & 0x1000) | (f & 0x1000000)) != 0;
        open = (f & 0x1000000) == 0;
    } else {
        blocked = (gunFlags >> 12) & 1;
        open = true;
    }
    fn_71008538e8(self, shot, &pos, &dir, &side, id, false, 0.0f, 0.0f);

    UnkSegmentHitQuery_ovb0198u leftQuery(back);
    UnkHitSegment_ovb0198u leftSeg(Plane(back.x, back.y), Plane(left.x, left.y));
    bool leftHit = fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&leftSeg), &leftQuery, 2);
    bool leftTile = leftHit && fn_7100869734(nullptr, reinterpret_cast<UnkWideBeamHit_ovb0088*>(&leftQuery.hit));
    bool leftBlocked = blocked || leftTile;
    if (!leftHit || leftBlocked) {
        bool solid = false;
        if (!leftBlocked) {
            CVector3D a = {left.x - dir.x * t.back, left.y - dir.y * t.back, left.z - dir.z * t.back};
            CVector3D b = {left.x + dir.x * t.front, left.y + dir.y * t.front, left.z + dir.z * t.front};
            UnkSegmentHitQuery_ovb0198u query(a);
            UnkHitSegment_ovb0198u seg(Plane(a.x, a.y), Plane(b.x, b.y));
            solid = !open || fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&seg), &query, 2);
        }
        fn_71008538e8(self, shot, &left, &dir, &side, id, solid, 0.0f, 0.0f);
    }

    UnkSegmentHitQuery_ovb0198u rightQuery(back);
    UnkHitSegment_ovb0198u rightSeg(Plane(back.x, back.y), Plane(right.x, right.y));
    bool rightHit = fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&rightSeg), &rightQuery, 2);
    bool rightTile = rightHit && fn_7100869734(nullptr, reinterpret_cast<UnkWideBeamHit_ovb0088*>(&rightQuery.hit));
    bool rightBlocked = blocked || rightTile;
    if (!rightHit || rightBlocked) {
        bool solid = false;
        if (!rightBlocked) {
            CVector3D a = {right.x - dir.x * t.back, right.y - dir.y * t.back, right.z - dir.z * t.back};
            CVector3D b = {right.x + dir.x * t.front, right.y + dir.y * t.front, right.z + dir.z * t.front};
            UnkSegmentHitQuery_ovb0198u query(a);
            UnkHitSegment_ovb0198u seg(Plane(a.x, a.y), Plane(b.x, b.y));
            solid = !open || fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&seg), &query, 2);
        }
        fn_71008538e8(self, shot, &right, &dir, &side, id, solid, 0.0f, 0.0f);
    }

    u32 kind = shot->field_0x4 ? 4 : 3;
    fn_7100ed6910(g_unk_71726af0b0, &pos, self->field_0x1874, kind, false);
    return true;
}
