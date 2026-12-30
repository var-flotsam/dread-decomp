// UnkTU1501 (CSamusMovement's unit): during a melee limits track, walks the navigation mesh ahead of the player,
// and holds a movement step back from every enemy along that walk that would block it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

// Reads one side of a cell.
static inline void ReadSide(UnkNavMeshSideSegment* segment, const UnkCell_l9e35a4* cell, const u8* side) {
    segment->start.x = 0.0f;
    segment->start.y = 0.0f;
    segment->end.x = 0.0f;
    segment->end.y = 0.0f;
    segment->field_0x10 = -1.0f;
    fn_71002afea8(reinterpret_cast<const UnkNavMeshCell*>(cell), side, segment);
}

// The end of a side that the walk reaches.
static inline const CVector2D& FarEnd(const UnkNavMeshSideSegment& segment, bool forward) {
    return forward ? segment.end : segment.start;
}

// Moving either end of a side makes its cached length (field_0x10) unknown again.
static inline void MoveEnd(UnkNavMeshSideSegment* segment, CVector2D* point, f32 x, f32 y) {
    segment->field_0x10 = -1.0f;
    point->x = x;
    point->y = y;
}

static inline void CopyPoint(CVector2D* to, const CVector2D& from) {
    to->x = from.x;
    to->y = from.y;
}

static inline bool IsTooSteep(const UnkMeshEdge_l9e35a4* edge, f32 limit) {
    return !(Dot(edge->normal, CVector2D{-1.0f, -0.0f}) <= limit);
}

// Reads a side into `leg` and adds it to the path, from the point the walk starts at when it is that point's side.
static inline void AddSide(UnkMeshPath_l9e35a4& path, UnkNavMeshSideSegment* leg, const UnkNavMeshHit& from,
                           UnkCell_l9e35a4* cell, UnkMeshEdge_l9e35a4* edge, bool forward) {
    ReadSide(leg, cell, &edge->index);
    const bool starts_here = from.cell == cell->id && from.side == edge->index;
    const u16 id = cell->id;
    const u8 side = edge->index;
    if (starts_here) {
        if (forward)
            MoveEnd(leg, &leg->start, from.point.x, from.point.y);
        else
            MoveEnd(leg, &leg->end, from.point.x, from.point.y);
    }
    UnkIdKindKey key(id, side);
    fn_710035debc(reinterpret_cast<UnkPath_b0151*>(&path), forward, reinterpret_cast<UnkSegment2D*>(leg),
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
    UnkNavMeshSideSegment leg;
    UnkNavMeshSideSegment first_side;
    ReadSide(&first_side, first_cell, &from.side);
    end.distance = 0.0f;
    end.cell = from.cell;
    end.side = from.side;
    end.point = first_side.start + (first_side.end - first_side.start) * along;
    if (IsTooSteep(first_edge, steepest))
        return end;
    AddSide(path, &leg, from, first_cell, first_edge, forward);
    f32 left = forward ? 1.0f - along : along;
    end.distance = left * first_edge->length;
    CopyPoint(&end.point, FarEnd(first_side, forward));
    const CVector2D& leg_end = FarEnd(leg, forward);
    // The side the walk is at.
    u16 at_cell = from.cell;
    u8 at_side = from.side;
    for (;;) {
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        if (!fn_710027c460(mesh, at_cell, at_side,forward, &widths, flags, &next_cell, &next_side))
            return end;
        UnkCell_l9e35a4* cell = Cell(mesh, next_cell);
        UnkMeshEdge_l9e35a4* edge = EdgeOf(cell, &next_side);
        if (IsTooSteep(edge, steepest))
            return end;
        AddSide(path, &leg, from, cell, edge, forward);
        ReadSide(&leg, cell, &next_side);
        end.distance = edge->length + end.distance;
        CopyPoint(&end.point, leg_end);
        at_cell = next_cell;
        at_side = next_side;
        end.cell = at_cell;
        end.side = at_side;
    }
}

// ---- An actor's parts ----
static inline const base::math::Matrix44& MatrixOf(const UnkActor* actor) {
    return *reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38);
}
static inline UnkAnimationComponent* AnimationOf(const UnkActor* actor) {
    return static_cast<UnkAnimationComponent*>(actor->field_0x220);
}
static inline UnkCollisionContainer* CollisionOf(const UnkActor* actor) {
    return actor->field_0x2a0;
}
static inline UnkMelee_l9e35a4* MeleeOf(const UnkActor* actor) {
    return static_cast<UnkMelee_l9e35a4*>(actor->field_0x2f8);
}

// ---- The enemies ----
static inline bool HasTargets(const UnkMelee_l9e35a4* melee) {
    return melee && melee->targets.count != 0;
}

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

// The actor for a second read of its collision component, under another type: the order of the four null tests needs the
// tested value to be read after the movement.
struct UnkActorParts_l9e35a4 {
    u8 pad_0x0[0x2a0];
    void* collision;  // 0x2a0
};

// What the limits look at in an enemy.
struct UnkEnemyParts_l9e35a4 {
    UnkAIDefinition_l9e35a4* definition;
    UnkLife_l9e35a4* life;
    UnkCollisionContainer* collision;
    UnkEnemyMovement_l9e35a4* movement;
    UnkAnimationComponent* animation;
};

static inline base::math::Vector3 Turned(const Transform& motion, base::math::Vector3 angle) {
    return fn_7100714d78(&motion, reinterpret_cast<const base::math::Matrix44*>(&angle));
}

// The movement of an animation as the actor playing it is turned.
static inline base::math::Vector3 MovementOf(const Transform& motion, UnkActor* actor) {
    const base::math::Vector3 angle = reinterpret_cast<Transform*>(actor->field_0x38)->GetAngle();
    return Turned(motion, angle);
}

void fn_71009e35a4(UnkMovement_l9e35a4* self, UnkStep_l9e35a4* step) {
    self->speed = Scale(1.0f / step->dt, step->velocity);
    self->applied_speed = Scale(1.0f / step->dt, step->applied);
    if (!fn_710117b348(AnimationOf(self->owner), CCharClassApplyMeleeLimitsTrack::refl_GetClass()))
        return;
    UnkMelee_l9e35a4* melee = MeleeOf(self->owner);
    if (!HasTargets(melee))
        return;
    s32 applied_sign = Sign(self->applied_speed.x);
    s32 speed_sign = Sign(self->speed.x);
    const base::global::CStrId* name = fn_710092dfd4(fn_710092b6f8(melee));
    UnkCollisionObject* collider = fn_71008640a4(CollisionOf(self->owner), name);
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    if (!mesh)
        return;

    f32 facing = fn_710002614c(&MatrixOf(self->owner)).m[2];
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
            UnkEnemyParts_l9e35a4 parts;
            parts.definition = ai ? DefinitionOf(ai) : nullptr;
            parts.life = static_cast<UnkLife_l9e35a4*>(enemy->field_0x1b8);
            parts.collision = CollisionOf(enemy);
            parts.movement = static_cast<UnkEnemyMovement_l9e35a4*>(enemy->field_0x218);
            parts.animation = AnimationOf(enemy);
            void* collision = reinterpret_cast<const UnkActorParts_l9e35a4*>(enemy)->collision;
            if (parts.movement)
                parts.movement->melee_limits = false;
            // Only an enemy that is alive and has all that a limit needs.
            if (!parts.definition || !parts.life || !parts.movement)
                continue;
            if (!collision || parts.life->state == 2)
                continue;
            UnkAIDefinition_l9e35a4* definition = parts.definition;

            UnkSonarBounds_la0fbd8 bounds = fn_71008653c0(parts.collision, 0x100, 0);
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
            if (target == targets_end) {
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
                const bool accepted = answer != 1 && answer != 2;
                if (!accepted)
                    continue;
            } else {
                // The first one is left alone when it has a reaction for big enemies, or is outside its limits.
                UnkActor* first = melee->targets.items()[0];
                UnkRobotSoldierAI_A2_b69* state = reinterpret_cast<UnkRobotSoldierAI_A2_b69*>(ai);
const bool limited = fn_71011057fc(state) || fn_710110583c(state) ||
                                     fn_710117b348(parts.animation, CCharClassAllowMeleeLimitsTrack::refl_GetClass());
if (first == enemy) { const bool big = definition->Settings()->bMeleeBigAIReaction; if (big || !limited) continue; }
}

            if (UnkAnimationComponent* moving = AnimationOf(enemy)) {
                // An enemy that moves away from where the player looks is no obstacle.
                UnkStruct_71007142e8 motion;
                fn_71007142e8(&motion);
                fn_7101179d08(moving, &motion, &g_unk_717270ec54);
                const base::math::Vector3 moved = MovementOf(motion.xform, enemy);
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
            parts.movement->melee_limits = true;
        }
    }
}
