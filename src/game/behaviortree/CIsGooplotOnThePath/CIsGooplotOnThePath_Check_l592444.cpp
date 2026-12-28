// behaviortree::CIsGooplotOnThePath (tools/tu_map.py): whether another actor of the manager g_unk_71726af468
// (created on first use) is within the condition's radius of the owner, has a path crossing the owner's,
// and lies ahead of the owner along that path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/malloc.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;

// The path of an AI component: its points, joined back to the first when `closed` is set.
struct UnkGooplotAI_l592444 {
    u8 pad_0x0[0x68];
    CVector3D* points;  // 0x68
    u32 point_count;  // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94: nonzero when the last point joins the first

    // An open path has one segment fewer than it has points.
    u32 SegmentCount() const { return point_count - ((closed == 0) & (point_count != 0)); }
    bool HasPath() const { return SegmentCount() != 0; }
    UnkSegment2D Path() const {
        const CVector3D& end = point_count == 1 ? points[0] : points[1];
        return UnkSegment2D(reinterpret_cast<const CVector2D&>(points[0]), reinterpret_cast<const CVector2D&>(end));
    }
};

struct UnkGooplotEntry_l592444 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkGooplotNode_l592444 {
    UnkGooplotEntry_l592444* entry;
    UnkGooplotNode_l592444* next;
};

// The manager's list of tracked actors.
struct UnkGooplotList_l592444 {
    u8 pad_0x0[0x1b8];
    u32 count;  // 0x1b8
    UnkGooplotNode_l592444* head;  // 0x1c0

    UnkGooplotEntry_l592444* At(u32 index) const {
        UnkGooplotNode_l592444* node = head;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node->entry;
    }
};

struct UnkVec3_l592444 {
    f32 x;
    f32 y;
    f32 z;
    UnkVec3_l592444(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkVec3_l592444(const UnkVec3_l592444& o) : x(o.x), y(o.y), z(o.z) {}
};
static inline UnkVec3_l592444 Pos_l592444(const UnkActor* a) {
    return UnkVec3_l592444(a->field_0x44, a->field_0x54, a->field_0x64);
}
static inline UnkVec3_l592444 operator-(const UnkVec3_l592444& a, const UnkVec3_l592444& b) {
    return UnkVec3_l592444(a.x - b.x, a.y - b.y, a.z - b.z);
}
static inline f32 Dot_l592444(const UnkVec3_l592444& a, const UnkVec3_l592444& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

struct CIsGooplotOnThePath_l592444 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x18];
    bool bClockwise;  // 0x38
    f32 radius;  // 0x3c
};

static inline UnkGooplotAI_l592444* AI_l592444(UnkActor* actor) {
    return static_cast<UnkGooplotAI_l592444*>(actor->field_0x240);
}

static inline UnkManager_71726af468* Manager_l592444() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

static inline bool Intersects_l592444(const UnkSegment2D& a, const UnkSegment2D& b, f32 tolerance) {
    return fn_71001263bc(reinterpret_cast<char*>(const_cast<UnkSegment2D*>(&a)), reinterpret_cast<char*>(const_cast<UnkSegment2D*>(&b)), tolerance);
}
static inline f32 Square_l592444(f32 x) {
    return x * x;
}
static inline bool InRange_l592444(const UnkActor* a, const UnkActor* b, f32 radius) {
    return Square_l592444(a->field_0x44 - b->field_0x44) + Square_l592444(a->field_0x54 - b->field_0x54) +
               Square_l592444(a->field_0x64 - b->field_0x64) <
           radius * radius;
}

// Whether the other actor lies ahead of the owner along its path, turned back unless `bClockwise` is set.
inline bool Ahead_l592444(CIsGooplotOnThePath_l592444* self, UnkActor* other, f32 dir_x, f32 dir_y) {
    f32 side_x = dir_x;
    f32 side_y = dir_y;
    if (!self->bClockwise) {
        side_x = -dir_x;
        side_y = -dir_y;
    }
    return Dot_l592444(UnkVec3_l592444(side_x, side_y, 0.0f), Pos_l592444(other) - Pos_l592444(self->owner)) > 0.0f;
}

bool fn_7100592444(CIsGooplotOnThePath_l592444* self) {
    UnkGooplotAI_l592444* ai = AI_l592444(self->owner);
    if (!ai->HasPath())
        return false;
    UnkSegment2D path = ai->Path();
    f32 dir_x = path.end.x - path.start.x;
    f32 dir_y = path.end.y - path.start.y;
    f32 length = sqrtf(dir_x * dir_x + dir_y * dir_y);
    if (length != 0.0f) {
        dir_x /= length;
        dir_y /= length;
    }

    f32 radius = self->radius;
    UnkGooplotList_l592444* list = reinterpret_cast<UnkGooplotList_l592444*>(Manager_l592444());
    for (u32 i = 0; i < list->count; ++i) {
        UnkGooplotEntry_l592444* entry = list->At(i);
        UnkActor* other = entry ? entry->actor : nullptr;
        if (InRange_l592444(self->owner, other, radius) && other != self->owner && AI_l592444(other)->HasPath() &&
            Intersects_l592444(AI_l592444(other)->Path(), path, 0.5f) &&
            Ahead_l592444(self, other, dir_x, dir_y))
            return true;
    }
    return false;
}
