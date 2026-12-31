// CMissileBaseGun unit: whether the gun can fire from a position along a direction: it casts back from the
// position along the direction, stopping at collision geometry when the gun's reach is checked, and also
// checks the owner's animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkGun_b44a2;
void fn_71008350e0(UnkGun_b44a2* self, UnkActor* actor, f32* distance, bool* found);
extern UnkGun_b44a2 g_tunable_gun;

struct UnkHitObject_l8199a0 : base::RefCounted {};

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l8199a0 {
    UnkHitObject_l8199a0* ptr;

    UnkHitRef_l8199a0() : ptr(nullptr) {}
    ~UnkHitRef_l8199a0() {
        if (UnkHitObject_l8199a0* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A collision hit (0x48 bytes): the object hit, a second reference, an id, the point, two vectors, the
// fraction of the segment travelled and flags.
struct UnkHit_l8199a0 {
    UnkHitRef_l8199a0 object;
    UnkHitRef_l8199a0 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkHit_l8199a0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l8199a0) == 0x48, "UnkHit_l8199a0 layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_l8199a0 {
    void** vtable;
    UnkHit_l8199a0 hit;
    bool field_0x50;
    u32 field_0x54;
    Vector3 origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l8199a0(const Vector3& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l8199a0() { vtable = g_unk_7101a20ed8 + 2; }
};

// A 2D point, copied a component at a time; made from a 3D point it takes its x and y.
struct UnkPoint_l84f30c {
    f32 x;
    f32 y;

    UnkPoint_l84f30c(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l84f30c(const UnkPoint_l84f30c& other) : x(other.x), y(other.y) {}
    explicit UnkPoint_l84f30c(const Vector3& v) {
        fn_710007b430(reinterpret_cast<CVector2D*>(this), reinterpret_cast<const CVector3D*>(&v));
    }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l84f30c {
    UnkPoint_l84f30c start;
    UnkPoint_l84f30c end;
    UnkPoint_l84f30c delta;

    UnkSegment_l84f30c(const UnkPoint_l84f30c& s, const UnkPoint_l84f30c& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

inline Vector3& operator+=(Vector3& a, const Vector3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}

struct UnkTree;
struct UnkBox;

// The id table slot read here (the shared layout has no member for it yet).
struct UnkIdTableSlot_l84f30c {
    u8 pad_0x0[0x9c0];
    base::global::CStrId field_0x9c0;
};

// The shape whose half extent pushes the cast out of the wall.
struct UnkCastShape_l84f30c {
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
    u8 pad_0x8[0x38];
    f32 field_0x40;
    u8 pad_0x44[0x4];
    f32 field_0x48;
    u8 pad_0x4c[0x14];
    bool field_0x60;
};

struct UnkCastShapeHolder_l84f30c {
    u8 pad_0x0[0x10];
    UnkCastShape_l84f30c* shape;
};

// What the cast runs through: vtable slot 0x2b0 casts between the two points.
struct UnkCaster_l84f30c {
    void** vtable;
    u8 pad_0x8[0x4a0];
    UnkCastShapeHolder_l84f30c* field_0x4a8;

    bool Cast(const Vector3* to, const Vector3* from, bool flag, bool flag2, UnkHitRef_l8199a0 out) {
        return reinterpret_cast<bool (*)(UnkCaster_l84f30c*, const Vector3*, const Vector3*, bool, bool,
                                         UnkHitRef_l8199a0*)>(vtable[0x2b0 / 8])(this, to, from, flag, flag2, &out);
    }
};

struct UnkMissileOwner_l84f30c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;
    u8 pad_0x228[0x78];
    void* field_0x2a0;
};

struct UnkMissileGun_l84f30c {
    u8 pad_0x0[0x18];
    UnkActor* actor;
};

bool fn_710084f30c(UnkMissileGun_l84f30c* self, const Vector3* pos, const Vector3* dir,
                   UnkMissileOwner_l84f30c* owner, UnkCaster_l84f30c* caster) {
    f32 distance = 0.0f;
    bool found = false;
    fn_71008350e0(&g_tunable_gun, self->actor, &distance, &found);
    Vector3 to = *pos - *dir * (distance + 15.0f);
    Vector3 from = *pos;

    bool clear;
    if (found) {
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        clear = false;
        if (tree) {
            const UnkCastShapeHolder_l84f30c* holder = caster->field_0x4a8;
            const void* attached = owner->field_0x2a0;
            if (holder && attached && holder->shape) {
                UnkPoint_l84f30c a(from);
                UnkPoint_l84f30c b(to);
                UnkSegment_l84f30c segment(a, b);
                UnkSegmentQuery_l8199a0 query(Vector3(a.x, a.y, 0.0f));
                if (!fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                    clear = caster->Cast(&to, &from, true, false, UnkHitRef_l8199a0());
                } else {
                    Vector3 start = query.hit.point - *dir;
                    if (caster->field_0x4a8) {
                        UnkCastShape_l84f30c* shape = caster->field_0x4a8->shape;
                        if (shape && owner->field_0x2a0) {
                            if (shape->field_0x60)
                                shape->vf_0x98();
                            f32 half = (shape->field_0x48 - shape->field_0x40) * 0.5f;
                            start += *dir * half;
                        }
                    }
                    clear = caster->Cast(&start, &from, true, false, UnkHitRef_l8199a0());
                }
            }
        }
    } else {
        clear = caster->Cast(&to, &from, false, false, UnkHitRef_l8199a0());
    }

    if (clear) {
        if (UnkAnimationComponent* animation = owner->field_0x220) {
            const UnkIdTableSlot_l84f30c& ids = reinterpret_cast<const UnkIdTableSlot_l84f30c&>(GameManagerIdTable());
            if (!fn_710117ae38(animation, ids.field_0x9c0.data->Key(), false))
                return true;
        }
    }
    return false;
}
