// CAbilityMultiLockon's unit (tools/tu_map.py, unit 431): the per-frame update. The aim state is told
// whether the aim is held (a flag, or its controller's answer); while it is active, each lock-on target of
// a copy of its handle list gets the per-target step; then, while the lock-on gun is selected, the ability
// asks the gun's controller whether to go to state 3, otherwise back to state 1. Names and layouts are
// placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/UnkStateMachineFind.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkAimState_ovb0198d;
struct UnkSmLockon_A1_b64;
struct UnkOpticHandlePtr_ovb0059;
struct UnkSamusGunComponent_b50;
struct UnkComponent_710035131c;

void fn_7100352a2c(UnkAimState_ovb0198d*, bool on);
void fn_710031d904(base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* self,
                   const base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* other);
void fn_710031c208(UnkSmLockon_A1_b64*);
const base::global::CStrId& fn_7100840844(UnkSamusGunComponent_b50*);
extern const base::global::CStrId g_unk_71726af978 __attribute__((visibility("hidden")));

struct UnkMlState_l31a958 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);
    virtual void vf_0x18(s32 next);
    virtual void vf_0x20(f32 dt);
    u64 field_0x8;
    u32 id;
};

typedef UnkMlState_l31a958* __attribute__((aligned(4))) UnkMlStatePtr_l31a958;

struct UnkMlMachine_l31a958 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkMlState_l31a958* previous, UnkMlState_l31a958* next);
    virtual void vf_0x28(UnkMlState_l31a958* current, UnkMlState_l31a958* next);

    u64 field_0x8;
    UnkMlState_l31a958* current;
    UnkMlState_l31a958* previous;
    u32 count;
    UnkMlStatePtr_l31a958 states[16];
    u32 pending;
    bool busy;
};

static inline void RequestState_l31a958(UnkMlMachine_l31a958* self, u32 id) {
    self->pending = id;
    if (id > 7)
        return;
    if (self->busy)
        return;
    UnkMlState_l31a958* current = self->current;
    if (!current || current->id != id) {
        UnkMlState_l31a958* found = FindStateById(self->states, self->count, id);
        UnkMlState_l31a958* next;
        u32 enter;
        if (found) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                goto done;
            enter = false;
            next = nullptr;
        }
        if (current) {
            current->vf_0x18(id);
            self->vf_0x28(self->current, next);
        }
        self->previous = self->current;
        self->current = found;
        if (enter) {
            typedef void (*EnteredFn)(UnkMlState_l31a958*, s32);
            s32 previous_id = self->previous ? self->previous->id : 0x7fffffff;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = 0x7fffffff;
}

// A counted reference to a target's weak handle.
struct UnkMlRef_l31a958 {
    WeakHandle* p;
    UnkMlRef_l31a958(const UnkMlRef_l31a958& other) : p(nullptr) {
        WeakHandle* h = other.p;
        if (h) {
            ++h->ref_count;
            p = h;
        }
    }
    ~UnkMlRef_l31a958() {
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};

// The list copy, built by the copy constructor fn_710031d904 and freed with its references.
struct UnkMlList_l31a958 {
    alignas(8) u8 raw[0x30];
    base::global::CRntVector<UnkMlRef_l31a958>& Vec() {
        return *reinterpret_cast<base::global::CRntVector<UnkMlRef_l31a958>*>(raw);
    }
    explicit UnkMlList_l31a958(const base::global::CRntVector<UnkMlRef_l31a958>& other) {
        fn_710031d904(reinterpret_cast<base::global::CRntVector<UnkOpticHandlePtr_ovb0059>*>(raw),
                      reinterpret_cast<const base::global::CRntVector<UnkOpticHandlePtr_ovb0059>*>(&other));
    }
    ~UnkMlList_l31a958() { Vec().Free(); }
};

struct UnkMlAimPart_l31a958 {
    virtual void vf_0x0();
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
    virtual bool vf_0x58();
};

struct UnkMlAim_l31a958 {
    u8 pad_0x0[0x360];
    bool held;  // 0x360
    u8 pad_0x361[0x18f];
    UnkMlAimPart_l31a958* part;  // 0x4f0
    u8 pad_0x4f8[0x148];
    bool active;  // 0x640
    u8 pad_0x641[7];
    base::global::CRntVector<UnkMlRef_l31a958> targets;  // 0x648
};

struct UnkMlGunClass_l31a958 {
    virtual const base::reflection::CClass* vf_0x0();
};

struct UnkMlOwner_l31a958 {
    u8 pad_0x0[0x2a8];
    UnkSamusGunComponent_b50* gun;  // 0x2a8
    UnkMlAim_l31a958* aim;          // 0x2b0
};

struct UnkMultiLockon_l31a958;
void fn_710031acdc(UnkMultiLockon_l31a958* self, UnkMlRef_l31a958 target, f32 dt);

struct UnkMultiLockon_l31a958 {
    u8 pad_0x0[0x3f0];
    UnkMlMachine_l31a958 machine;  // 0x3f0
    u8 pad_0x4a0[0x5f0 - 0x4a0];
    bool selecting;  // 0x5f0
    u8 pad_0x5f1[0xf];
    UnkMlOwner_l31a958* owner;  // 0x600
};
static_assert(__builtin_offsetof(UnkMultiLockon_l31a958, owner) == 0x600, "layout");
static_assert(__builtin_offsetof(UnkMultiLockon_l31a958, selecting) == 0x5f0, "layout");
static_assert(__builtin_offsetof(UnkMlMachine_l31a958, pending) == 0xa4, "layout");

void fn_710031a958(UnkMultiLockon_l31a958* self, f32 dt) {
    if (UnkMlAim_l31a958* aim = self->owner->aim) {
        bool held = aim->held || (aim->part && aim->part->vf_0x58());
        fn_7100352a2c(reinterpret_cast<UnkAimState_ovb0198d*>(aim), held);
        if (aim->active) {
            UnkMlList_l31a958 list(aim->targets);
            for (UnkMlRef_l31a958& target : list.Vec())
                fn_710031acdc(self, target, dt);
        }
    }
    if (self->selecting) {
        UnkSamusGunComponent_b50* gun = self->owner->gun;
        if (!fn_710084088c(gun) || fn_7100840844(gun).data != g_unk_71726af978.data) {
            RequestState_l31a958(&self->machine, 1);
        } else if (UnkMlGunClass_l31a958* ctrl =
                       static_cast<UnkMlGunClass_l31a958*>(fn_710083cd30(reinterpret_cast<UnkComponent_710035131c*>(gun)))) {
            typedef bool (*BusyFn)(UnkMlGunClass_l31a958*);
            if (fn_710009d50c(ctrl->vf_0x0(), fn_710084bb24()) && (*reinterpret_cast<BusyFn**>(ctrl))[0x60 / 8](ctrl))
                RequestState_l31a958(&self->machine, 3);
        }
    }
    fn_710031c208(reinterpret_cast<UnkSmLockon_A1_b64*>(self));
}
