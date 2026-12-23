// UnkTU811 (CEmmyAIComponent's unit): follows the navigation mesh from a side of a cell, adding up the sides'
// lengths, until the free width on both hands is graded or its grades differ. Names and layouts are
// placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "types.h"

using base::math::CVector2D;

struct UnkNavWidthsCd40;
bool fn_710027cc98(UnkNavMesh* self, u16 cell, u8 side, bool forward, const CVector2D* widths, f32 limit, u32 flags,
                   u16* out_cell, u8* out_side);
bool fn_710027cd40(UnkNavMesh* self, u16 cell, u8 side, bool forward, const UnkNavWidthsCd40* widths, f32 limit,
                   u32 flags, u16* out_cell, u8* out_side, bool* out_forward);
void fn_710027d7c8(UnkNavMesh* self, const u16* cell, const u8* side, bool forward, u32 flags, f32* out_a, f32* out_b);

// The entity's movement: reflected, with the reach of a step at slot 82.
struct UnkMovement_l55ae70;
struct UnkMovementVtable_l55ae70 {
    void* slots[0x290 / 8];
    f32 (*vf_0x290)(UnkMovement_l55ae70* self);
};
struct UnkMovement_l55ae70 {
    UnkMovementVtable_l55ae70* vtable;
};

struct UnkEntity_l55ae70 {
    u8 pad_0x0[0x1f0];
    UnkMovement_l55ae70* movement;  // +0x1f0
};

struct UnkEmmyAI_l55ae70 {
    u8 pad_0x0[0x30];
    UnkEntity_l55ae70* entity;  // +0x30
};

static inline UnkNavMeshManager* NavMeshManager_l55ae70() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// How wide a gap is: 0 narrow, 1 middling, 2 wide.
static inline u32 GradeWidth(f32 width) { return width < 290.0f ? 0 : width > 390.0f ? 2 : 1; }

static inline bool IsEnemyMovement(UnkMovement_l55ae70* movement) {
    auto* object = reinterpret_cast<base::reflection::ReflectedObject*>(movement);
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71010c74e0());
}

void fn_710055ae70(UnkEmmyAI_l55ae70* self, u16 cell, u8 side, bool forward, f32* length, u32* grade_a, u32* grade_b,
                   u16* out_cell, u8* out_side) {
    UnkNavMesh* mesh = NavMeshManager_l55ae70()->navmesh;
    *out_cell = cell;
    *out_side = side;

    const UnkNavMeshCell* start = fn_710027a328(mesh, cell);
    UnkNavMeshSideSegment segment;
    segment.start = {0.0f, 0.0f};
    segment.end = {0.0f, 0.0f};
    segment.field_0x10 = -1.0f;
    if (fn_71002afea8(start, &side, &segment))
        *length += fn_7100125fbc(reinterpret_cast<const UnkSegment2D*>(&segment));

    u16 facing_cell = 0xffff;
    u8 facing_side = 0xff;
    bool facing_forward = true;
    CVector2D widths = {0.0f, 1.0f};
    if (!fn_710027cd40(mesh, cell, side, forward, reinterpret_cast<const UnkNavWidthsCd40*>(&widths), 0.0f, 0,
                       &facing_cell, &facing_side, &facing_forward))
        return;

    f32 width_a = 0.0f;
    f32 width_b = 0.0f;
    fn_710027d7c8(mesh, &facing_cell, &facing_side, facing_forward, 0, &width_a, &width_b);
    if (*grade_a == 0)
        *grade_a = GradeWidth(width_a);
    *grade_b = GradeWidth(width_b);
    if (!((*grade_a == 2 && *grade_b == 2) || (*grade_a == 1 && *grade_b == 1)))
        return;

    u16 next_cell = 0xffff;
    u8 next_side = 0xff;
    UnkMovement_l55ae70* movement = self->entity->movement;
    if (!movement || !IsEnemyMovement(movement))
        return;
    CVector2D limits = {90.0f, 90.0f};
    if (fn_710027cc98(mesh, cell, side, forward, &limits, movement->vtable->vf_0x290(movement), 0, &next_cell,
                      &next_side))
        fn_710055ae70(self, next_cell, next_side, forward, length, grade_a, grade_b, out_cell, out_side);
}
