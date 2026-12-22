// Unit 431 (CAbilityMultiLockon): the per-frame update: the aim state is told whether the aim is held, each
// target of a copy of its list is stepped, and the lock-on gun's controller picks state 3 or 1.
// Names and layouts are placeholders.
#include <new>

#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

struct UnkAimState_ovb0198d;
struct UnkSmLockon_A1_b64;
struct UnkOpticHandlePtr_ovb0059;
struct UnkSamusGunComponent_b50;
struct UnkComponent_710035131c;

void fn_7100352a2c(UnkAimState_ovb0198d* self, bool on);
void fn_710031d904(base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* self,
                   const base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* other);
void fn_710031c208(UnkSmLockon_A1_b64*);
const base::global::CStrId& fn_7100840844(UnkSamusGunComponent_b50*);
extern const base::global::CStrId g_unk_71726af978 __attribute__((visibility("hidden")));

struct UnkLockonState_l31a958 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkLockonMachine_l31a958 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkLockonState_l31a958* previous, UnkLockonState_l31a958* next);
    virtual void vf_0x28(UnkLockonState_l31a958* current, UnkLockonState_l31a958* next);

    u64 field_0x8;
    UnkLockonState_l31a958* current;
    UnkLockonState_l31a958* previous;
    base::UnkCountedArray<UnkLockonState_l31a958*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 0x7fffffff;

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkLockonState_l31a958* cur = current;
        if (!cur || cur->id != id) {
            if (UnkLockonState_l31a958* next = base::FindState(states, id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};

// The list of targets: a CRntVector of counted references, copied by the out-of-line copy constructor.
struct UnkTargetList_l31a958 {
    typedef base::global::CRntVector<UnkRefPtr> Vector;

    alignas(Vector) u8 storage[sizeof(Vector)];

    Vector& Get() { return *reinterpret_cast<Vector*>(storage); }

    explicit UnkTargetList_l31a958(const Vector& other) {
        fn_710031d904(reinterpret_cast<base::global::CRntVector<UnkOpticHandlePtr_ovb0059>*>(storage),
                      reinterpret_cast<const base::global::CRntVector<UnkOpticHandlePtr_ovb0059>*>(&other));
    }
    ~UnkTargetList_l31a958() { Get().Free(); }
};

struct UnkAimPart_l31a958 {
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

struct UnkAim_l31a958 {
    u8 pad_0x0[0x360];
    bool held;  // 0x360
    u8 pad_0x361[0x4f0 - 0x361];
    UnkAimPart_l31a958* part;  // 0x4f0
    u8 pad_0x4f8[0x640 - 0x4f8];
    bool active;  // 0x640
    u8 pad_0x641[7];
    base::global::CRntVector<UnkRefPtr> targets;  // 0x648

    bool IsHeld() { return held || (part && part->vf_0x58()); }
};

struct UnkGunController_l31a958 {
    virtual const base::reflection::CClass* vf_0x0();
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
    virtual bool vf_0x60();
};

struct UnkLockonOwner_l31a958 {
    u8 pad_0x0[0x2a8];
    UnkSamusGunComponent_b50* gun;  // 0x2a8
    UnkAim_l31a958* aim;            // 0x2b0
};

struct UnkMultiLockon_l31a958 {
    u8 pad_0x0[0x3f0];
    UnkLockonMachine_l31a958 machine;  // 0x3f0
    u8 pad_0x4a0[0x5f0 - 0x4a0];
    bool selecting;  // 0x5f0
    u8 pad_0x5f1[0xf];
    UnkLockonOwner_l31a958* owner;  // 0x600
};
static_assert(__builtin_offsetof(UnkMultiLockon_l31a958, owner) == 0x600, "layout");
static_assert(__builtin_offsetof(UnkLockonMachine_l31a958, pending) == 0xa4, "layout");

void fn_710031acdc(UnkMultiLockon_l31a958* self, UnkRefPtr target, f32 dt);

void fn_710031a958(UnkMultiLockon_l31a958* self, f32 dt) {
    if (UnkAim_l31a958* aim = self->owner->aim) {
        fn_7100352a2c(reinterpret_cast<UnkAimState_ovb0198d*>(aim), aim->IsHeld());
        if (aim->active) {
            UnkTargetList_l31a958 list(aim->targets);
            for (UnkRefPtr target : list.Get())
                fn_710031acdc(self, target, dt);
        }
    }
    if (self->selecting) {
        UnkSamusGunComponent_b50* gun = self->owner->gun;
        if (!fn_710084088c(gun) || fn_7100840844(gun).data != g_unk_71726af978.data) {
            self->machine.RequestState(1);
        } else if (UnkGunController_l31a958* controller = static_cast<UnkGunController_l31a958*>(
                       fn_710083cd30(reinterpret_cast<UnkComponent_710035131c*>(gun)))) {
            if (fn_710009d50c(controller->vf_0x0(), fn_710084bb24()) && controller->vf_0x60())
                self->machine.RequestState(3);
        }
    }
    fn_710031c208(reinterpret_cast<UnkSmLockon_A1_b64*>(self));
}
