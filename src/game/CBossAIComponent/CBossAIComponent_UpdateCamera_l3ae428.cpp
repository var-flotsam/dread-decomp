// CBossAIComponent's unit (tools/tu_map.py unit 549): hands the camera to the boss's camera controller, or back to the
// default one when the boss does not hold it, and locks the boss's doors on the way. While a door is still open the
// camera is left for later. Inferred names, layouts and comments are unchecked unless marked.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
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
using base::reflection::CClass;

struct UnkCameraOwner;
struct UnkBossAICanAct_b49;
struct UnkBossDoorAI_ovb0102;
struct UnkBossCameraCtrl_ovb0008;
struct UnkCamComp6_ovb5;
struct UnkCamCtrl_ovb5;

void fn_71003ad014(UnkCameraOwner* self, bool flag);  // Takes or releases the boss camera.
bool fn_71003ad694(UnkBossAICanAct_b49* self);         // Whether the boss may act.
void CBossAIComponent_LockDoors(UnkBossDoorAI_ovb0102* self, bool locked);
bool CBossCameraCtrl_HasTarget(UnkBossCameraCtrl_ovb0008* self, UnkWeakTarget* target);
void fn_71010e5da4(UnkCamComp6_ovb5* self, UnkCamCtrl_ovb5* ctrl, bool flag, bool a, bool b);
bool fn_71008d5e48(char* door);  // Whether the door is closed.

// The boss camera component of the object the boss links to: the controller and its name.
struct UnkBossCameraLink_l3ae428 {
    u8 pad_0x0[0x30];
    u8 ctrl[0x18];  // 0x30
    CStrId name;    // 0x48
};
UnkBossCameraLink_l3ae428* fn_71003aff78(UnkWeakTarget* target);

struct UnkBossCharClass_l3ae428 {
    void** vtable;
    u8 pad_0x8[0x90];
    u8 field_0x98[0x8];  // 0x98

    const CClass* GetClass() {
        return reinterpret_cast<const CClass* (*)(UnkBossCharClass_l3ae428*)>(vtable[0])(this);
    }
};

struct UnkBossOwner_l3ae428 {
    u8 pad_0x0[0x28];
    UnkBossCharClass_l3ae428* char_class;  // 0x28
    u8 pad_0x30[0x188];
    UnkLifeHolder* life;  // 0x1b8
    u8 pad_0x1c0[0x60];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkBossOwner_l3ae428, animation) == 0x220, "layout");

struct UnkBossDoorLink_l3ae428 {
    u8 pad_0x0[0x40];
};

// A link to an object, resolved from the source on first use (state 1 -> 2).
struct UnkBossLazyLink_l3ae428 {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    void Resolve() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(source);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
    }
    UnkWeakTarget* Get() {
        Resolve();
        WeakHandle* weak = reinterpret_cast<WeakHandle*>(handle.ptr);
        return weak ? weak->target : nullptr;
    }
};

// The boss AI component (the name is the one its callers declare).
struct UnkStruct_71003ae428 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBossOwner_l3ae428* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    base::global::CRntVector<UnkBossDoorLink_l3ae428> doors;  // 0x146c8
    u8 pad_0x146f0[0x14728 - 0x146f0];
    UnkBossLazyLink_l3ae428 camera;  // 0x14728
    u8 pad_0x14768[0x148e0 - 0x14768];
    bool camera_pending;  // 0x148e0

    bool vf_0x2d8() { return reinterpret_cast<bool (*)(UnkStruct_71003ae428*)>(vtable[0x2d8 / 8])(this); }
    bool vf_0x828() { return reinterpret_cast<bool (*)(UnkStruct_71003ae428*)>(vtable[0x828 / 8])(this); }

    // Whether the linked doors are all closed; the camera waits for one that is not.
    bool DoorsClosed() {
        for (UnkBossDoorLink_l3ae428 *it = doors.data, *end = it + doors.count; it != end; ++it) {
            WeakHandle* handle =
                *reinterpret_cast<WeakHandle**>(fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(it)));
            if (!handle || !handle->target)
                continue;
            UnkDoorLock* door = fn_71002af860(handle->target);
            if (door && !fn_71008d5e48(reinterpret_cast<char*>(door))) {
                camera_pending = true;
                return false;
            }
        }
        return true;
    }
};
static_assert(__builtin_offsetof(UnkStruct_71003ae428, camera) == 0x14728, "layout");
static_assert(__builtin_offsetof(UnkStruct_71003ae428, camera_pending) == 0x148e0, "layout");

// The object as a CCharClass, or null.
static inline UnkBossCharClass_l3ae428* AsCharClass(UnkBossCharClass_l3ae428* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->GetClass(), fn_71011abbd4()) ? object : nullptr;
}

// The spawn point the owner came from, looked up again when it is not known.
static inline UnkWeakTarget* SpawnPoint(UnkLifeHolder* life) {
    if (life->handle) {
        if (UnkWeakTarget* target = life->handle->target)
            return target;
    }
    fn_710115fe20(life);
    return life->handle ? life->handle->target : nullptr;
}

// Makes the area the owner was spawned in the current one.
static inline void SetCurrentArea(UnkBossOwner_l3ae428* owner) {
    if (!owner->life)
        return;
    if (UnkWeakTarget* spawn_point = SpawnPoint(owner->life)) {
        UnkGameManager* manager = g_unk_7101d47310;
        manager->field_0x2230 = *CSpawnPointComponent_GetField0x60TargetId(spawn_point);
    }
}

// Asks the scenario for the default camera while a boss camera is in control.
static inline void RestoreDefaultCamera(void* cameras) {
    UnkCameraCtrl* current = fn_71010e2080(cameras);
    if (current && fn_710009d50c(current->vf_0x0(), fn_710074eca8()))
        fn_7100000790("Scenario.ActivateDefaultCamera", "b", false);
}

// CLEANUP(steering): __builtin_expect: keeps the test of the controller's target laid out as the unlikely case
void fn_71003ae428(UnkStruct_71003ae428* self, bool active, bool lock, bool flag) {
    void* cameras = fn_7100defcec(g_unk_7101d47310);
    if (!cameras)
        return;
    UnkCameraCtrl* ctrl = fn_71010e389c(cameras, &GameManagerIdTable().field_0x998);
    if (!ctrl || ctrl->vf_0x0() != fn_710074eca8())
        return;

    UnkAnimationComponent* animation = self->owner->animation;
    const bool ignored = animation && fn_710117b348(animation, fn_7100d06688());
    const bool hold = !ignored && active && !self->vf_0x828();
    if (hold && (lock || fn_71003ad694(reinterpret_cast<UnkBossAICanAct_b49*>(self))) && self->camera.Get()) {
        if (UnkBossCameraLink_l3ae428* link = fn_71003aff78(self->camera.Get())) {
            CBossAIComponent_LockDoors(reinterpret_cast<UnkBossDoorAI_ovb0102*>(self), lock);
            if (self->DoorsClosed()) {
                fn_71003ad014(reinterpret_cast<UnkCameraOwner*>(self), true);
                fn_71010e5da4(reinterpret_cast<UnkCamComp6_ovb5*>(cameras),
                              reinterpret_cast<UnkCamCtrl_ovb5*>(link->ctrl), false, true, true);
                if (AsCharClass(self->owner->char_class)) {
                    UnkGameManager* manager = g_unk_7101d47310;
                    fn_7100df5cec(manager, AsCharClass(self->owner->char_class)->field_0x98);
                }
                SetCurrentArea(self->owner);
                fn_71010e4168(cameras, &link->name, flag);
            }
        }
    }

    if (!hold) {
        fn_71003ad014(reinterpret_cast<UnkCameraOwner*>(self), false);
        RestoreDefaultCamera(cameras);
        return;
    }
    if (__builtin_expect(CBossCameraCtrl_HasTarget(reinterpret_cast<UnkBossCameraCtrl_ovb0008*>(ctrl),
                                                   reinterpret_cast<UnkWeakTarget*>(self->owner)),
                         0))
        return;
    if (!self->vf_0x2d8()) {
        CBossAIComponent_LockDoors(reinterpret_cast<UnkBossDoorAI_ovb0102*>(self), lock);
        fn_71003ad014(reinterpret_cast<UnkCameraOwner*>(self), true);
    }
}
