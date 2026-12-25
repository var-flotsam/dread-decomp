// Unit 811 (CEmmyAIComponent): fills a tracking record for an actor: a weak reference to it, the time, its
// position (given, or its movement's) and navmesh cell, and what kind of state it is in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU372.h"
#include "game/UnkTU55.h"
#include "game/UnkTU811.h"
#include "game/UnkVec3Bits.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharacterMovement.h"
#include "types.h"

struct UnkPlace;
struct UnkHelper;
struct UnkTunableManager_ldaad48;

bool fn_7100daad48(UnkTunableManager_ldaad48* self, u32 key, void* target);

struct UnkFrameClock_l546d18 {
    u8 pad_0x0[0x2c];
    f32 time;
};

struct UnkContext_l546d18 {
    u8 pad_0x0[0x611];
    u8 field_0x611;
};

struct UnkEmmyAI_l546d18 {
    u8 pad_0x0[0x14be0];
    f32 field_0x14be0;
    u8 pad_0x14be4[0x29ee0 - 0x14be4];
    UnkContext_l546d18* context;  // 0x29ee0
};
static_assert(__builtin_offsetof(UnkEmmyAI_l546d18, context) == 0x29ee0, "UnkEmmyAI_l546d18 layout");

struct UnkNavInfo_l546d18 {
    u16 cell;
    u8 pad_0x2[0x66];
    void* field_0x68;
};

// A movement component: slot 0x2d0 answers its navmesh information.
struct UnkMovement_l546d18 {
    void** vtable;

    UnkNavInfo_l546d18* vf_0x2d0() {
        return reinterpret_cast<UnkNavInfo_l546d18* (*)(UnkMovement_l546d18*)>(vtable[0x2d0 / 8])(this);
    }
};

// The state object at +0x208 of the tracked actor.
struct UnkTargetState_l546d18 {
    void** vtable;
    u8 pad_0x8[0xf1];
    u8 field_0xf9;
    u8 pad_0xfa[0x5398 - 0xfa];
    u8 field_0x5398;

    bool vf_0x3b8() {
        return reinterpret_cast<bool (*)(UnkTargetState_l546d18*)>(vtable[0x3b8 / 8])(this);
    }
};

struct UnkTrackInfo_l546d18 {
    WeakHandle* handle;
    u32 id;
    f32 time;
    base::math::CVector2D pos;
    u16 cell;
    u8 field_0x1a;
    u8 field_0x1b;
    u32 kind;

    UnkTargetState_l546d18* State() const {
        return static_cast<UnkTargetState_l546d18*>(reinterpret_cast<UnkActor*>(handle->target)->field_0x208);
    }
};

static inline UnkNavMeshManager* NavManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkManager_71726af468* TunableManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

void fn_7100546d18(UnkEmmyAI_l546d18* self, UnkTrackInfo_l546d18* info, u32 id, UnkActor* actor,
                   const UnkVec3* pos) {
    if (!actor)
        return;

    bool visible = true;
    if (!self->context->field_0x611) {
        UnkMovement_l546d18* movement = static_cast<UnkMovement_l546d18*>(actor->field_0x1f0);
        if (movement &&
            fn_710009d50c(reinterpret_cast<base::reflection::ReflectedObject*>(movement)->refl_GetDynamicClass(),
                          CCharacterMovement::refl_GetClass())) {
            UnkNavInfo_l546d18* nav = movement->vf_0x2d0();
            if (nav && nav->field_0x68 && fn_71002b3c98(nav->field_0x68)) {
                if (self->field_0x14be0 > 0.0f) {
                    ResetRef(&info->handle);
                    info->id = 0;
                    info->time = -3.40282347e+38f;
                    fn_710007b444(&info->pos, &g_unk_7101649ed8);
                    info->cell = 0xffff;
                    info->field_0x1a = 0;
                    info->field_0x1b = 0;
                    info->kind = 0;
                    return;
                }
                visible = false;
            }
        }
    }

    info->field_0x1a = visible;
    info->field_0x1b = visible;
    info->id = id;
    info->time = reinterpret_cast<UnkFrameClock_l546d18*>(g_unk_7101d47328)->time;
    AssignRef(&info->handle, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(actor)));

    if (pos) {
        fn_710007b444(&info->pos, pos);
        info->cell = CNavMesh_FindCellIndexAtPoint(NavManager()->navmesh, &info->pos, 1);
        info->kind = 0;
        return;
    }

    UnkMovement_l546d18* movement = static_cast<UnkMovement_l546d18*>(actor->field_0x1f8);
    UnkVec3Bits place = fn_7100979a60(reinterpret_cast<UnkPlace*>(movement));
    fn_710007b444(&info->pos, reinterpret_cast<const UnkVec3*>(&place));
    UnkNavInfo_l546d18* nav = movement ? movement->vf_0x2d0() : nullptr;
    info->cell = nav ? nav->cell : 0xffff;
    info->kind = 0;

    if (info->handle && info->handle->target && info->State()) {
        if (fn_71009e6434(reinterpret_cast<UnkHelper*>(info->State()))) {
            info->kind = 1;
        } else if (info->State()->vf_0x3b8()) {
            info->kind = 3;
        } else if (fn_71009e12d0(info->State())) {
            info->kind = 2;
            info->pos.y += 50.0f;
        } else if (info->State()->field_0xf9) {
            if (fn_71009e8524(info->State()))
                info->kind = 5;
            else if (info->State()->field_0x5398)
                info->kind = 6;
            else
                info->kind = 4;
        }
    }

    if (fn_7100daad48(reinterpret_cast<UnkTunableManager_ldaad48*>(TunableManager()), 0, &info->pos))
        info->cell = CNavMesh_FindCellIndexAtPoint(NavManager()->navmesh, &info->pos, 1);
}
