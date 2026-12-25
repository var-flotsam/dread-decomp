// UnkTU811 (CEmmyAIComponent's unit): the E.M.M.I.'s part of the search for sides of the navigation mesh. After
// the base step, while it is in mode 5 or 6, probes 650 units across every upright side in the list and appends
// what each probe hits, when the query's filter accepts it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU362.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// Constructs a hit from a cell, a side and a point.
void fn_71002875d8(UnkNavMeshHit* self, u16 cell, u8 side, const CVector2D* at);

struct UnkPoint_l556e20 {
    f32 x;
    f32 y;

    UnkPoint_l556e20(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l556e20(const UnkPoint_l556e20& o) : x(o.x), y(o.y) {}

    UnkPoint_l556e20 operator+(const UnkPoint_l556e20& o) const { return UnkPoint_l556e20(x + o.x, y + o.y); }
    UnkPoint_l556e20 operator-(const UnkPoint_l556e20& o) const { return UnkPoint_l556e20(x - o.x, y - o.y); }
    UnkPoint_l556e20 operator*(f32 s) const { return UnkPoint_l556e20(x * s, y * s); }
};

// The x and y of a 3D point.
struct UnkFlatPoint_l556e20 : CVector2D {
    explicit UnkFlatPoint_l556e20(const CVector3D& v) { fn_710007b430(this, &v); }
};

struct UnkCellSide_l556e20 {
    u16 cell;
    u8 side;
};

// A side of a cell and a point on it.
struct UnkSideHit_l556e20 {
    UnkCellSide_l556e20 at;
    UnkPoint_l556e20 point;

    UnkSideHit_l556e20(const UnkSideHit_l556e20& other) : at(other.at), point(other.point) {}
};

// A probe's result as one of those, built and destroyed out of line.
struct UnkBuiltHit_l556e20 {
    u32 words[3];

    UnkBuiltHit_l556e20(u16 cell, u8 side, const CVector2D& point) {
        fn_71002875d8(reinterpret_cast<UnkNavMeshHit*>(this), cell, side, &point);
    }
    ~UnkBuiltHit_l556e20() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(this)); }
};

// The list of sides (its capacity is not known here).
struct UnkSideHits_l556e20 {
    u32 count;
    u8 storage[64 * sizeof(UnkSideHit_l556e20)];

    UnkSideHit_l556e20* begin() { return reinterpret_cast<UnkSideHit_l556e20*>(storage); }
    UnkSideHit_l556e20* end() { return begin() + count; }

    // The hit at `index`, making the ones up to it first.
    UnkSideHit_l556e20& At(u32 index) {
        const u32 needed = index + 1;
        if (count < needed) {
            for (u32 i = count; i < needed; ++i)
                fn_7100287598(reinterpret_cast<UnkNavMeshHit*>(&begin()[i]));
            count = needed;
        }
        return begin()[index];
    }

    void Push(const UnkSideHit_l556e20& hit) {
        new (end()) UnkSideHit_l556e20(hit);
        ++count;
    }
};

// A segment with its direction (end - start).
struct UnkSegment_l556e20 {
    UnkPoint_l556e20 start;
    UnkPoint_l556e20 end;
    UnkPoint_l556e20 delta;

    UnkSegment_l556e20(const UnkPoint_l556e20& s, const UnkPoint_l556e20& e) : start(s), end(e), delta(e - s) {}
};

// What fn_7100ebfa7c finds: no cell (0xffff) and no side (0xff) until then.
struct UnkProbeResult_l556e20 {
    u16 cell;
    u8 side;
    CVector3D point;
    CVector3D field_0x10;
    CVector3D field_0x1c;
    f32 fraction;
    f32 field_0x2c;

    UnkProbeResult_l556e20()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f},
          field_0x1c{0.0f, 0.0f, 0.0f}, fraction(0.0f), field_0x2c(0.0f) {}
};
static_assert(sizeof(UnkProbeResult_l556e20) == 0x30, "UnkProbeResult_l556e20 layout");

// A function that accepts or refuses a side, with its first argument.
struct UnkSideFilter_l556e20 {
    void* user;
    bool (*function)(void* user, u16 cell, u8 side, void* a, void* b, void* data, u32 c, u32 d);

    bool Accepts(u16 cell, u8 side, void* a, void* b, void* data, u32 c, u32 d) const {
        return function(user, cell, side, a, b, data, c, d);
    }
};

struct UnkSideQuery_l556e20 {
    u8 pad_0x0[0x10];
    UnkSideFilter_l556e20 filter;  // 0x10
    u8 pad_0x20[0x68 - 0x20];
    u32 field_0x68;
    u32 field_0x6c;
    u8 pad_0x70[0x190 - 0x70];
    void* data;  // 0x190
};

struct UnkEmmyActor_l556e20 {
    u8 pad_0x0[0x218];
    void* movement;  // 0x218
};

struct UnkEmmyMode_l556e20 {
    u32 active;
    u8 pad_0x4[0x10];
    u32 kind;  // 0x14
};

struct UnkEmmyAI_l556e20 {
    u8 pad_0x0[0x30];
    UnkEmmyActor_l556e20* actor;  // 0x30
    u8 pad_0x38[0x14b48 - 0x38];
    UnkEmmyMode_l556e20 mode;  // 0x14b48
    u8 pad_0x14b60[0x29418 - 0x14b60];
    u8 timer[0x29ee0 - 0x29418];        // 0x29418
    UnkSource_7100286798* nav_source;  // 0x29ee0
    u8 pad_0x29ee8[0x29f26 - 0x29ee8];
    bool disabled;  // 0x29f26
};
static_assert(__builtin_offsetof(UnkEmmyAI_l556e20, disabled) == 0x29f26, "UnkEmmyAI_l556e20 layout");

void fn_710110f31c(UnkEmmyAI_l556e20* self, void* arg, UnkSideQuery_l556e20* query, UnkSideHits_l556e20* hits);

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

void fn_7100556e20(UnkEmmyAI_l556e20* self, void* arg, UnkSideQuery_l556e20* query, UnkSideHits_l556e20* hits) {
    fn_710110f31c(self, arg, query, hits);
    if (fn_710002fb70(self->timer) || self->disabled)
        return;
    if (!fn_7100543b30(reinterpret_cast<UnkEmmyAIView*>(self)) &&
        !fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self)))
        return;
    if (self->mode.active == 0 || self->mode.kind - 5 > 1)
        return;
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    if (!mesh)
        return;

    const u32 count = hits->count;
    for (u32 i = 0; i < count; ++i) {
        const UnkSideHit_l556e20& hit = hits->At(i);
        if (hit.at.cell == 0xffff || hit.at.side == 0xff)
            continue;
        UnkNavMeshCell* cell = fn_710027a33c(mesh, hit.at.cell);
        if (fn_71002b005c(cell))
            continue;
        UnkNavMeshEdge* edge = fn_71002afbe4(cell, &hit.at.side);
        if (!(fabsf(edge->field_0xc * 0.0f - edge->field_0x10) > 0.9f))
            continue;

        const f32 sign = (edge->field_0x10 < 0.0f) - (edge->field_0x10 > 0.0f);
        const f32 width = self->actor->movement ? fn_7100977b20(self->actor->movement) : -1.0f;
        const UnkPoint_l556e20 across = UnkPoint_l556e20(1.0f, 0.0f) * sign;
        UnkSegment_l556e20 segment(across + hit.point, across * 650.0f + hit.point);
        UnkProbeResult_l556e20 result;
        if (!fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&segment),
                           reinterpret_cast<Result*>(&result), width, fn_7100413fd0(self->nav_source), -1.0f))
            continue;
        if (query->filter.function && !query->filter.Accepts(result.cell, result.side, nullptr, nullptr, query->data,
                                                             query->field_0x6c, query->field_0x68))
            continue;
        UnkBuiltHit_l556e20 found(result.cell, result.side, UnkFlatPoint_l556e20(result.point));
        hits->Push(reinterpret_cast<const UnkSideHit_l556e20&>(found));
    }
}
