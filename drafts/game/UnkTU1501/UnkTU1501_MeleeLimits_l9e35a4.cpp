// UnkTU1501 (CSamusMovement's unit): during a melee limits track, walks the navigation mesh ahead of the player,
// and holds a movement step back from every enemy along that walk that would block it. Names and layouts are
// placeholders.
#include <math.h>

#include <algorithm>

#include "base/FixedVector.h"
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CCollisionComponent.h"
#include "game/CMeleeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkElem.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkShape.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU363.h"
#include "game/UnkTileOutline.h"
#include "game/UnkXformNode.h"
#include "game/navmesh/CNavMesh.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassAIComponent.h"
#include "reflected/CCharClassAllowMeleeLimitsTrack.h"
#include "reflected/CCharClassApplyMeleeLimitsTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPath_b0151;
struct UnkNavMeshPoint_b0252;
void fn_710035debc(UnkPath_b0151* self, bool append, UnkSegment2D* seg, UnkElem* elem);
f32 fn_7100287748(UnkNavMeshPoint_b0252* self, UnkNavMesh* mesh);
const base::global::CStrId* fn_710092dfd4(bool second);

// What one movement step carries.
struct UnkStep_l9e35a4 {
    f32 dt;
    u8 pad_0x4[0x5c];
    CVector3D velocity;  // 0x60
    CVector3D applied;   // 0x6c
};

struct UnkMovement_l9e35a4;
struct UnkMovementVtable_l9e35a4 {
    u8 pad_0x0[0x290];
    f32 (*vf_0x290)(UnkMovement_l9e35a4* self);
    u8 pad_0x298[0x2d8 - 0x298];
    UnkNavMeshHit (*vf_0x2d8)(UnkMovement_l9e35a4* self);  // the side of the mesh it stands on
};

struct UnkMovement_l9e35a4 {
    UnkMovementVtable_l9e35a4* vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x20];
    CVector3D view_dir;  // 0x58
    u8 pad_0x64[0x2cdc - 0x64];
    CVector3D speed;          // 0x2cdc, the step's velocity per second
    CVector3D applied_speed;  // 0x2ce8
};
static_assert(__builtin_offsetof(UnkMovement_l9e35a4, speed) == 0x2cdc, "layout");

struct UnkMelee_l9e35a4 {
    u8 pad_0x0[0x164];
    base::FixedVector<UnkActor*, 8> targets;  // 0x164, the enemies its attack is after
};

struct UnkLife_l9e35a4 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkEnemyMovement_l9e35a4 {
    u8 pad_0x0[0x1be1];
    bool melee_limits;  // 0x1be1
};

struct UnkDamageRequest_l9e35a4;

// The enemy's CCharClassAIComponent, as the calls through its table see it.
struct UnkAIDefinition_l9e35a4 {
    virtual const base::reflection::CClass* refl_GetDynamicClass() const;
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
    // What the enemy makes of a damage request.
    virtual u32 vf_0x70(UnkActor* victim, UnkActor* attacker, UnkDamageRequest_l9e35a4* request);

    const CCharClassAIComponent* Settings() const { return reinterpret_cast<const CCharClassAIComponent*>(this); }
};

struct UnkAIHolder_l9e35a4 {
    u8 pad_0x0[0x10];
    UnkAIDefinition_l9e35a4* definition;  // 0x10
};

struct UnkAIManager_l9e35a4 {
    struct Node {
        UnkActor* actor;
        Node* next;
    };
    u8 pad_0x0[0x20];
    Node* actors;  // 0x20
};

struct UnkBox_l9e35a4 {
    f32 min_x, min_y;
    f32 max_x, max_y;
};

struct UnkMeleeTunables_l9e35a4 {
    u8 pad_0x0[0x44];
    f32 gap;  // 0x44
};

// A 2D box, returned through memory (its copy constructor is not trivial).
struct UnkSonarBounds_la0fbd8 {
    f32 min_x, min_y;
    f32 max_x, max_y;

    UnkSonarBounds_la0fbd8(const UnkSonarBounds_la0fbd8& o)
        : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};

struct UnkDamageRequest_l9e35a4 {
    u8 pad_0x0[0x8];
    WeakHandle* attacker;  // 0x8
    WeakHandle* victim;    // 0x10
    u8 pad_0x18[0x48];
    void* hit;  // 0x60
    u8 pad_0x68[0x30];
    UnkCollisionObject* collider;  // 0x98
    u8 pad_0xa0[0x14];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x48];

    UnkDamageRequest_l9e35a4() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkDamageRequest_l9e35a4() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkDamageRequest_l9e35a4) == 0x100, "layout");

// ---- The walk along the mesh ----
template <class T>
struct UnkOwnedVector_l9e35a4 : base::global::CRntVector<T> {
    explicit UnkOwnedVector_l9e35a4(u32 flags) : base::global::CRntVector<T>(flags) {}
    ~UnkOwnedVector_l9e35a4() { this->Free(); }
};

// The path walked: its outline, and the length and the mesh side of each leg.
struct UnkMeshPath_l9e35a4 : UnkTileOutline {
    UnkOwnedVector_l9e35a4<f32> lengths;    // 0x48
    UnkOwnedVector_l9e35a4<UnkElem> sides;  // 0x70
    base::FixedVector<u16, 0x800> cells;    // 0x98
    UnkNavMesh* mesh;                       // 0x10a0

    explicit UnkMeshPath_l9e35a4(UnkNavMesh* mesh_) : lengths(15), sides(15), mesh(mesh_) {}
};
static_assert(__builtin_offsetof(UnkMeshPath_l9e35a4, mesh) == 0x10a0, "layout");

// Where a walk ended, and how far that is.
struct UnkWalkEnd_l9e35a4 {
    u16 cell;
    u8 side;
    CVector2D point;
    f32 distance;

    UnkWalkEnd_l9e35a4() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkWalkEnd_l9e35a4() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};

struct UnkMeshEdge_l9e35a4 {
    u8 index;
    u8 pad_0x1[0x7];
    f32 length;        // 0x8
    CVector2D normal;  // 0xc
};

struct UnkCell_l9e35a4 {
    u16 id;
    u8 pad_0x2[0x6e];
};
struct UnkMeshCells_l9e35a4 {
    u8 pad_0x0[0x290];
    UnkCell_l9e35a4* cells;  // 0x290
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkManager_71726af468* AIManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

static inline UnkCell_l9e35a4* Cell(UnkNavMesh* mesh, u16 index) {
    return &reinterpret_cast<UnkMeshCells_l9e35a4*>(mesh)->cells[index];
}

static inline UnkMeshEdge_l9e35a4* EdgeOf(UnkCell_l9e35a4* cell, const u8* side) {
    return reinterpret_cast<UnkMeshEdge_l9e35a4*>(fn_71002afbe4(reinterpret_cast<UnkNavMeshCell*>(cell), side));
}

// The segment of one side of a cell.
struct UnkSide_l9e35a4 : UnkNavMeshSideSegment {
    UnkSide_l9e35a4(const UnkCell_l9e35a4* cell, const u8* side) {
        start.x = 0.0f;
        start.y = 0.0f;
        end.x = 0.0f;
        end.y = 0.0f;
        field_0x10 = -1.0f;
        fn_71002afea8(reinterpret_cast<const UnkNavMeshCell*>(cell), side, this);
    }
    const CVector2D& Far(bool forward) const { return forward ? end : start; }
    // Moving either end makes the cached length (field_0x10) unknown again.
    void Move(CVector2D* point, f32 x, f32 y) {
        field_0x10 = -1.0f;
        point->x = x;
        point->y = y;
    }
};

static inline void CopyPoint(CVector2D* to, const CVector2D& from) {
    to->x = from.x;
    to->y = from.y;
}

static inline bool IsTooSteep(const UnkMeshEdge_l9e35a4* edge, f32 limit) {
    return !(Dot(edge->normal, CVector2D{-1.0f, -0.0f}) <= limit);
}

// Adds a side to the path, from the point the walk starts at when it is that point's side.
static inline void AddSide(UnkMeshPath_l9e35a4& path, const UnkNavMeshHit& from, UnkCell_l9e35a4* cell,
                           UnkMeshEdge_l9e35a4* edge, bool forward) {
    UnkSide_l9e35a4 side(cell, &edge->index);
    if (from.cell == cell->id && from.side == edge->index) {
        if (forward)
            side.Move(&side.start, from.point.x, from.point.y);
        else
            side.Move(&side.end, from.point.x, from.point.y);
    }
    UnkIdKindKey key(cell->id, edge->index);
    fn_710035debc(reinterpret_cast<UnkPath_b0151*>(&path), forward, reinterpret_cast<UnkSegment2D*>(&side),
                  reinterpret_cast<UnkElem*>(&key));
}

// Walks the mesh from `from`, which is `along` of the way down its side, until a side is too steep or the last.
static inline UnkWalkEnd_l9e35a4 Walk(UnkNavMesh* mesh, const UnkNavMeshHit& from, f32 along, const CVector2D& widths,
                                      bool forward, u32 flags, f32 steepest, UnkMeshPath_l9e35a4& path) {
    UnkWalkEnd_l9e35a4 end;
    if (!from.IsValid())
        return end;
    UnkCell_l9e35a4* first_cell = Cell(mesh, from.cell);
    UnkMeshEdge_l9e35a4* first_edge = EdgeOf(first_cell, &from.side);
    UnkSide_l9e35a4 first_side(first_cell, &from.side);
    end.distance = 0.0f;
    end.cell = from.cell;
    end.side = from.side;
    end.point = first_side.start + (first_side.end - first_side.start) * along;
    if (IsTooSteep(first_edge, steepest))
        return end;
    AddSide(path, from, first_cell, first_edge, forward);
    f32 left = forward ? 1.0f - along : along;
    end.distance = left * first_edge->length;
    CopyPoint(&end.point, first_side.Far(forward));
    // The side the walk is at: the first, then the last one it ended on.
    const u16* at_cell = &from.cell;
    const u8* at_side = &from.side;
    for (;;) {
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        if (!fn_710027c460(mesh, *at_cell, *at_side, forward, &widths, flags, &next_cell, &next_side))
            return end;
        UnkCell_l9e35a4* cell = Cell(mesh, next_cell);
        UnkMeshEdge_l9e35a4* edge = EdgeOf(cell, &next_side);
        if (IsTooSteep(edge, steepest))
            return end;
        AddSide(path, from, cell, edge, forward);
        UnkSide_l9e35a4 side(cell, &next_side);
        end.distance = edge->length + end.distance;
        end.cell = next_cell;
        end.side = next_side;
        CopyPoint(&end.point, side.Far(forward));
        at_cell = &end.cell;
        at_side = &end.side;
    }
}

// ---- The enemies ----
static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

static inline CVector3D Scale(f32 s, const CVector3D& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

static inline UnkAIDefinition_l9e35a4* DefinitionOf(UnkAIHolder_l9e35a4* ai) {
    UnkAIDefinition_l9e35a4* definition = ai->definition;
    if (!definition)
        return nullptr;
    return fn_710009d50c(definition->refl_GetDynamicClass(), CCharClassAIComponent::refl_GetClass()) ? definition
                                                                                                     : nullptr;
}

// Whether an enemy has all that a melee limit needs, and is alive.
static inline bool CanBeLimited(const UnkAIDefinition_l9e35a4* definition, const UnkLife_l9e35a4* life,
                                const UnkEnemyMovement_l9e35a4* movement, const UnkCollisionContainer* collision) {
    return definition && life && movement && collision && life->state != 2;
}

// Whether an enemy the melee is after is left alone: one with a reaction for big enemies, or outside its limits.
static inline bool IsLeftAlone(const UnkAIDefinition_l9e35a4* definition, bool limited) {
    return definition->Settings()->bMeleeBigAIReaction || !limited;
}

void fn_71009e35a4(UnkMovement_l9e35a4* self, UnkStep_l9e35a4* step) {
    self->speed = Scale(1.0f / step->dt, step->velocity);
    self->applied_speed = Scale(1.0f / step->dt, step->applied);
    if (!fn_710117b348(static_cast<UnkAnimationComponent*>(self->owner->field_0x220),
                       CCharClassApplyMeleeLimitsTrack::refl_GetClass()))
        return;
    UnkMelee_l9e35a4* melee = static_cast<UnkMelee_l9e35a4*>(self->owner->field_0x2f8);
    if (!melee || melee->targets.count == 0)
        return;
    s32 applied_sign = Sign(self->applied_speed.x);
    s32 speed_sign = Sign(self->speed.x);
    const base::global::CStrId* name = fn_710092dfd4(fn_710092b6f8(melee));
    UnkCollisionObject* collider = fn_71008640a4(self->owner->field_0x2a0, name);
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    if (!mesh)
        return;

    f32 facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2];
    f32 steepest = self->vtable->vf_0x290(self);
    UnkMeshPath_l9e35a4 path(mesh);
    UnkNavMeshHit from = self->vtable->vf_0x2d8(self);
    if (!from.IsValid())
        return;
    {
        UnkNavMesh* current = NavMeshManager()->navmesh;
        f32 along = fn_7100287748(reinterpret_cast<UnkNavMeshPoint_b0252*>(&from), mesh);
        UnkWalkEnd_l9e35a4 end = Walk(current, from, along, CVector2D{45.0f, 45.0f}, facing > 0.0f, 0, steepest, path);

        UnkShape* shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(self));
        if (shape->field_0x60)
            shape->vf_0x98();
        const UnkBox_l9e35a4& own = reinterpret_cast<const UnkBox_l9e35a4&>(shape->field_0x40);

        for (UnkAIManager_l9e35a4::Node* node = reinterpret_cast<UnkAIManager_l9e35a4*>(AIManager())->actors; node;
             node = node->next) {
            UnkActor* enemy = node->actor;
            if (!enemy)
                continue;
            UnkAIHolder_l9e35a4* ai = static_cast<UnkAIHolder_l9e35a4*>(enemy->field_0x240);
            UnkAIDefinition_l9e35a4* definition = ai ? DefinitionOf(ai) : nullptr;
            UnkLife_l9e35a4* life = static_cast<UnkLife_l9e35a4*>(enemy->field_0x1b8);
            UnkCollisionContainer* collision = enemy->field_0x2a0;
            UnkEnemyMovement_l9e35a4* movement = static_cast<UnkEnemyMovement_l9e35a4*>(enemy->field_0x218);
            UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(enemy->field_0x220);
            if (movement)
                movement->melee_limits = false;
            if (!CanBeLimited(definition, life, movement, collision))
                continue;

            UnkSonarBounds_la0fbd8 bounds = fn_71008653c0(collision, 0x100, 0);
            f32 distance = 3.4028235e38f;
            CVector2D top = {(bounds.min_x + bounds.max_x) * 0.5f, bounds.max_y};
            if (!fn_71001176e8(reinterpret_cast<UnkShakernautArea_b65a4*>(&path), &top, reinterpret_cast<u32*>(&distance),
                               nullptr, 0, (bounds.max_x - bounds.min_x) * 1.5f))
                continue;
            f32 height = (bounds.max_y - bounds.min_y) + (own.max_y - own.min_y);
            UnkActor** targets_end = melee->targets.items() + melee->targets.count;
            UnkActor** target = std::find(melee->targets.items(), targets_end, enemy);
            if (!(distance <= height))
                continue;
            if (target != targets_end) {
                UnkActor* first = melee->targets.items()[0];
                UnkRobotSoldierAI_A2_b69* state = reinterpret_cast<UnkRobotSoldierAI_A2_b69*>(ai);
                bool limited = fn_71011057fc(state) || fn_710110583c(state) ||
                               fn_710117b348(animation, CCharClassAllowMeleeLimitsTrack::refl_GetClass());
                if (first == enemy && IsLeftAlone(definition, limited))
                    continue;
            } else {
                // Whether the enemy would let the player's melee hit it.
                u32 answer;
                {
                    UnkDamageRequest_l9e35a4 request;
                    request.flags = 0x40000;
                    fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), 0.0f);
                    request.hit = nullptr;
                    AssignRef(&request.victim, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(enemy)));
                    AssignRef(&request.attacker, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
                    request.collider = collider;
                    answer = definition->vf_0x70(enemy, self->owner, &request);
                }
                switch (answer) {
                case 1:
                case 2:
                    continue;
                }
            }

            if (UnkAnimationComponent* moving = static_cast<UnkAnimationComponent*>(enemy->field_0x220)) {
                // An enemy that moves away from where the player looks is no obstacle.
                UnkStruct_71007142e8 motion;
                fn_71007142e8(&motion);
                fn_7101179d08(moving, &motion, &g_unk_717270ec54);
                base::math::Vector3 angle = reinterpret_cast<Transform*>(enemy->field_0x38)->GetAngle();
                base::math::Vector3 moved =
                    fn_7100714d78(&motion.xform, reinterpret_cast<const base::math::Matrix44*>(&angle));
                const CVector3D& way = reinterpret_cast<const CVector3D&>(moved);
                if (LengthSq(way) > 0.1f && Dot(Normalized(way), self->view_dir) < -0.1f)
                    continue;
            }

            f32 needed =
                reinterpret_cast<UnkMeleeTunables_l9e35a4&>(g_tunable_ability_component).gap + (own.max_x - own.min_x) * 0.5f;
            f32 edge = facing > 0.0f ? bounds.min_x : bounds.max_x;
            f32 room = fabsf(edge - from.point.x) - fabsf(step->applied.x);
            needed += definition->Settings()->fDashMeleeLimitToAdd;
            if (room < needed) {
                f32 excess = needed - room;
                step->applied.x -= excess * applied_sign;
                step->velocity.x -= excess * speed_sign;
            }
            movement->melee_limits = true;
        }
    }
}
