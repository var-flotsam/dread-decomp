// UnkTU811 (CEmmyAIComponent's unit): works out where the E.M.M.I. goes for the target it tracks: the ground
// below it or, when the target's part of the navigation mesh cannot be reached, a point in front of the nearest
// side that leads there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cfloat>
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/CBlackboard.h"
#include "game/CCharClassAIComponent.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU362.h"
#include "game/UnkTU363.h"
#include "game/UnkTU55.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkMsg_b0194;
struct UnkModel;
struct UnkCharacterMovement_b45a2;
struct UnkCandidates_ec1710;
u64 fn_7100979ecc(UnkCharacterMovement_b45a2* self);
bool fn_7100ec1454(UnkNavMeshManager* manager, UnkModel* a, UnkModel* b, u32 flags, bool flag_b);
void fn_7100ec1710(UnkNavMeshManager* self, const CVector2D* start, const CVector2D* goal, u16 cell, u32* best_index,
                   UnkCandidates_ec1710* candidates);
UnkMsg_b0194* fn_710054cdac(CRntVector<UnkMsg_b0194>* self, u32 index);
char* fn_7100287904(char* p0, char* p1);
// Whether two places are on the same side of the same cell, and whether they are not.
bool fn_7100287958(const UnkMsg_b152* a, const UnkMsg_b152* b);
bool fn_710028795c(const UnkMsg_b152* a, const UnkMsg_b152* b);

// A 2D point that is returned in memory.
struct UnkPoint_l54a3a8 {
    f32 x;
    f32 y;

    UnkPoint_l54a3a8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l54a3a8(const UnkPoint_l54a3a8& o) : x(o.x), y(o.y) {}
};
struct UnkEmmyAI_l54a3a8;
struct UnkTarget_l54a3a8;
UnkPoint_l54a3a8 fn_710054a3a8(UnkEmmyAI_l54a3a8* self, UnkTarget_l54a3a8* target, const CVector3D* pos,
                               bool* unchanged);

struct UnkPoint_l5479a0 {
    f32 x;
    f32 y;

    UnkPoint_l5479a0(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l5479a0(const UnkPoint_l5479a0& o) : x(o.x), y(o.y) {}

    UnkPoint_l5479a0 operator+(const UnkPoint_l5479a0& o) const { return UnkPoint_l5479a0(x + o.x, y + o.y); }
    UnkPoint_l5479a0 operator-(const UnkPoint_l5479a0& o) const { return UnkPoint_l5479a0(x - o.x, y - o.y); }
    UnkPoint_l5479a0 operator-() const { return UnkPoint_l5479a0(-x, -y); }
    UnkPoint_l5479a0 operator*(f32 s) const { return UnkPoint_l5479a0(x * s, y * s); }
    f32 LengthSquared() const { return x * x + y * y; }
    // Divides by the length, leaving a zero vector as it is.
    void DivideBy(f32 length) {
        if (length != 0.0f) {
            f32 inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
        }
    }
};

struct UnkPoint3_l5479a0 {
    f32 x;
    f32 y;
    f32 z;

    UnkPoint3_l5479a0(const UnkPoint_l5479a0& flat, f32 z_) : x(flat.x), y(flat.y), z(z_) {}
};

struct UnkSweep_l5479a0 {
    UnkPoint_l5479a0 start;
    UnkPoint_l5479a0 end;
    UnkPoint_l5479a0 delta;

    UnkSweep_l5479a0(const UnkPoint_l5479a0& s, const UnkPoint_l5479a0& e) : start(s), end(e), delta(e - s) {}
};

// What fn_7100ebfa7c finds: no cell (0xffff) and no side (0xff) until then.
struct UnkSweepHit_l5479a0 {
    u16 cell;
    u8 side;
    CVector3D point;
    CVector3D field_0x10;
    CVector3D field_0x1c;
    f32 fraction;
    f32 field_0x2c;

    UnkSweepHit_l5479a0()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f},
          field_0x1c{0.0f, 0.0f, 0.0f}, fraction(0.0f), field_0x2c(0.0f) {}
};
static_assert(sizeof(UnkSweepHit_l5479a0) == 0x30, "UnkSweepHit_l5479a0 layout");

struct UnkEmptyHit_l5479a0 {
    u32 words[3];

    UnkEmptyHit_l5479a0() { fn_7100287598(reinterpret_cast<UnkNavMeshHit*>(this)); }
    ~UnkEmptyHit_l5479a0() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(this)); }
};

// A cell and one of its sides.
struct UnkCellSide_l5479a0 {
    u16 cell;
    u8 side;

    UnkCellSide_l5479a0() {}  // set by whoever makes one
};

// A place on a side of the mesh and its distance.
struct UnkPlace_l5479a0 {
    UnkCellSide_l5479a0 at;
    f32 x;
    f32 y;
    f32 distance;

    explicit UnkPlace_l5479a0(const UnkEmptyHit_l5479a0& hit) {
        fn_7100287904(reinterpret_cast<char*>(this),
                      const_cast<char*>(reinterpret_cast<const char*>(&hit)));
    }
    UnkPlace_l5479a0(const UnkPlace_l5479a0& o) : at(o.at), x(o.x), y(o.y), distance(o.distance) {}
    ~UnkPlace_l5479a0() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
    UnkPlace_l5479a0& operator=(const UnkPlace_l5479a0& o) {
        at = o.at;
        x = o.x;
        y = o.y;
        distance = o.distance;
        return *this;
    }

    bool IsValid() const { return at.cell != 0xffff && at.side != 0xff; }
    bool operator==(const UnkPlace_l5479a0& o) const {
        return fn_7100287958(reinterpret_cast<const UnkMsg_b152*>(this), reinterpret_cast<const UnkMsg_b152*>(&o));
    }
    bool operator!=(const UnkPlace_l5479a0& o) const {
        return fn_710028795c(reinterpret_cast<const UnkMsg_b152*>(this), reinterpret_cast<const UnkMsg_b152*>(&o));
    }
};
static_assert(sizeof(UnkPlace_l5479a0) == 0x10, "UnkPlace_l5479a0 layout");

// The component as src/game/CEmmyAIComponent/CEmmyAIComponent_Relax_b59.cpp has it.
struct UnkActorTarget;
struct UnkEmmyRelaxOwner_b59 {
    u8 pad_0x0[0x220];
    UnkActorTarget* field_0x220;
};

struct UnkEmmyRelaxRecord_b59 {
    char* field_0x0;
    u8 pad_0x8[0x4];
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u8 pad_0x18[0x2];
    bool field_0x1a;
    u8 pad_0x1b[0x40 - 0x1b];
    u8 field_0x40;
    u8 pad_0x41[0x3];
    u32 field_0x44;
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
};

struct UnkEmmyRelaxAI_b59 {
    u8 pad_0x0[0x30];
    UnkEmmyRelaxOwner_b59* owner;
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;
    u8 pad_after[0x14b40 - 0x1260 - sizeof(CBlackboard)];
    UnkEmmyRelaxRecord_b59 field_0x14b40;
};

struct UnkTarget_l5479a0 {
    u8 pad_0x0[0x64];
    f32 z;
};

struct UnkTargetRef_l5479a0 {
    u8 pad_0x0[0x10];
    UnkTarget_l5479a0* target;
};

// What the component knows of its target: the record above, as the approach reads it.
struct UnkTrack_l5479a0 {
    UnkTargetRef_l5479a0* ref;
    u32 state;  // 0x8
    u8 pad_0xc[4];
    UnkPoint_l5479a0 position;  // 0x10
    u16 cell;                   // 0x18
    u8 pad_0x1a;
    bool on_ground;  // 0x1b
};
static_assert(__builtin_offsetof(UnkTrack_l5479a0, on_ground) == 0x1b, "UnkTrack_l5479a0 layout");

struct UnkNavSource_l5479a0 {
    u8 pad_0x0[0x611];
    bool any_area;  // 0x611
};

struct UnkOwner_l5479a0 {
    u8 pad_0x0[0x218];
    UnkCharacterMovement_b45a2* movement;  // 0x218
};

// The component's other members the approach reads.
struct UnkEmmyAI_l5479a0 {
    u8 pad_0x0[0x30];
    UnkOwner_l5479a0* owner;  // 0x30
    u8 pad_0x38[0x14ba8 - 0x38];
    CVector3D goal;  // 0x14ba8
    u8 pad_0x14bb4[4];
    u64 area;                // 0x14bb8, the part of the mesh the target is in
    UnkPlace_l5479a0 entry;  // 0x14bc0, the side the way there starts at
    u8 pad_0x14bd0[0x29ee0 - 0x14bd0];
    UnkNavSource_l5479a0* nav_source;  // 0x29ee0

    void SetGoal(f32 x, f32 y) {
        goal.x = x;
        goal.y = y;
    }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l5479a0, entry) == 0x14bc0, "UnkEmmyAI_l5479a0 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l5479a0, nav_source) == 0x29ee0, "UnkEmmyAI_l5479a0 layout");

struct UnkCellArea_l5479a0 {
    u8 pad_0x0[0x68];
    u64 area;
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

template <class T>
static inline const T* Addr(const T& value) {
    return &value;
}

// The unit normal of a side.
static inline UnkPoint_l5479a0 Normal(const UnkNavMeshSideSegment& segment) {
    UnkVec2Result normal = fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(&segment));
    return UnkPoint_l5479a0(normal.x, normal.y);
}

static inline bool Sweep(UnkNavMeshManager* manager, const UnkSweep_l5479a0& sweep, UnkSweepHit_l5479a0* hit) {
    return fn_7100ebfa7c(manager, reinterpret_cast<const UnkSweep2D*>(&sweep), reinterpret_cast<Result*>(hit), 0.0f, 0,
                         -1.0f);
}

void fn_71005479a0(UnkEmmyRelaxAI_b59* component) {
    UnkEmmyAI_l5479a0* self = reinterpret_cast<UnkEmmyAI_l5479a0*>(component);
    UnkTrack_l5479a0& track = reinterpret_cast<UnkTrack_l5479a0&>(component->field_0x14b40);
    if (track.state == 0 || !track.ref || !track.ref->target)
        return;

    {
        UnkTarget_l5479a0* target = track.ref->target;
        UnkPoint3_l5479a0 position(track.position, target->z);
        UnkPoint_l54a3a8 ground =
            fn_710054a3a8(reinterpret_cast<UnkEmmyAI_l54a3a8*>(self), reinterpret_cast<UnkTarget_l54a3a8*>(target),
                          reinterpret_cast<const CVector3D*>(&position), &track.on_ground);
        self->goal.x = ground.x;
        self->goal.y = ground.y;
        self->goal.z = 0.0f;
    }

    if (!self->nav_source->any_area && track.cell != 0xffff) {
        self->area =
            reinterpret_cast<UnkCellArea_l5479a0*>(fn_710027a33c(NavMeshManager()->navmesh, track.cell))->area;
        if (fn_7100979ecc(self->owner->movement) &&
            !fn_7100ec1454(NavMeshManager(), reinterpret_cast<UnkModel*>(self->area),
                           reinterpret_cast<UnkModel*>(fn_7100979ecc(self->owner->movement)),
                           fn_7100413fd8(reinterpret_cast<UnkSource_7100286798*>(self->nav_source)) | 0x10, true)) {
            u32 index = 0xffffffff;
            CRntVector<UnkPlace_l5479a0> places(0xf);
            fn_7100ec1710(NavMeshManager(), reinterpret_cast<const CVector2D*>(fn_7100979ecc(self->owner->movement)),
                          reinterpret_cast<const CVector2D*>(Addr(UnkPoint_l5479a0(track.position))), track.cell, &index,
                          reinterpret_cast<UnkCandidates_ec1710*>(&places));
            if (index != 0xffffffff && index < places.count) {
                UnkPlace_l5479a0 place = *reinterpret_cast<UnkPlace_l5479a0*>(
                    fn_710054cdac(reinterpret_cast<CRntVector<UnkMsg_b0194>*>(&places), index));
                f32 distance = FLT_MAX;
                if (self->entry.IsValid()) {
                    for (UnkPlace_l5479a0 other : places) {
                        if (other == self->entry) {
                            distance = other.distance;
                            break;
                        }
                    }
                }
                if (place != self->entry && (!self->entry.IsValid() || distance - place.distance >= 250.0f))
                    self->entry = place;

                if (UnkNavMesh* mesh = NavMeshManager()->navmesh) {
                    UnkNavMeshSideSegment segment;
                    segment.start = {0.0f, 0.0f};
                    segment.end = {0.0f, 0.0f};
                    segment.field_0x10 = -1.0f;
                    fn_71002afea8(fn_710027a33c(mesh, self->entry.at.cell), &self->entry.at.side, &segment);
                    const UnkPoint_l5479a0& start = reinterpret_cast<const UnkPoint_l5479a0&>(segment.start);
                    const UnkPoint_l5479a0& end = reinterpret_cast<const UnkPoint_l5479a0&>(segment.end);
                    const UnkPoint_l5479a0 middle = (start + end) * 0.5f;
                    const UnkPoint_l5479a0 origin = middle + Normal(segment) * 50.0f;
                    UnkPoint_l5479a0 along = end - start;
                    const f32 length_squared = along.LengthSquared();
                    UnkPoint_l5479a0 point = origin;
                    along.DivideBy(sqrtf(length_squared));
                    if (along.x * 0.0f - along.y < -0.5f)
                        along = -along;
                    UnkSweepHit_l5479a0 hit;
                    bool found = Sweep(NavMeshManager(), UnkSweep_l5479a0(point, along * 100.0f + point), &hit);
                    if (!found)
                        found = Sweep(NavMeshManager(), UnkSweep_l5479a0(point, point - along * 100.0f), &hit);
                    if (found)
                        fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(&hit.point));
                    self->SetGoal(point.x, point.y);
                }
            }
            places.Free();
            return;
        }
    }

    self->area = 0;
    self->entry = UnkPlace_l5479a0(UnkEmptyHit_l5479a0());
}
