// CBossAIComponent unit: hands the camera to the boss's camera controller or back to the default one,
// locking or unlocking the boss's doors on the way. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkLifeHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU367.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkCameraOwner;
struct UnkBossAICanAct_b49;
struct UnkBossDoorAI_ovb0102;
struct UnkBossCameraCtrl_ovb0008;
struct UnkCamComp6_ovb5;
struct UnkCamCtrl_ovb5;
struct UnkDoorLock;
struct UnkZiplineLink_b49;

void fn_71003ad014(UnkCameraOwner* self, bool flag);
bool fn_71003ad694(UnkBossAICanAct_b49* self);
void CBossAIComponent_LockDoors(UnkBossDoorAI_ovb0102* self, bool locked);
bool CBossCameraCtrl_HasTarget(UnkBossCameraCtrl_ovb0008* self, UnkWeakTarget* target);
void fn_71010e5da4(UnkCamComp6_ovb5* self, UnkCamCtrl_ovb5* ctrl, bool flag, bool a, bool b);

// The boss camera settings of the linked object: the controller at +0x30 and its name at +0x48.
struct UnkBossCamSettings_l3ae428 {
    u8 pad_0x0[0x30];
    u8 ctrl[0x18];  // +0x30
    CStrId name;    // +0x48
};
UnkBossCamSettings_l3ae428* fn_71003aff78(UnkWeakTarget* target);
const base::reflection::CClass* fn_7100d06688();  // CCharClassIgnoreBossCameraTrack::refl_GetClass
// Whether the door lock is open.
bool fn_71008d5e48(UnkDoorLock* door);

inline CStrId& BossCameraId_l3ae428() {
    static UnkGameManagerIdTable s_table asm("g_unk_7101d552d0");
    return s_table.field_0x998;
}

struct UnkCharClassObj_l3ae428 {
    void** vtable;
    u8 pad_0x8[0x90];
    u8 field_0x98[0x8];  // +0x98

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkCharClassObj_l3ae428*)>(vtable[0])(this);
    }
};

struct UnkBossOwner_l3ae428 {
    u8 pad_0x0[0x28];
    UnkCharClassObj_l3ae428* char_class;  // +0x28
    u8 pad_0x30[0x188];
    UnkLifeHolder* life;  // +0x1b8
    u8 pad_0x1c0[0x60];
    UnkAnimationComponent* animation;  // +0x220
};
static_assert(__builtin_offsetof(UnkBossOwner_l3ae428, animation) == 0x220, "layout");

struct UnkBossDoorLink_l3ae428 {
    u8 pad_0x0[0x40];
};

// The boss's doors and its camera link (at +0x146c8 of the component).
struct UnkBossArena_l3ae428 {
    UnkBossDoorLink_l3ae428* doors;  // +0x0
    u32 door_count;                  // +0x8
    u8 pad_0xc[0x5c];
    u8 camera_source[0x28];      // +0x68
    u32 camera_state;            // +0x90
    u8 pad_0x94[4];
    base::CountedRef camera;     // +0x98
    u8 pad_0xa0[0x178];
    bool door_open;              // +0x218

    // Whether one of the linked doors has a lock that is not open.
    bool AnyDoorNotOpen() {
        for (UnkBossDoorLink_l3ae428 *it = doors, *end = it + door_count; it != end; ++it) {
            WeakHandle* handle =
                *reinterpret_cast<WeakHandle**>(fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(it)));
            if (!handle || !handle->target)
                continue;
            UnkDoorLock* door = fn_71002af860(handle->target);
            if (door && !fn_71008d5e48(door))
                return true;
        }
        return false;
    }

    // The camera handle, resolved from the source on first use (state 1 -> 2).
    WeakHandle* CameraHandle() {
        if (camera_state == 1) {
            {
                UnkRefPtr reference = fn_710023b580(camera_source);
                fn_7100234f78(&camera, reinterpret_cast<const base::CountedRef*>(&reference));
            }
            camera_state = 2;
        }
        return reinterpret_cast<WeakHandle*>(camera.ptr);
    }
};
static_assert(__builtin_offsetof(UnkBossArena_l3ae428, door_open) == 0x218, "layout");

struct UnkBossAI_l3ae428 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBossOwner_l3ae428* owner;  // +0x30
    u8 pad_0x38[0x14690];
    UnkBossArena_l3ae428 arena;   // +0x146c8

    bool vf_0x2d8() { return reinterpret_cast<bool (*)(UnkBossAI_l3ae428*)>(vtable[0x2d8 / 8])(this); }
    bool vf_0x828() { return reinterpret_cast<bool (*)(UnkBossAI_l3ae428*)>(vtable[0x828 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkBossAI_l3ae428, arena) == 0x146c8, "layout");

struct UnkStruct_71003ae428;

void fn_71003ae428(UnkStruct_71003ae428* arg, bool release, bool lock, bool flag) {
    UnkBossAI_l3ae428* self = reinterpret_cast<UnkBossAI_l3ae428*>(arg);
    void* cameras = fn_7100defcec(g_unk_7101d47310);
    if (!cameras)
        return;
    UnkCameraCtrl* ctrl = fn_71010e389c(cameras, &BossCameraId_l3ae428());
    if (!ctrl || ctrl->vf_0x0() != fn_710074eca8())
        return;

    UnkAnimationComponent* animation = self->owner->animation;
    if ((animation && fn_710117b348(animation, fn_7100d06688())) || !release || self->vf_0x828()) {
        fn_71003ad014(reinterpret_cast<UnkCameraOwner*>(self), false);
        UnkCameraCtrl* current = fn_71010e2080(cameras);
        if (current && fn_710009d50c(current->vf_0x0(), fn_710074eca8()))
            fn_7100000790("Scenario.ActivateDefaultCamera", "b", false);
        return;
    }

    if (lock || fn_71003ad694(reinterpret_cast<UnkBossAICanAct_b49*>(self))) {
        UnkBossArena_l3ae428* arena = &self->arena;
        WeakHandle* handle = arena->CameraHandle();
        if (handle && handle->target) {
            if (UnkBossCamSettings_l3ae428* settings = fn_71003aff78(handle->target)) {
                CBossAIComponent_LockDoors(reinterpret_cast<UnkBossDoorAI_ovb0102*>(self), lock);
                if (arena->AnyDoorNotOpen()) {
                    arena->door_open = true;
                    goto check;
                }
                fn_71003ad014(reinterpret_cast<UnkCameraOwner*>(self), true);
                fn_71010e5da4(reinterpret_cast<UnkCamComp6_ovb5*>(cameras),
                              reinterpret_cast<UnkCamCtrl_ovb5*>(settings->ctrl), false, true, true);
                if (UnkCharClassObj_l3ae428* obj = self->owner->char_class) {
                    if (fn_710009d50c(obj->vf_0x0(), fn_71011abbd4())) {
                        UnkGameManager* manager = g_unk_7101d47310;
                        UnkCharClassObj_l3ae428* cls = self->owner->char_class;
                        if (cls && !fn_710009d50c(cls->vf_0x0(), fn_71011abbd4()))
                            cls = nullptr;
                        fn_7100df5cec(manager, cls->field_0x98);
                    }
                }
                if (UnkLifeHolder* life = self->owner->life) {
                    if (!life->handle || !life->handle->target) {
                        fn_710115fe20(life);
                        if (!life->handle || !life->handle->target)
                            goto apply;
                    }
                    UnkGameManager* manager = g_unk_7101d47310;
                    manager->field_0x2230 = *CSpawnPointComponent_GetField0x60TargetId(life->handle->target);
                }
            apply:
                fn_71010e4168(cameras, &settings->name, flag);
            }
        }
    }
check:
    if (CBossCameraCtrl_HasTarget(reinterpret_cast<UnkBossCameraCtrl_ovb0008*>(ctrl),
                                  reinterpret_cast<UnkWeakTarget*>(self->owner)))
        return;
    if (self->vf_0x2d8())
        return;
    CBossAIComponent_LockDoors(reinterpret_cast<UnkBossDoorAI_ovb0102*>(self), lock);
    fn_71003ad014(reinterpret_cast<UnkCameraOwner*>(self), true);
}
