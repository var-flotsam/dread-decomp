// CChozoRobotSoldierAIComponent unit: the per-frame update. Gathers the owner's facing, the cells of the
// navigation mesh the owner and the other registered objects stand on, and runs the follow-up steps.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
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
#include "game/CAnimationComponent.h"
#include "game/behaviortree/CAttackAction.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkRobotSoldierTuning_ovb0002 {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;  // the timer's limit
    u8 pad_0x30[0x20];
    f32 field_0x50;  // a chance, 0 to 1
};
struct UnkRobotSoldierOnce_b60a2;
void fn_71004738e4(UnkRobotSoldierOnce_b60a2* self);
struct UnkRobotSoldierKey2_b60a2;
extern UnkRobotSoldierKey2_b60a2 g_unk_7101649818;
extern char g_unk_71726cca00[] __attribute__((visibility("hidden")));

struct UnkRobotSoldierAI_l46fe1c;
struct UnkBossAI_l3ae15c;
void fn_71004706d4(UnkRobotSoldierAI_l46fe1c* self, f32 dt);
void fn_71004708e8(UnkRobotSoldierAI_l46fe1c* self, u32 arg);
u32 fn_7100470cac(UnkRobotSoldierAI_l46fe1c* self);
void fn_7100470f3c(UnkRobotSoldierAI_l46fe1c* self);
void fn_71003ae15c(UnkBossAI_l3ae15c* self, f32 dt);
f32 fn_7101177e24(UnkAnimationComponent* self, u64 key);
void fn_7100b8b0dc(UnkTimeline* self, void* target, UnkMotionTracks* tracks, const u32* flags, f32 from, f32 to);

// The cells found by a query: a count and then up to a thousand cell indices.
struct alignas(8) UnkNavCells_l46fe1c {
    u32 count;
    u16 cells[0x400];
};
bool fn_710027b144(UnkNavMesh* mesh, const CVector3D* area, u32 a, u32 b, UnkNavCells_l46fe1c* out);

struct UnkMovementPayload_l46fe1c {
    u8 pad_0x0[0x20];
    f32 x;
    f32 y;
    u8 pad_0x28[0xd8];
};
struct UnkPayload_l46fe1c {
    UnkMovementPayload_l46fe1c data;
    UnkPayload_l46fe1c() { fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(this)); }
    ~UnkPayload_l46fe1c() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }
};

struct UnkOtherMovement_l46fe1c {
    u8 pad_0x0[0x1870];
    u8 payload[0x100];
    bool has_payload;
};
UnkOtherMovement_l46fe1c* fn_7100468bb8(UnkActor* actor);

struct UnkBounds_l46fe1c {
    f32 min_x, min_y, min_z;
    f32 max_x, max_y, max_z;
};
struct UnkCollider_l46fe1c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBounds_l46fe1c vf_0x28(const void* transform);
};
struct UnkMovementActor_l46fe1c {
    u8 pad_0x0[0x158];
    UnkCollider_l46fe1c* collider;
};

struct UnkRegistered_l46fe1c {
    u8 pad_0x0[0x18];
    UnkActor* actor;
};
struct UnkEntry_l46fe1c {
    u8 pad_0x0[0x10];
    UnkRegistered_l46fe1c* field_0x10;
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
    CVector3D facing;
    u8 pad_0x27624[0x27768 - 0x27624];
    base::global::CRntVector<u16> cells;
    u8 pad_0x27790[4];
    f32 idle_time;
};

static void AddNewCells(UnkRobotSoldierAI_l46fe1c* self, const UnkNavCells_l46fe1c& own, const UnkNavCells_l46fe1c& found) {
    for (u32 i = 0; i < found.count; ++i) {
        u16 cell = found.cells[i];
        bool known = false;
        for (u32 j = 0; j < own.count; ++j)
            if (own.cells[j] == cell) {
                known = true;
                break;
            }
        if (!known)
            self->cells.PushBack(cell);
    }
}

void fn_710046fe1c(UnkRobotSoldierAI_l46fe1c* self, f32 dt) {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    struct UnkHolder {
        u8 pad_0x0[0x10];
        void* field_0x10;
    };
    struct UnkManagerView {
        u8 pad_0x0[0x2b0];
        UnkHolder* field_0x2b0;
    };
    UnkManagerView* view = reinterpret_cast<UnkManagerView*>(manager);
    if (view->field_0x2b0 && view->field_0x2b0->field_0x10 && view->field_0x2b0->field_0x10 != self->owner) {
        self->idle_time += dt;
        return;
    }
    dt += self->idle_time;
    self->idle_time = 0.0f;
    UnkActor* owner = self->owner;
    const base::math::Matrix44& owner_matrix = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&owner->field_0x38));
    CVector3D direction = {owner_matrix.m[2], owner_matrix.m[6], owner_matrix.m[10]};
    self->facing = direction;

    void* movement = self->owner->field_0x218;
    if (movement && fn_71010cab0c(movement)) {
        void* animation = self->owner->field_0x220;
        UnkTimeline* timeline = static_cast<UnkTimeline*>(fn_7101177d2c(
            static_cast<UnkAnimationComponent*>(animation), 0xf4061ff25a2163d6ull));
        if (timeline) {
            f32 from = fn_710117808c(static_cast<UnkAnimationComponent*>(animation), 0xf4061ff25a2163d6ull);
            f32 to = fn_7101177e24(static_cast<UnkAnimationComponent*>(animation), 0xf4061ff25a2163d6ull);
            UnkStruct_71007142e8 motion;
            fn_71007142e8(&motion);
            UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
            fn_7100b8b0dc(timeline, &motion, timeline->tracks, &flags.bits, from, to - from);
            const base::math::Matrix44& base = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&self->owner->field_0x38));
            const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&motion));
            base::math::Matrix44 local;
            local.m[0] = m.m[0];
            local.m[1] = m.m[1];
            local.m[2] = m.m[2];
            local.m[3] = 0.0f;
            local.m[4] = m.m[4];
            local.m[5] = m.m[5];
            local.m[6] = m.m[6];
            local.m[7] = 0.0f;
            local.m[8] = m.m[8];
            local.m[9] = m.m[9];
            local.m[10] = m.m[10];
            local.m[11] = 0.0f;
            local.m[12] = m.m[12];
            local.m[13] = m.m[13];
            local.m[14] = m.m[14];
            local.m[15] = m.m[15];
            base::math::Matrix44 result = fn_71000127c8(base, local);
            CVector3D moved = {result.m[2], result.m[6], result.m[10]};
            self->facing = moved;
        }
    }
    fn_71004706d4(self, dt);
    if (self->state.timer >= g_tunable_char_class_chozo_robot_soldier_ai_component.field_0x2c) {
        UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        if (!animation || fn_710117b348(animation, fn_7100d272e8()))
            fn_71004738e4(reinterpret_cast<UnkRobotSoldierOnce_b60a2*>(self));
        else
            goto flag;
    } else {
    flag:
        if (self->state.flag) {
            self->state.flag = false;
            if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8))
                fn_7100a2b7b8(timeline, reinterpret_cast<const u64*>(&g_unk_7101649818));
        }
    }
    fn_71004708e8(self, 0);
    self->state.field_0x6c = fn_7100470cac(self);
    fn_7100470f3c(self);
    if (!(self->state.field_0x60 < 0.0f))
        self->state.field_0x60 = dt + self->state.field_0x60;
    if (!(self->state.field_0x64 < 0.0f))
        self->state.field_0x64 = dt + self->state.field_0x64;

    UnkNavCells_l46fe1c own;
    own.count = 0;
    f32 radius = self->owner->field_0x37c;
    UnkNavMeshManager* nav = g_unk_71726a4510;
    if (!nav) {
        nav = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(nav);
        g_unk_71726a4510 = nav;
    }
    UnkNavMesh* mesh = nav->navmesh;
    if (movement) {
        auto* actor = reinterpret_cast<UnkMovementActor_l46fe1c* (*)(void*)>(
            (*reinterpret_cast<void***>(movement))[0x2a8 / 8])(movement);
        if (actor && mesh && actor->collider) {
            UnkBounds_l46fe1c b = actor->collider->vf_0x28(reinterpret_cast<const char*>(actor->collider) + 8);
            f32 dx = b.max_x - b.min_x;
            f32 dy = b.max_y - b.min_y;
            f32 dz = b.max_z - b.min_z;
            radius = sqrtf(dx * dx + dy * dy + dz * dz) * 0.5f;
            CVector3D p = {self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64};
            CVector2D p2;
            fn_710007b430(&p2, &p);
            CVector3D area = {p2.x, p2.y, radius};
            fn_710027b144(mesh, &area, 1, 1, &own);
        }
    }
    self->cells.count = 0;
    UnkGameManagerIdList* list = fn_7100de94cc(g_unk_7101d47310, reinterpret_cast<const u64*>(g_unk_71726cca00));
    UnkEntryList_l46fe1c* entries = reinterpret_cast<UnkEntryList_l46fe1c*>(list);
    for (UnkEntry_l46fe1c* entry : *entries) {
        UnkRegistered_l46fe1c* other = entry ? entry->field_0x10 : nullptr;
        if (reinterpret_cast<void*>(other) == reinterpret_cast<void*>(self))
            continue;
        UnkActor* actor = other->actor;
        if (!actor)
            continue;
        UnkOtherMovement_l46fe1c* other_movement = fn_7100468bb8(actor);
        void* attack = fn_71003729a8(reinterpret_cast<UnkAttackActor_ovb0128*>(actor));
        if (!mesh || !attack)
            continue;
        UnkNavCells_l46fe1c found;
        found.count = 0;
        CVector3D p = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
        CVector2D p2;
        fn_710007b430(&p2, &p);
        CVector3D area = {p2.x, p2.y, radius};
        fn_710027b144(mesh, &area, 1, 1, &found);
        AddNewCells(self, own, found);
        UnkPayload_l46fe1c payload;
        if (fn_71010cc3a4(other_movement) == 4 && other_movement->has_payload) {
            fn_71002b5c90(reinterpret_cast<UnkObject_0x100*>(&payload), reinterpret_cast<const UnkObject_0x100*>(other_movement->payload));
            if (other_movement->has_payload) {
                area.x = payload.data.x;
                area.y = payload.data.y;
                fn_710027b144(mesh, &area, 1, 1, &found);
                AddNewCells(self, own, found);
            }
        }
    }
    fn_71003ae15c(reinterpret_cast<UnkBossAI_l3ae15c*>(self), dt);
}
