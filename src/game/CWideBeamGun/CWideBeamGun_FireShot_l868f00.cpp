// CWideBeamGun's unit (tools/tu_map.py): fires a wide shot. Like the power beam it starts at the owner's position and
// goes along the animation bone's direction; the collision tree is tried along the middle and along two lines beside
// it, each of which gets a shot of its own unless something is in the way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkNoArg.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkBeamAnimation_ovb0138.h"
#include "game/UnkBeamVec_ovb0138.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkHyperBeamSoundHandle.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "reflected/CWideBeamGun.h"
#include "reflected/CWideBeamGun/CTunableWideBeam.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkGrappleAnswer_b50;
struct UnkPowerBeamGun_ovb0138;
struct UnkWideBeamHit_ovb0088;

extern CWideBeamGun::CTunableWideBeam g_tunable_wide_beam;

struct UnkBeamOwner_ovb0138 {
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

struct UnkBeamShot_ovb0138 {
    u32 field_0x0;
    bool field_0x4;
};

// The gun's virtual table as far as it is called here (the class in include/reflected/ has no such slots).
struct UnkWideBeamGun_l868f00 {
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
    UnkBeamOwner_ovb0138* owner;  // 0x18
    u8 pad_0x20[0x1874 - 0x20];
    u32 field_0x1874;
    u8 pad_0x1878[0x8];
    bool field_0x1880;
};

// The last two are not read by the callee (CPowerBeamGun_LaunchShot_l8538e8.cpp); both are 0 here.
bool fn_71008538e8(UnkPowerBeamGun_ovb0138* self, UnkBeamShot_ovb0138* shot, const UnkBeamVec_ovb0138& pos,
                   const UnkBeamVec_ovb0138& dir, const UnkBeamVec_ovb0138& side, u32 id, bool flag, f32, f32);
// Whether the hit is on a breakable tile in state 1; the first argument is not read.
bool fn_7100869734(UnkNoArg, UnkWideBeamHit_ovb0088* hit);

// A reference to a counted object, released when the count drops to zero.
template <int N>
struct UnkHitRef_l868f00 {
    base::RefCounted* ptr;

    UnkHitRef_l868f00() : ptr(nullptr) {}
    ~UnkHitRef_l868f00() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A collision hit (0x48 bytes).
struct UnkCollisionHit_l868f00 {
    UnkHitRef_l868f00<0> object;
    UnkHitRef_l868f00<1> field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l868f00()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l868f00) == 0x48, "UnkCollisionHit_l868f00 layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentHitQuery_l868f00 {
    void** vtable;
    UnkCollisionHit_l868f00 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l868f00(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l868f00() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkSegmentHitQuery_l868f00) == 0x70, "UnkSegmentHitQuery_l868f00 layout");

// The segment fn_7100d5c518 tests: its two ends in the plane and the vector between them.
struct UnkHitSegment_l868f00 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l868f00(const CVector3D& s, const CVector3D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkHitEntity_l868f00 {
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
    virtual u32 vf_0x58();
};

struct UnkHitObject_l868f00 {
    u8 pad_0x0[0x10];
    UnkHitEntity_l868f00* entity;  // 0x10
};

static inline bool Probe(UnkTree* tree, const UnkHitSegment_l868f00& segment, UnkSegmentHitQuery_l868f00& query) {
    return fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}

static inline bool OnTile(UnkSegmentHitQuery_l868f00& query) {
    return fn_7100869734(UnkNoArg(), reinterpret_cast<UnkWideBeamHit_ovb0088*>(&query.hit));
}

static inline void Launch(UnkWideBeamGun_l868f00* self, UnkBeamShot_ovb0138* shot, const CVector3D& pos,
                          const CVector3D& dir, const CVector3D& side, u32 id, bool flag) {
    fn_71008538e8(reinterpret_cast<UnkPowerBeamGun_ovb0138*>(self), shot,
                  reinterpret_cast<const UnkBeamVec_ovb0138&>(pos), reinterpret_cast<const UnkBeamVec_ovb0138&>(dir),
                  reinterpret_cast<const UnkBeamVec_ovb0138&>(side), id, flag, 0.0f, 0.0f);
}

bool fn_7100868f00(UnkWideBeamGun_l868f00* self, UnkBeamShot_ovb0138* shot) {
    if (!self->owner || !self->vf_0x48())
        return false;
    self->field_0x1880 = false;
    UnkBeamOwner_ovb0138* owner = self->owner;
    const f32 x = owner->x;
    const f32 y = owner->y;
    const f32 z = owner->z;
    CVector3D pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    if (void* target = owner->field_0x228) {
        u64 key = GameManagerIdTable().field_0xd58.data->Key();
        fn_710117364c(target, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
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
    const CVector3D side = {-dir.y, dir.x, dir.z};

    const CVector3D backward = dir * g_tunable_wide_beam.fBackwardCheckLenght;
    const CVector3D back = pos - backward;
    const CVector3D forward = dir * g_tunable_wide_beam.fForwardCheckLenght;
    const CVector3D front = pos + forward;
    const CVector3D left = pos + side * g_tunable_wide_beam.fPerpendicularOffsetSize;
    const CVector3D right = pos - side * g_tunable_wide_beam.fPerpendicularOffsetSize;
    const CVector3D left_start = left - backward;
    const CVector3D left_end = forward + left;
    const CVector3D right_start = right - backward;
    const CVector3D right_end = forward + right;

    const u32 flags = self->vf_0x198();
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);

    const UnkHitSegment_l868f00 middle(back, front);
    UnkSegmentHitQuery_l868f00 middle_query(CVector3D{pos.x, pos.y, pos.z});
    bool blocked = (flags & 0x1000) != 0;
    bool open = true;
    if (Probe(tree, middle, middle_query)) {
        open =
            (reinterpret_cast<UnkHitObject_l868f00*>(middle_query.hit.object.ptr)->entity->vf_0x58() & 0x1000000) == 0;
        blocked = blocked || !open;
    }
    Launch(self, shot, pos, dir, side, id, false);

    const UnkHitSegment_l868f00 to_left(back, left);
    UnkSegmentHitQuery_l868f00 left_query(back);
    const bool left_hit = Probe(tree, to_left, left_query);
    const bool left_tile = left_hit && OnTile(left_query);
    if (!left_hit || blocked || left_tile) {
        bool flag = false;
        if (!blocked && !left_tile) {
            const UnkHitSegment_l868f00 along(left_start, left_end);
            UnkSegmentHitQuery_l868f00 query(left_start);
            flag = !open || Probe(tree, along, query);
        }
        Launch(self, shot, left, dir, side, id, flag);
    }

    const UnkHitSegment_l868f00 to_right(back, right);
    UnkSegmentHitQuery_l868f00 right_query(back);
    const bool right_hit = Probe(tree, to_right, right_query);
    const bool right_tile = right_hit && OnTile(right_query);
    if (!right_hit || blocked || right_tile) {
        bool flag = false;
        if (!blocked && !right_tile) {
            const UnkHitSegment_l868f00 along(right_start, right_end);
            UnkSegmentHitQuery_l868f00 query(right_start);
            flag = !open || Probe(tree, along, query);
        }
        Launch(self, shot, right, dir, side, id, flag);
    }

    fn_7100ed6910(g_unk_71726af0b0, &pos, self->field_0x1874, shot->field_0x4 ? 4 : 3, false);
    return true;
}
