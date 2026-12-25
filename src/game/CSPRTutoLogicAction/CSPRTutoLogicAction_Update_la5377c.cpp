// CSPRTutoLogicAction's unit (tools/tu_map.py unit 1573): the action's update, which runs the Omega cannon's
// tutorial. It ends when the enemy it follows is dead, closes the tutorial while that enemy grabs the player,
// shows "#CAVE_CENTRALUNIT_TUTO_CAMERA" first (after hooking up to the linked door or central unit), and once the
// aim button is held with the autofocus camera on it shows "#CAVE_CENTRALUNIT_TUTO_SHOOT_MANUAL". An action named
// after the SPR logs both weapons.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkAtExit.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CEmmyWakeUpComponent.h"
#include "game/CTriggerLogicAction.h"
#include "game/GUI/CTutorialComposition.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU367.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game/nn/time.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkRefl_fn_7100a52ca4;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100a52ca4>(void*);

struct UnkGrabAttack_b55;
struct UnkLogicActionTrigger_b48;
struct UnkSPBInner_b55;

s32 fn_710050b910(UnkGrabAttack_b55* self);
void fn_710090fa80(UnkLogicActionTrigger_b48* self);
u32 fn_7100a53f68(char* p0);

struct UnkInput_la5377c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool IsPressed(u32 button, u32 mask);
};

// The game manager's view holding the message log's callbacks.
struct UnkGameManagerMlog_la5377c {
    u8 pad_0x0[0x2128];
    u8 field_0x2128[1];
};

// A GUI reference: the composition is at +0x10.
struct UnkGuiRef_la5377c {
    u8 pad_0x0[0x10];
    UnkTutorialComposition* object;  // 0x10
};

// A message-log entry: its kind, its text id and the ids of its arguments.
struct UnkMlogMessage_la5377c {
    u32 kind;
    CStrId text;
    base::global::CRntVector<base::UnkStrIdMember> args;

    UnkMlogMessage_la5377c(u32 k, CStrId t) : kind(k), text(t), args(0xc) {}
    inline ~UnkMlogMessage_la5377c() { args.Free(); }
};

struct UnkSPRTutoCounted_la5377c : base::RefCounted {
    void* target;  // 0x10
};

// A link resolved from its source on first use (state 1 becomes 2).
struct UnkSPRTutoLink_la5377c {
    void* vtable;
    u8 source[0x28];          // 0x8
    u32 state;                // 0x30
    base::CountedRef handle;  // 0x38

    UnkSPRTutoCounted_la5377c* Resolve() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(source);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkSPRTutoCounted_la5377c*>(handle.ptr);
    }
    void* Target() {
        UnkSPRTutoCounted_la5377c* counted = Resolve();
        return counted ? counted->target : nullptr;
    }
};
static_assert(sizeof(UnkSPRTutoLink_la5377c) == 0x40, "layout");

struct UnkSPRTutoLife_la5377c {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70: 2 when dead
};

struct UnkSPRTutoAttacks_la5377c {
    u8 pad_0x0[0x1a0];
    ReflectedObject* current;  // 0x1a0
};

struct UnkSPRTutoEnemy_la5377c {
    u8 pad_0x0[0x1b8];
    UnkSPRTutoLife_la5377c* life;  // 0x1b8
    u8 pad_0x1c0[0x278 - 0x1c0];
    UnkSPRTutoAttacks_la5377c* attacks;  // 0x278
};

struct UnkSPRTutoEnemyRef_la5377c {
    u8 pad_0x0[0x10];
    UnkSPRTutoEnemy_la5377c* object;  // 0x10
};

struct UnkSPRTutoCentralUnit_la5377c {
    u8 pad_0x0[0x6d8];
    UnkSPRTutoEnemyRef_la5377c* enemy;  // 0x6d8

    UnkSPRTutoEnemy_la5377c* Enemy() const { return enemy ? enemy->object : nullptr; }
};

struct UnkSPRTutoDoor_la5377c {
    u8 pad_0x0[0x7c8];
    u8 listeners[1];  // 0x7c8

    UnkLinkList* Listeners() { return reinterpret_cast<UnkLinkList*>(listeners); }
};

struct UnkSPRTutoOwner_la5377c {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkSPRTutoAction_la5377c {
    void* vtable;
    UnkSPRTutoOwner_la5377c* owner;       // 0x8
    UnkSPRTutoLink_la5377c door;          // 0x10
    UnkSPRTutoLink_la5377c central_unit;  // 0x50
    u8 pad_0x90[0x28];
    bool shown;    // 0xb8
    bool enabled;  // 0xb9
    bool closed;   // 0xba
    s32 step;      // 0xbc
    u8 pad_0xc0[0x8];
    UnkLinkList* door_listeners;  // 0xc8
    u8 pad_0xd0[0x10];
    UnkSPRTutoCentralUnit_la5377c* unit;  // 0xe0
    UnkSPRTutoAttacks_la5377c* attacks;   // 0xe8
};
static_assert(__builtin_offsetof(UnkSPRTutoAction_la5377c, attacks) == 0xe8, "layout");

static inline UnkTutorialComposition* Tutorial() {
    auto* ref = static_cast<UnkGuiRef_la5377c*>(g_unk_7101d47310->field_0x2270);
    return ref ? ref->object : nullptr;
}

static inline UnkSoundHolder* SoundHolder() {
    if (!g_unk_7101d47340) {
        auto* h = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(h);
        g_unk_7101d47340 = h;
    }
    return g_unk_7101d47340;
}

// Whether the id's text, counted as read, holds "SPR".
static inline bool IsSPR(const CStrId& name) {
    ++name.data->reads;
    return name.data != &g_string_pool->empty && CRntString_Contains(&name.data->String(), "SPR");
}

static inline void Log(const UnkMlogMessage_la5377c& message) {
    fn_7100456b7c(reinterpret_cast<UnkGameManagerMlog_la5377c*>(g_unk_7101d47310)->field_0x2128,
                  reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
}

void fn_7100a5377c(UnkSPBInner_b55* action, void* arg) {
    auto* self = reinterpret_cast<UnkSPRTutoAction_la5377c*>(action);
    if (!self->enabled)
        return;
    fn_7100a55ac8(reinterpret_cast<UnkTutoExitAction_b47*>(self));
    UnkTutorialComposition* tutorial = Tutorial();
    if (!tutorial)
        return;

    if (self->unit) {
        UnkSPRTutoEnemy_la5377c* enemy = self->unit->Enemy();
        if (!enemy || enemy->life->state == 2) {
            if (void* trigger = base::reflection::refl_FindTyped<UnkRefl_fn_7100a52ca4>(arg))
                fn_710090fa80(static_cast<UnkLogicActionTrigger_b48*>(trigger));
            fn_7100a53f68(reinterpret_cast<char*>(self));
            return;
        }
    }

    if (self->attacks) {
        ReflectedObject* attack = self->attacks->current;
        if (attack && fn_710009d50c(attack->refl_GetDynamicClass(), fn_7100504d60())) {
            s32 state = fn_710050b910(reinterpret_cast<UnkGrabAttack_b55*>(attack));
            if (state != 1 && state != 7 && state != 13) {
                if (!self->closed) {
                    self->closed = true;
                    fn_7100b8903c(tutorial, nullptr);
                }
                return;
            }
            if (self->closed && (state == 13 || state == 7)) {
                self->closed = false;
                self->shown = false;
                self->step = -1;
            }
        }
    }
    if (self->closed)
        return;

    if (self->step == -1 && !self->shown) {
        if (self->door.Target()) {
            auto* door = reinterpret_cast<UnkSPRTutoDoor_la5377c*>(
                fn_71002af860(static_cast<UnkWeakTarget*>(self->door.Target())));
            if (door && !self->door_listeners) {
                self->door_listeners = door->Listeners();
                fn_71002af070(self->door_listeners, &self->door_listeners);
                if (IsSPR(self->owner->name)) {
                    UnkMlogMessage_la5377c message(2, CStrId("#MLOG_TUTO_OMEGA_CANNON", true));
                    Log(message);
                }
            }
        } else if (self->central_unit.Target() && !self->unit) {
            self->unit = reinterpret_cast<UnkSPRTutoCentralUnit_la5377c*>(fn_71007d74b0(self->central_unit.Target()));
            if (self->unit) {
                if (UnkSPRTutoEnemy_la5377c* enemy = self->unit->Enemy())
                    self->attacks = enemy->attacks;
            }
        }
        static CStrId s_camera("#CAVE_CENTRALUNIT_TUTO_CAMERA", true);
        fn_7100b88f10(tutorial, &s_camera);
        self->shown = true;
    }

    auto* input = *reinterpret_cast<UnkInput_la5377c**>(SoundHolder());
    if (!input->IsPressed(0x200, 0xfd)) {
        self->step = -1;
        return;
    }
    auto* camera = reinterpret_cast<ReflectedObject*>(fn_71010e2080(fn_7100defcec(g_unk_7101d47310)));
    if (camera && fn_710009d50c(camera->refl_GetDynamicClass(), fn_7100720464()) && self->step == -1) {
        fn_7100b8903c(tutorial, nullptr);
        static CStrId s_shoot("#CAVE_CENTRALUNIT_TUTO_SHOOT_MANUAL", true);
        fn_7100b88f10(tutorial, &s_shoot);
        if (IsSPR(self->owner->name)) {
            UnkMlogMessage_la5377c message(2, CStrId("#MLOG_TUTO_OMEGA_BLASTER", true));
            Log(message);
        }
        self->shown = false;
        self->step = 0;
    }
}
