// Unit 2702 (hint CAIComponent): an AI component's second and third path candidates: among the navigation
// mesh cells in a box around the target, the nearest upward side that a vertical side follows at the end the
// target is nearest to, and the side the target is on. Names and layouts are placeholders.
#include <algorithm>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkAIReach.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU1501.h"
#include "game/malloc.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A box on the mesh plane.
struct UnkNavMeshBox_l10a164 {
    CVector2D min;
    CVector2D max;

    UnkNavMeshBox_l10a164(f32 min_x, f32 min_y, f32 max_x, f32 max_y) : min{min_x, min_y}, max{max_x, max_y} {}

    bool Contains(const CVector2D& p) const {
        return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y;
    }
};

// The cells a box query returns.
struct UnkNavMeshCells_l10a164 {
    u32 count;
    u8 storage[1024 * sizeof(u16)];

    UnkNavMeshCells_l10a164() : count(0) {}
    ~UnkNavMeshCells_l10a164() { count = 0; }

    u16* begin() { return reinterpret_cast<u16*>(storage); }
    u16* end() { return begin() + count; }
};

struct UnkNavMeshBox;
template <u32 N>
struct UnkNavMeshIdList;

void fn_710027a92c(UnkNavMesh* self, const UnkNavMeshBox* box, u32 flags, u32, u32, UnkNavMeshIdList<1024>* out);
struct UnkNavMesh_710027d100;
bool fn_710027d100(UnkNavMesh_710027d100* self, const u16* cell, const u8* side, u32 flags);

// A side of the path and a position with it.
struct UnkAIPathCandidate_l10a164 {
    u16 cell;
    u8 side;
    CVector2D point;
    CVector2D pos;
};
static_assert(sizeof(UnkAIPathCandidate_l10a164) == 0x14, "UnkAIPathCandidate_l10a164 layout");

struct UnkAIPathCandidates_l10a164 {
    UnkAIPathCandidate_l10a164 c[3];
};

// The target's movement: the side it was last on (vf_0x2d8).
struct UnkTracked_l10a164;
struct UnkTrackedVtbl_l10a164 {
    u8 pad_0x0[0x2d8];
    UnkNavMeshHit (*vf_0x2d8)(UnkTracked_l10a164* self);
};
struct UnkTracked_l10a164 {
    UnkTrackedVtbl_l10a164* vtable;
};

struct UnkStatus_l10a164 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkLedgeAI_l10a164 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x15d8];
    UnkSource_7100286798* source;  // 0x1610
};
static_assert(__builtin_offsetof(UnkLedgeAI_l10a164, source) == 0x1610, "UnkLedgeAI_l10a164 layout");

static inline UnkNavMeshManager* NavMeshManager() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return g_unk_71726a4510;
}

static inline CVector3D Translation(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

// Whether `v` is within a thousandth of `target`.
static inline bool Near(f32 v, f32 target) {
    return v - 0.001f <= target && v + 0.001f >= target;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710110a164(UnkLedgeAI_l10a164* self, UnkAIPathCandidates_l10a164* out) {
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target || !target->field_0x1f8)
        return false;

    UnkAIReach reach = self->owner->field_0x1f8 ? fn_7100977b90(target->field_0x1f8) : UnkAIReach();
    UnkStatus_l10a164* status = static_cast<UnkStatus_l10a164*>(target->field_0x1f0);
    bool flagged = status && status->field_0xf9;
    bool queried = target->field_0x208 ? fn_71009e12d0(target->field_0x208) : false;
    if (flagged || queried) {
        if (UnkNavMesh* mesh = NavMeshManager()->navmesh) {
            void* movement = self->owner->field_0x1f8;
            bool upward_only = movement ? !fn_71010d0e38(static_cast<UnkMovement_71010d0e38*>(movement)) : false;
            CVector2D pos;
            fn_710007b430(&pos, &static_cast<const CVector3D&>(Translation(target)));
            UnkNavMeshBox_l10a164 box(pos.x - 250.0f, pos.y - 600.0f, pos.x + 250.0f, pos.y + 250.0f);
            UnkNavMeshCells_l10a164 cells;
            fn_710027a92c(mesh, reinterpret_cast<const UnkNavMeshBox*>(&box), fn_7100413fd0(self->source), 0, 0,
                          reinterpret_cast<UnkNavMeshIdList<1024>*>(&cells));
            f32 best = 3.4028235e+38f;
            for (u16 key : cells) {
                UnkNavMeshCell* cell = fn_710027a33c(mesh, key);
                for (u8 side = 0; side < cell->field_0x10; ++side) {
                    if (upward_only && !fn_710027d100(reinterpret_cast<UnkNavMesh_710027d100*>(mesh), &key, &side,
                                                      fn_7100413fd0(self->source)))
                        continue;
                    UnkNavMeshSideSegment segment;
                    segment.start = {0.0f, 0.0f};
                    segment.end = {0.0f, 0.0f};
                    segment.field_0x10 = -1.0f;
                    fn_71002afea8(cell, &side, &segment);
                    f32 upward;
                    {
                        UnkVec2Result normal = fn_7100125e78(reinterpret_cast<UnkSegment2D*>(&segment));
                        upward = normal.x * 0.0f + normal.y * 1.0f;
                    }
                    if (!upward_only || upward >= 0.70710677f) {
                        CVector2D closest = {0.0f, 0.0f};
                        f32 t;
                        f32 distance = fn_71001262e0(reinterpret_cast<UnkSegment2D_71001262e0*>(&segment), &pos,
                                                     &closest, &t);
                        if (box.Contains(closest) && distance < best) {
                            if (Near(t, 1.0f)) {
                                // The side's end: the next side must face down.
                                u16 next_cell = 0xffff;
                                u8 next_side = 0xff;
                                fn_710027c460(mesh, key, side, true, reinterpret_cast<const CVector2D*>(&reach),
                                              fn_7100413fd0(self->source), &next_cell, &next_side);
                                if (next_cell == 0xffff || next_side == 0xff)
                                    continue;
                                const UnkNavMeshEdge* edge = fn_71002afbe4(fn_710027a33c(mesh, next_cell), &next_side);
                                if (!Near(edge->field_0xc, 0.0f) || !Near(edge->field_0x10, -1.0f))
                                    continue;
                            } else {
                                if (!Near(t, 0.0f))
                                    continue;
                                // The side's start: the side before it must face up.
                                u16 next_cell = 0xffff;
                                u8 next_side = 0xff;
                                fn_710027c460(mesh, key, side, false, reinterpret_cast<const CVector2D*>(&reach),
                                              fn_7100413fd0(self->source), &next_cell, &next_side);
                                if (next_cell == 0xffff || next_side == 0xff)
                                    continue;
                                const UnkNavMeshEdge* edge = fn_71002afbe4(fn_710027a33c(mesh, next_cell), &next_side);
                                if (!Near(edge->field_0xc, 0.0f) || !Near(edge->field_0x10, 1.0f))
                                    continue;
                            }
                            best = distance;
                            UnkAIPathCandidate_l10a164& ledge = out->c[1];
                            CVector2D at = closest;
                            ledge.pos.x = at.x;
                            ledge.pos.y = at.y;
                            ledge.point.x = at.x;
                            ledge.point.y = at.y;
                            ledge.cell = key;
                            ledge.side = side;
                        }
                    }
                }
            }
        }
    }

    UnkAIPathCandidate_l10a164& last = out->c[2];
    {
        UnkTracked_l10a164* tracked = static_cast<UnkTracked_l10a164*>(target->field_0x1f8);
        UnkNavMeshHit hit = tracked->vtable->vf_0x2d8(tracked);
        u16 cell = hit.cell;
        u8 side = hit.side;
        last.side = side;
        last.cell = cell;
        last.point.x = hit.point.x;
        last.point.y = hit.point.y;
    }
    last.pos.x = last.point.x;
    last.pos.y = last.point.y;
    return true;
}
