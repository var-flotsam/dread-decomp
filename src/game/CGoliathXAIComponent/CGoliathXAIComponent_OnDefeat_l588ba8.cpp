// CGoliathXAIComponent's unit: on defeat, logs the message, runs the base handler, detonates the burst projection
// bombs still out, takes the core's handle once and moves the core to the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <atomic>

#include "base/UnkDestructors.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CCoreXAIComponent.h"
#include "game/CWeaponMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkMlogMessage_b42a1;

// A message for the log: its kind, its text id and the text's arguments.
struct UnkMlogMessage_l588ba8 {
    u32 kind;
    base::global::CStrId text;
    base::global::CRntVector<base::UnkStrIdMember> args;

    UnkMlogMessage_l588ba8(u32 k, CStrId t) : kind(k), text(t), args(0xc) {}
};

// A projectile in the weapon movement list: its movement and what that movement is attached to.
struct UnkBombEntry_l588ba8 {
    u8 pad_0x0[0x10];
    ReflectedObject* movement;  // 0x10
};

struct UnkBombMovement_l588ba8 : ReflectedObject {
    u8 pad_0x8[0x28];
    void* field_0x30;
};

struct UnkBombList_l588ba8 {
    UnkBombEntry_l588ba8** items;
    u32 count;

    UnkBombEntry_l588ba8** begin() { return items; }
    UnkBombEntry_l588ba8** end() { return items + count; }
};

// The core's actor, as far as this handler uses it.
struct UnkCoreActor_l588ba8 {
    void** vtable;
    u8 pad_0x8[0x238];
    ReflectedObject* aiComponent;  // 0x240
    u8 pad_0x248[0x58];
    UnkStruct_7100861148* collision;  // 0x2a0

    // vtable slot 0xd0: places the actor at `pos`.
    void SetPosition(const base::math::Vector3* pos, bool flag) {
        reinterpret_cast<void (*)(UnkCoreActor_l588ba8*, const base::math::Vector3*, bool)>(vtable[0xd0 / 8])(this, pos, flag);
    }
};
static_assert(__builtin_offsetof(UnkCoreActor_l588ba8, collision) == 0x2a0, "layout");

// The core's handle target (base::RefCounted's layout); the object it stands for is at +0x10.
struct UnkCoreTarget_l588ba8 : base::RefCounted {
    std::atomic<void*> object;
    void* Get() const { return object.load(std::memory_order_relaxed); }
};

struct UnkGoliathX_l588ba8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14c50];
    u8 field_0x14c88[0x28];
    u32 coreState;  // 0x14cb0
    u8 pad_0x14cb4[4];
    base::CountedRef core;  // 0x14cb8
};
static_assert(__builtin_offsetof(UnkGoliathX_l588ba8, coreState) == 0x14cb0, "layout");

struct UnkObj_7101129240;

// The other declarations of this symbol drop the result; it is the actor the object stands for.
static inline UnkCoreActor_l588ba8* PickActor(UnkObj_7101129240* object, bool primary) {
    return reinterpret_cast<UnkCoreActor_l588ba8* (*)(UnkObj_7101129240*, bool)>(fn_7101129b08)(object, primary);
}

struct UnkBigFistAI_b59;
void fn_71003e5ef8(UnkBigFistAI_b59* self, void* arg);

static inline void TakeCore_l588ba8(UnkGoliathX_l588ba8* self) {
    if (self->coreState == 1) {
        {
            UnkRefPtr reference = fn_710023b580(self->field_0x14c88);
            // The reference's pointer is the handle's.
            fn_7100234f78(&self->core, reinterpret_cast<const base::CountedRef*>(&reference));
        }
        self->coreState = 2;
    }
}

// CLEANUP(steering): offset-form: the game manager's message log at +0x2128
void fn_7100588ba8(UnkGoliathX_l588ba8* self, void* arg) {
    UnkMlogMessage_l588ba8 message(0, CStrId("#MLOG_DEFEAT_BOSS_SUPER_GOLIATH", true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128,
                  reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
    fn_71003e5ef8(reinterpret_cast<UnkBigFistAI_b59*>(self), arg);

    UnkBombList_l588ba8* bombs = reinterpret_cast<UnkBombList_l588ba8*>(fn_7100ac73b0());
    for (UnkBombEntry_l588ba8* entry : *bombs) {
        if (!entry)
            continue;
        ReflectedObject* movement = entry->movement;
        if (movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100589df4()))
            fn_7100232c68(static_cast<UnkBombMovement_l588ba8*>(movement)->field_0x30);
    }

    TakeCore_l588ba8(self);
    auto* target = static_cast<UnkCoreTarget_l588ba8*>(self->core.ptr);
    if (target && target->Get()) {
        if (UnkSpawnRegistered_ovb0065* registered = fn_7100360044(target->Get())) {
            UnkCoreActor_l588ba8* actor = PickActor(reinterpret_cast<UnkObj_7101129240*>(registered), false);
            if (actor) {
                UnkActor* owner = self->owner;
                base::math::Vector3 pos(owner->field_0x44, owner->field_0x54, owner->field_0x64);
                actor->SetPosition(&pos, true);
                if (ReflectedObject* component = actor->aiComponent) {
                    if (fn_710009d50c(component->refl_GetDynamicClass(), fn_71004d94cc()))
                        fn_71004db440(component, self->owner);
                }
                if (actor->collision)
                    fn_7100861148(actor->collision);
            }
        }
    }
    message.args.Free();
}
