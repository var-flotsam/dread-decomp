// UnkTU811 (CEmmyAIComponent's unit): while the E.M.M.I. follows a path upright, looks along the navigation mesh
// for the next place where the passage changes its width, and stores its kind and the end of the side it is at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkPath442.h"
#include "types.h"

using base::math::CVector2D;
using base::reflection::ReflectedObject;

bool fn_710027cc98(UnkNavMesh* self, u16 cell, u8 side, bool forward, const CVector2D* widths, f32 limit, u32 flags,
                   u16* out_cell, u8* out_side);
struct UnkEmmyAI_l55ae70;
void fn_710055ae70(UnkEmmyAI_l55ae70* self, u16 cell, u8 side, bool forward, f32* length, u32* grade_a, u32* grade_b,
                   u16* out_cell, u8* out_side);

struct UnkMovement_l55aaa0;
struct UnkMovementVtable_l55aaa0 {
    void* slots[0x290 / 8];
    f32 (*vf_0x290)(UnkMovement_l55aaa0* self);
};

// The movement's way along a path.
struct UnkPathWalk_l55aaa0 {
    u8 pad_0x0[0x9c];
    u32 segment;  // 0x9c
    u8 pad_0xa0[0xf4 - 0xa0];
    CVector2D direction;  // 0xf4
    CVector2D normal;     // 0xfc
};

struct UnkMovement_l55aaa0 {
    UnkMovementVtable_l55aaa0* vtable;
    u8 pad_0x8[0x8e8 - 0x8];
    UnkPathWalk_l55aaa0 walk;  // 0x8e8, used in mode 1

    f32 Reach() { return vtable->vf_0x290(this); }
};

struct UnkEntity_l55aaa0 {
    u8 pad_0x0[0x1f0];
    ReflectedObject* movement;  // 0x1f0
};

// A side of a path's segment.
struct UnkPathSide_l55aaa0 {
    u16 cell;
    u8 side;
};

struct UnkSettings_l55aaa0 {
    u8 pad_0x0[0x190];
    f32 narrow_length;  // 0x190
};

struct UnkSettingsSource_l55aaa0 {
    void** vtable;

    UnkSettings_l55aaa0* Get() {
        return reinterpret_cast<UnkSettings_l55aaa0* (*)(UnkSettingsSource_l55aaa0*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkNarrowing_l55aaa0 {
    bool found;
    u32 field_0x4;
    u32 grade;  // 0x8
    u32 field_0xc;
    CVector2D point;                      // 0x10
    UnkSettingsSource_l55aaa0* settings;  // 0x18

    void Set(u32 new_grade, f32 x, f32 y) {
        found = true;
        grade = new_grade;
        point.x = x;
        point.y = y;
    }
};

struct UnkEmmyAI_l55aaa0 {
    u8 pad_0x0[0x30];
    UnkEntity_l55aaa0* entity;  // 0x30
    u8 pad_0x38[0x30];
    UnkPath442 path;  // 0x68
    u8 pad_after_path[0x29ec8 - 0x68 - sizeof(UnkPath442)];
    UnkNarrowing_l55aaa0 narrowing;  // 0x29ec8
};
static_assert(__builtin_offsetof(UnkEmmyAI_l55aaa0, narrowing) == 0x29ec8, "UnkEmmyAI_l55aaa0 layout");

// The free width asked for on both hands.
struct UnkEvenWidths_l55aaa0 : CVector2D {
    explicit UnkEvenWidths_l55aaa0(f32 width) {
        x = width;
        y = width;
    }
};

static inline UnkNavMeshManager* NavMeshManager_l55aaa0() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkMovement_l55aaa0* AsEnemyMovement(ReflectedObject* movement) {
    return movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0())
               ? reinterpret_cast<UnkMovement_l55aaa0*>(movement)
               : nullptr;
}

static inline UnkPathWalk_l55aaa0* PathWalk(UnkMovement_l55aaa0* movement) {
    return movement && fn_71010cc3a4(movement) == 1 ? &movement->walk : nullptr;
}

// The side reached from a side of a cell over a gap of 90 units on both hands.
static inline bool StepAcross(UnkNavMesh* mesh, u16 cell, u8 side, bool forward, f32 reach, u16* out_cell,
                              u8* out_side) {
    UnkEvenWidths_l55aaa0 widths(90.0f);
    return fn_710027cc98(mesh, cell, side, forward, &widths, reach, 0, out_cell, out_side);
}

void fn_710055aaa0(UnkEmmyAI_l55aaa0* self, bool skip_first, u32* out_grade) {
    UnkMovement_l55aaa0* movement = AsEnemyMovement(self->entity->movement);
    UnkPathWalk_l55aaa0* walk = PathWalk(movement);
    if (fn_7100979ef0(movement) || !walk)
        return;
    if (!(walk->normal.x * 0.0f - walk->normal.y <= movement->Reach()))
        return;
    UnkNavMeshManager* manager = NavMeshManager_l55aaa0();
    if (self->path.count == 0)
        return;

    UnkNavMesh* mesh = manager->navmesh;
    const UnkPathSide_l55aaa0* start =
        reinterpret_cast<const UnkPathSide_l55aaa0*>(GetPathSegmentEntryOrFallback(&self->path, walk->segment));
    const UnkNavMeshEdge* edge = fn_71002afbe4(fn_710027a328(mesh, start->cell), &start->side);
    const f32 along = walk->direction.x * edge->field_0xc + walk->direction.y * edge->field_0x10;

    f32 length = 0.0f;
    u32 grade_a = 0;
    u32 grade_b = 0;
    u16 cell = start->cell;
    u8 side = start->side;
    u16 end_cell = 0xffff;
    u8 end_side = 0xff;
    const f32 reach = movement->Reach();
    u32 before = 0;
    u32 after = 0;
    if (!skip_first || StepAcross(mesh, cell, side, along > 0.0f, reach, &cell, &side)) {
        bool more;
        do {
            fn_710055ae70(reinterpret_cast<UnkEmmyAI_l55ae70*>(self), cell, side, along > 0.0f, &length, &grade_a,
                          &grade_b, &end_cell, &end_side);
            before = grade_a;
            after = grade_b;
            if (before != 1 || after != 2)
                break;

            // A short narrow stretch behind the wide one is stepped over.
            u16 next_cell = 0xffff;
            u8 next_side = 0xff;
            if (!StepAcross(mesh, end_cell, end_side, along > 0.0f, reach, &next_cell, &next_side))
                break;
            f32 next_length = 0.0f;
            u32 next_grade_a = 0;
            u32 next_grade_b = 0;
            u16 next_end_cell = 0xffff;
            u8 next_end_side = 0xff;
            fn_710055ae70(reinterpret_cast<UnkEmmyAI_l55ae70*>(self), next_cell, next_side, along > 0.0f, &next_length,
                          &next_grade_a, &next_grade_b, &next_end_cell, &next_end_side);
            more = false;
            if (next_grade_b == 1 && next_length < self->narrowing.settings->Get()->narrow_length) {
                after = 1;
                grade_b = 1;
                more = StepAcross(mesh, next_cell, next_side, along > 0.0f, reach, &cell, &side);
            }
        } while (more);
    }

    if (out_grade)
        *out_grade = before;
    if (before == after) {
        self->narrowing.found = false;
        return;
    }
    if (after == 0) {
        self->narrowing.found = false;
        return;
    }

    const UnkNavMeshCell* end = fn_710027a328(mesh, end_cell);
    UnkNavMeshSideSegment segment;
    segment.start = {0.0f, 0.0f};
    segment.end = {0.0f, 0.0f};
    segment.field_0x10 = -1.0f;
    if (fn_71002afea8(end, &end_side, &segment)) {
        const CVector2D& point = along > 0.0f ? segment.end : segment.start;
        self->narrowing.Set(after, point.x, point.y);
    }
}
