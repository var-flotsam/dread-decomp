// Unit 1449: fn_710097d81c grapples onto the gun owner's named target when it accepts; otherwise asks fn_710097db3c
// for a point and either records it and rebinds the weak target, or switches the state machine at +0x30 to state 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CGrappleBeamComponent.h"
#include "game/CGunComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSmState_b60.h"
#include "game/UnkTU1450.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkAuraGunOwner;
struct UnkTarget1449;

struct UnkGrappleState_bf20;
struct UnkHolderRef_bf20;
bool fn_710099bf20(UnkGrappleState_bf20* self, UnkHolderRef_bf20* ref, bool flag);

struct UnkGunSlot_l97d81c {
    u8 pad_0x0[0x10];
    UnkTarget1449* target;
};

struct UnkGun_l97d81c {
    u8 pad_0x0[0x1888];
    UnkGunSlot_l97d81c* slot;
};

struct UnkPoint_l97d81c {
    u32 x;
    u32 y;
    u32 z;
    UnkPoint_l97d81c() : x(0), y(0), z(0) {}
};

struct UnkMachine_l97d81c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkSmState_b60* previous, UnkSmState_b60* next);
    virtual void OnExited(UnkSmState_b60* current, UnkSmState_b60* next);

    void* owner;
    UnkSmState_b60* current;
    UnkSmState_b60* previous;
    u32 count;
    u32 states[0x20];  // UnkSmState_b60* entries, 4-byte aligned
    u32 pending;
    bool busy;
    u8 pad_0xa9[0xb0 - 0xa9];

    UnkSmState_b60** States() { return reinterpret_cast<UnkSmState_b60**>(states); }

    bool Find(u32 id, UnkSmState_b60*& out) {
        UnkSmState_b60** p = States();
        UnkSmState_b60** end = p + count;
        while (p != end && (*p)->id != id)
            ++p;
        if (p == end)
            return false;
        out = *p;
        return out != nullptr;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkSmState_b60* next;
        if (!Find(id, next))
            return;
        if (current) {
            current->vf_0x18(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        next->vf_0x10(previous ? previous->id : 5);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        SwitchTo(id);
        pending = 5;
    }
};
static_assert(sizeof(UnkMachine_l97d81c) == 0xb0, "layout");

struct UnkLink_l97d81c {
    u8 pad_0x0[0x220];
    UnkWeakTarget* weak_target;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkAuraGunOwner* gun_owner;  // 0x2a8
};

struct UnkHolder_l97d81c {
    u8 pad_0x0[8];
    UnkGrappleState_bf20* inner;  // 0x8
};

struct Unk_l97d81c {
    u8 pad_0x0[8];
    UnkHolder_l97d81c* holder;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkMachine_l97d81c machine;  // 0x30
    u8 pad_0xe0[0x248 - 0xe0];
    UnkPoint_l97d81c point;  // 0x248
    u8 pad_0x254[0x258 - 0x254];
    u8 link_0x258[0x270 - 0x258];
    UnkWeakRef weak;  // 0x270
};
static_assert(__builtin_offsetof(Unk_l97d81c, weak) == 0x270, "layout");
static_assert(__builtin_offsetof(Unk_l97d81c, machine.pending) == 0xd4, "layout");

struct UnkMotionPicker_l97db3c;
bool fn_710097db3c(UnkMotionPicker_l97db3c* self, base::global::CStrId* out_id, base::math::Vector3* out_scale,
                   bool* out_back);

// Takes the link off the object the weak reference points at, if any, and drops the reference.
static inline void Unhook_l97d81c(Unk_l97d81c* self, void* link) {
    if (WeakHandle* handle = self->weak.handle) {
        if (UnkWeakTarget* t = handle->target)
            fn_710117b3f0(t, link);
        ResetRef(&self->weak.handle);
    }
}

static inline const CStrId& Name_l97d81c() {
    return GameManagerIdTable().field_0x1240;
}

void fn_710097d81c(Unk_l97d81c* self) {
    UnkLink_l97d81c* link = reinterpret_cast<UnkLink_l97d81c*>(fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)));
    UnkAuraGunOwner* owner = link->gun_owner;
    fn_7100839ae8(owner, true);
    if (UnkGun_l97d81c* gun = reinterpret_cast<UnkGun_l97d81c*>(fn_710030c5fc(owner, Name_l97d81c()))) {
        UnkTarget1449* t = gun->slot ? gun->slot->target : nullptr;
        if (fn_710081b0d0(t, true)) {
            fn_710081b510(t);
            return;
        }
    }

    CStrId id = g_empty_str_id;
    UnkPoint_l97d81c point;
    bool flag = false;
    if (fn_710097db3c(reinterpret_cast<UnkMotionPicker_l97db3c*>(self), &id,
                      reinterpret_cast<base::math::Vector3*>(&point), &flag)) {
        self->point.x = point.x;
        self->point.y = point.y;
        self->point.z = point.z;
        UnkGrappleState_bf20* inner = self->holder ? self->holder->inner : nullptr;
        fn_710099bf20(inner, reinterpret_cast<UnkHolderRef_bf20*>(&id), flag);
        void* listener = self->link_0x258;
        UnkWeakTarget* target = link->weak_target;
        Unhook_l97d81c(self, listener);
        if (target) {
            fn_7100316018(target, &self->weak);
            fn_710117b3e8(self->weak.handle ? self->weak.handle->target : nullptr, listener);
        }
    } else {
        self->machine.Request(2);
    }
}
