// Unit 811 (CEmmyAIComponent): the point of the navigation mesh below a position, for the E.M.M.I. to walk to.
// When the target stands on something other than the floor found, the mesh above is tried as well, and the
// nearer of the two wins.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU363.h"
#include "game/UnkTU55.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A 2D point that is returned and passed in memory; it can be made from the x and y of a 3D one.
struct UnkPoint_l54a3a8 {
    f32 x;
    f32 y;

    UnkPoint_l54a3a8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l54a3a8(const CVector3D& v) { fn_710007b430(reinterpret_cast<CVector2D*>(this), &v); }
    UnkPoint_l54a3a8(const UnkPoint_l54a3a8& o) : x(o.x), y(o.y) {}
    UnkPoint_l54a3a8& operator=(const UnkPoint_l54a3a8& o) {
        x = o.x;
        y = o.y;
        return *this;
    }

    UnkPoint_l54a3a8 operator+(const UnkPoint_l54a3a8& o) const { return UnkPoint_l54a3a8(x + o.x, y + o.y); }
    UnkPoint_l54a3a8 operator-(const UnkPoint_l54a3a8& o) const { return UnkPoint_l54a3a8(x - o.x, y - o.y); }
    bool operator==(const UnkPoint_l54a3a8& o) const {
        return x - g_unk_7101647774 <= o.x && x + g_unk_7101647774 >= o.x && y - g_unk_7101647774 <= o.y &&
               g_unk_7101647774 + y >= o.y;
    }
};

struct UnkSweep_l54a3a8 {
    UnkPoint_l54a3a8 start;
    UnkPoint_l54a3a8 end;
    UnkPoint_l54a3a8 delta;

    UnkSweep_l54a3a8(const UnkPoint_l54a3a8& s, const UnkPoint_l54a3a8& e) : start(s), end(e), delta(e - s) {}
};

// What fn_7100ebfa7c finds: no cell (0xffff) and no side (0xff) until then.
struct UnkSweepHit_l54a3a8 {
    u16 cell;
    u8 side;
    CVector3D point;
    CVector3D field_0x10;
    CVector3D field_0x1c;
    f32 fraction;  // how far along the sweep the hit is
    f32 field_0x2c;

    UnkSweepHit_l54a3a8()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f},
          field_0x1c{0.0f, 0.0f, 0.0f}, fraction(0.0f), field_0x2c(0.0f) {}
};
static_assert(sizeof(UnkSweepHit_l54a3a8) == 0x30, "UnkSweepHit_l54a3a8 layout");

// A place on the mesh's edge, returned by fn_7100ec1e38 and destroyed by fn_7100287954.
struct UnkMeshPlace_l54a3a8 {
    u16 cell;
    u8 side;
    UnkPoint_l54a3a8 point;
    u32 field_0xc;

    ~UnkMeshPlace_l54a3a8() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};

struct UnkEmmyActor_l54a3a8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
    u8 pad_0x78[0x1a0];
    void* movement;  // 0x218
};
static_assert(__builtin_offsetof(UnkEmmyActor_l54a3a8, movement) == 0x218, "UnkEmmyActor_l54a3a8 layout");

struct UnkEmmyAI_l54a3a8 {
    u8 pad_0x0[0x30];
    UnkEmmyActor_l54a3a8* actor;  // 0x30
    u8 pad_0x38[0x29ee0 - 0x38];
    UnkSource_7100286798* nav_source;  // 0x29ee0
};
static_assert(__builtin_offsetof(UnkEmmyAI_l54a3a8, nav_source) == 0x29ee0, "UnkEmmyAI_l54a3a8 layout");

struct UnkFloor_l54a3a8 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

// The target's movement: what it stands on, and where.
struct UnkTargetMovement_l54a3a8 {
    u8 pad_0x0[0x128];
    UnkFloor_l54a3a8* floor;  // 0x128
    u8 pad_0x130[0xc];
    CVector3D floor_point;  // 0x13c
    u8 pad_0x148[0x260];
    bool on_floor;  // 0x3a8
};
static_assert(__builtin_offsetof(UnkTargetMovement_l54a3a8, on_floor) == 0x3a8, "UnkTargetMovement_l54a3a8 layout");

struct UnkTarget_l54a3a8 {
    u8 pad_0x0[0x200];
    UnkTargetMovement_l54a3a8* movement;  // 0x200
};

struct UnkEmmyAI_l549ed8;
bool fn_7100549ed8(UnkEmmyAI_l549ed8* self);
UnkMeshPlace_l54a3a8 fn_7100ec1e38(UnkNavMeshManager* self, u16 cell, u8 side, UnkPoint_l54a3a8 from,
                                   UnkPoint_l54a3a8 dir, f32 width, f32 distance);

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline bool Near(const CVector3D& a, const CVector3D& b, f32 tolerance) {
    return a.x + tolerance >= b.x && a.x - tolerance <= b.x && a.y + tolerance >= b.y && a.y - tolerance <= b.y &&
           a.z + tolerance >= b.z && a.z - tolerance <= b.z;
}

static inline bool Sweep(UnkEmmyAI_l54a3a8* self, const UnkSweep_l54a3a8& sweep, UnkSweepHit_l54a3a8* hit, f32 width) {
    return fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&sweep),
                         reinterpret_cast<Result*>(hit), width, fn_7100413fd0(self->nav_source), -1.0f);
}

static inline CVector3D Forward(UnkEmmyActor_l54a3a8* actor) {
    const base::math::Matrix44& m = fn_710002614c(&actor->xform);
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

UnkPoint_l54a3a8 fn_710054a3a8(UnkEmmyAI_l54a3a8* self, UnkTarget_l54a3a8* target, const CVector3D* pos,
                               bool* unchanged) {
    const f32 kDown = 900.0f;
    const f32 kUp = 100.0f;

    UnkPoint_l54a3a8 point(*pos);
    if (!fn_7100549ed8(reinterpret_cast<UnkEmmyAI_l549ed8*>(self)))
        return point;

    f32 width = self->actor->movement ? fn_7100977b20(self->actor->movement) : -1.0f;
    UnkSweep_l54a3a8 down(point, point - UnkPoint_l54a3a8(0.0f, kDown));
    UnkSweepHit_l54a3a8 hit;
    if (!Sweep(self, down, &hit, width))
        return point;

    if (target) {
        UnkTargetMovement_l54a3a8* movement = target->movement;
        if (movement && movement->on_floor && movement->floor && movement->floor->field_0x10 &&
            !Near(movement->floor_point, hit.point, 0.1f)) {
            UnkSweep_l54a3a8 up(point, point + UnkPoint_l54a3a8(0.0f, kUp));
            UnkSweepHit_l54a3a8 above;
            if (Sweep(self, up, &above, width)) {
                f32 distance_down = hit.fraction * kDown;
                f32 distance_up = above.fraction * kUp;
                if (distance_up < distance_down) {
                    fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(&above.point));
                    return point;
                }
            }
        }
    }

    fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(&hit.point));
    UnkMeshPlace_l54a3a8 place = fn_7100ec1e38(NavMeshManager(), hit.cell, hit.side, point,
                                               UnkPoint_l54a3a8(Forward(self->actor)), width, 200.0f);
    if (*unchanged)
        *unchanged = place.point == point;
    point = place.point;
    return point;
}
