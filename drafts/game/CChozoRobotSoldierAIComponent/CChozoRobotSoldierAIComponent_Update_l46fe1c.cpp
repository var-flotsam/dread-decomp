// CChozoRobotSoldierAIComponent's unit: the per-frame update. Works out the way the owner faces, runs the follow-up
// steps and gathers the cells of the navigation mesh that the other robot soldiers stand on or move to, without the
// owner's own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkMotionRule.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU376.h"
#include "game/UnkTimeline.h"
#include "game/UnkTimelineComponent.h"
#include "game/behaviortree/CAttackAction.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern UnkFlags_71007142e8 g_unk_71726a4330;  // every motion part, built on first use
extern u64 g_unk_71726a4338;                  // its guard

// UnkFlagsAll_71007142e8() with its guard named, so that it can be told from the empty set's.
inline const UnkFlags_71007142e8& AllParts_l46fe1c() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a4338), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_71726a4338)) {
            g_unk_71726a4330.bits = ~UnkFlagsNone_71007142e8().bits & 7;
            __cxa_guard_release(&g_unk_71726a4338);
        }
    }
    return g_unk_71726a4330;
}

struct UnkRobotSoldierOnce_b60a2;
void fn_71004738e4(UnkRobotSoldierOnce_b60a2* self);
struct UnkRobotSoldierKey2_b60a2;
extern UnkRobotSoldierKey2_b60a2 g_unk_7101649818;
extern char g_unk_71726cca00[] __attribute__((visibility("hidden")));

base::reflection::ReflectedObject* fn_7100468bb8(void* object);

struct UnkRobotSoldierAI_l4706d4;
struct UnkRobotSoldierAI_l4708e8;
struct UnkRobotSoldierAI_l470cac;
struct UnkRobotSoldierAI_l470f3c;
void fn_71004706d4(UnkRobotSoldierAI_l4706d4* self, f32 dt);
void fn_71004708e8(UnkRobotSoldierAI_l4708e8* self, bool reset);
u32 fn_7100470cac(UnkRobotSoldierAI_l470cac* self);
bool fn_7100470f3c(UnkRobotSoldierAI_l470f3c* self);
void fn_7100b8b0dc(UnkTimeline* self, void* target, UnkMotionTracks* tracks, const u32* flags, f32 from, f32 to);

// The cells of the mesh that a circle touches.
struct UnkNavMesh_l27b144;
struct UnkCircle2D;
bool fn_710027b144(UnkNavMesh_l27b144* self, const UnkCircle2D* circle, u32 flags, bool flag, u32* out);

using UnkNavCells_l46fe1c = base::UnkCountedArray<u16, 1024>;

struct UnkCircle_l46fe1c {
    CVector2D center;
    f32 radius;

    UnkCircle_l46fe1c(const CVector3D& position, f32 r) {
        CVector2D point;
        fn_710007b430(&point, &position);
        center.x = point.x;
        center.y = point.y;
        radius = r;
    }
};

// The payload of the other soldier's movement: where it moves to.
struct UnkMoveTarget_l46fe1c {
    u8 pad_0x0[0x20];
    CVector2D position;
    u8 pad_0x28[0xd8];

    UnkMoveTarget_l46fe1c() { fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(this)); }
    ~UnkMoveTarget_l46fe1c() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }
};

struct UnkOtherMovement_l46fe1c {
    u8 pad_0x0[0x1870];
    u8 target[0x100];
    bool has_target;
};

struct UnkBounds_l46fe1c {
    f32 min_x, min_y, min_z;
    f32 max_x, max_y, max_z;
};
struct UnkShape_l46fe1c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBounds_l46fe1c vf_0x28(const void* transform);
    u8 transform[1];  // 0x8
};
struct UnkCollisionPart_l46fe1c {
    u8 pad_0x0[0x158];
    UnkShape_l46fe1c* shape;
};

struct UnkManagerFocus_l46fe1c {
    u8 pad_0x0[0x10];
    UnkActor* actor;
};
struct UnkManagerView_l46fe1c {
    u8 pad_0x0[0x2b0];
    UnkManagerFocus_l46fe1c* focus;
};

struct UnkRegistered_l46fe1c {
    u8 pad_0x0[0x18];
    UnkActor* actor;
};
struct UnkEntry_l46fe1c {
    u8 pad_0x0[0x10];
    UnkRegistered_l46fe1c* object;
};
struct UnkEntryList_l46fe1c {
    UnkEntry_l46fe1c** data;
    u32 count;
    UnkEntry_l46fe1c** begin() { return data; }
    UnkEntry_l46fe1c** end() { return data + count; }
};

struct UnkRobotSoldierState_l46fe1c {
    f32 timer;
    bool flag;
    u8 pad_0x5[0x5b];
    f32 field_0x60;
    f32 field_0x64;
    u8 pad_0x68[4];
    u32 field_0x6c;
};

struct UnkRobotSoldierAI_l46fe1c {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x14b1c - 0x38];
    UnkRobotSoldierState_l46fe1c state;
    u8 pad_0x14b8c[0x27618 - 0x14b8c];
    Vector3 facing;
    u8 pad_0x27624[0x27768 - 0x27624];
    base::global::CRntVector<u16> cells;
    u8 pad_0x27790[4];
    f32 idle_time;
};

static inline UnkManagerView_l46fe1c* Manager_l46fe1c() {
    if (!g_unk_71726af468) {
        auto* manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return reinterpret_cast<UnkManagerView_l46fe1c*>(g_unk_71726af468);
}

static inline UnkNavMeshManager* NavMeshes_l46fe1c() {
    if (!g_unk_71726a4510) {
        auto* manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return g_unk_71726a4510;
}

static inline const Matrix44& ActorMatrix_l46fe1c(const UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const Matrix44*>(&actor->field_0x38));
}

static inline Vector3 Forward_l46fe1c(const Matrix44& m) { return Vector3(m.m[2], m.m[6], m.m[10]); }

// The matrix without its translation.
static inline Matrix44 Rotation_l46fe1c(const Matrix44& m) {
    Matrix44 r;
    base::math::CopyMatrix(&r, m);
    r.m[3] = 0.0f;
    r.m[7] = 0.0f;
    r.m[11] = 0.0f;
    return r;
}

static inline CVector3D Position_l46fe1c(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline void CellsInCircle_l46fe1c(UnkNavMesh* mesh, const UnkCircle_l46fe1c& circle, UnkNavCells_l46fe1c& out) {
    fn_710027b144(reinterpret_cast<UnkNavMesh_l27b144*>(mesh), reinterpret_cast<const UnkCircle2D*>(&circle), 1, true,
                  &out.count);
}

static inline bool Contains_l46fe1c(UnkNavCells_l46fe1c& cells, const u16& cell) {
    bool found = false;
    for (u16 *it = cells.begin(), *end = cells.end(); it != end; ++it) {
        const bool match = cell == *it;
        found |= match;
        if (match)
            break;
    }
    return found;
}

// Adds the found cells that aren't among the owner's.
static inline void AddOthers_l46fe1c(base::global::CRntVector<u16>& cells, UnkNavCells_l46fe1c& own,
                                     UnkNavCells_l46fe1c& found) {
    for (const u16& cell : found)
        if (!Contains_l46fe1c(own, cell))
            cells.PushBack(cell);
}

// Copies out where the movement leads, if it leads anywhere.
static inline bool GetTarget_l46fe1c(const UnkOtherMovement_l46fe1c* movement, UnkMoveTarget_l46fe1c* out) {
    if (!movement->has_target)
        return false;
    fn_71002b5c90(reinterpret_cast<UnkObject_0x100*>(out), reinterpret_cast<const UnkObject_0x100*>(movement->target));
    return movement->has_target;
}

// NON_MATCHING(minor): other registers in the second loop that adds the found cells.
void fn_710046fe1c(UnkRobotSoldierAI_l46fe1c* self, f32 dt) {
    UnkManagerFocus_l46fe1c* focus = Manager_l46fe1c()->focus;
    if (focus && focus->actor && focus->actor != self->owner) {
        self->idle_time += dt;
        return;
    }
    dt = self->idle_time + dt;
    self->idle_time = 0.0f;
    UnkRobotSoldierState_l46fe1c& state = self->state;
    self->facing = Forward_l46fe1c(ActorMatrix_l46fe1c(self->owner));

    void* movement = self->owner->field_0x218;
    if (movement && fn_71010cab0c(movement)) {
        const u64 key = 0xf4061ff25a2163d6ull;
        auto* timeline =
            static_cast<UnkTimeline*>(fn_7101177d2c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), key));
        if (timeline) {
            f32 from = fn_710117808c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), key);
            f32 length = fn_7101177e24(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), key) - from;
            UnkStruct_71007142e8 motion;
            fn_71007142e8(&motion);
            {
                UnkMotionTracks* tracks = timeline->tracks;
                UnkFlags_71007142e8 flags = AllParts_l46fe1c();
                fn_7100b8b0dc(timeline, &motion, tracks, &flags.bits, from, length);
            }
            const Matrix44& base = ActorMatrix_l46fe1c(self->owner);
            Matrix44 turned = fn_71000127c8(
                base, Rotation_l46fe1c(fn_710002614c(reinterpret_cast<const Matrix44*>(&motion.xform))));
            self->facing = Forward_l46fe1c(turned);
        }
    }

    fn_71004706d4(reinterpret_cast<UnkRobotSoldierAI_l4706d4*>(self), dt);
    bool ready = false;
    if (state.timer >= g_tunable_char_class_chozo_robot_soldier_ai_component.fTimeToChargeBeam) {
        auto* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        ready = !animation || fn_710117b348(animation, fn_7100d272e8());
    }
    if (ready) {
        fn_71004738e4(reinterpret_cast<UnkRobotSoldierOnce_b60a2*>(self));
    } else if (state.flag) {
        state.flag = false;
        if (auto* timelines = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8))
            fn_7100a2b7b8(timelines, reinterpret_cast<const u64*>(&g_unk_7101649818));
    }
    fn_71004708e8(reinterpret_cast<UnkRobotSoldierAI_l4708e8*>(self), false);
    state.field_0x6c = fn_7100470cac(reinterpret_cast<UnkRobotSoldierAI_l470cac*>(self));
    fn_7100470f3c(reinterpret_cast<UnkRobotSoldierAI_l470f3c*>(self));
    if (state.field_0x60 >= 0.0f)
        state.field_0x60 = dt + state.field_0x60;
    if (state.field_0x64 >= 0.0f)
        state.field_0x64 = dt + state.field_0x64;

    UnkNavCells_l46fe1c own;
    own.count = 0;
    f32 radius = self->owner->field_0x37c;
    UnkNavMesh* mesh = NavMeshes_l46fe1c()->navmesh;
    using GetPart = UnkCollisionPart_l46fe1c* (*)(void* self);
    UnkCollisionPart_l46fe1c* part =
        movement ? (*reinterpret_cast<GetPart**>(movement))[0x2a8 / 8](movement) : nullptr;
    UnkShape_l46fe1c* shape = part ? part->shape : nullptr;
    const bool has_mesh = mesh != nullptr;
    if (has_mesh && shape) {
        {
            UnkBounds_l46fe1c bounds = shape->vf_0x28(shape->transform);
            f32 dx = bounds.max_x - bounds.min_x;
            f32 dy = bounds.max_y - bounds.min_y;
            f32 dz = bounds.max_z - bounds.min_z;
            radius = sqrtf(dx * dx + dy * dy + dz * dz) * 0.5f;
        }
        UnkCircle_l46fe1c circle(Position_l46fe1c(self->owner), radius);
        CellsInCircle_l46fe1c(mesh, circle, own);
    }

    self->cells.count = 0;
    auto* entries = reinterpret_cast<UnkEntryList_l46fe1c*>(
        fn_7100de94cc(g_unk_7101d47310, reinterpret_cast<const u64*>(g_unk_71726cca00)));
    for (UnkEntry_l46fe1c* entry : *entries) {
        UnkRegistered_l46fe1c* object = entry ? entry->object : nullptr;
        if (reinterpret_cast<UnkRobotSoldierAI_l46fe1c*>(object) == self || !object->actor)
            continue;
        auto* other = reinterpret_cast<UnkOtherMovement_l46fe1c*>(
            fn_7100468bb8(object->actor));
        void* attack = fn_71003729a8(reinterpret_cast<UnkAttackActor_ovb0128*>(object->actor));
        if (!has_mesh || !attack)
            continue;
        UnkNavCells_l46fe1c found;
        found.count = 0;
        UnkCircle_l46fe1c circle(Position_l46fe1c(object->actor), radius);
        CellsInCircle_l46fe1c(mesh, circle, found);
        AddOthers_l46fe1c(self->cells, own, found);
        const bool moving = fn_71010cc3a4(other) == 4;
        UnkMoveTarget_l46fe1c target;
        if (moving && GetTarget_l46fe1c(other, &target)) {
            const f32 x = target.position.x;
            const f32 y = target.position.y;
            circle.center.x = x;
            circle.center.y = y;
            CellsInCircle_l46fe1c(mesh, circle, found);
            AddOthers_l46fe1c(self->cells, own, found);
        }
    }
    fn_71003ae15c(reinterpret_cast<UnkBossAI_l3ae15c*>(self), dt);
}
