// CSPBTutoLogicAction unit (tools/tu_map.py, the name from reflection): the action's step. After the base
// step (fn_7100a55ac0) it resolves its first actor reference (+0x20); when that names an actor, the
// handle slot at +0x198 is moved to the actor's +0x68 list of its fn_71005012bc component; otherwise
// the second reference (+0x60) names a central unit whose linked entity (+0x6d8, its +0x10) gives the
// value at +0x1b0 and the component instead. Then both references are copied into the embedded
// CSPRTutoLogicAction-like object at +0xa0 (its references at +0x10 and +0x50), which runs its own step
// (fn_7100a53778). Names and layouts are placeholders.
#include "base/UnkErasedVector.h"
#include "base/UnkRefHandle.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CEmmyWakeUpComponent.h"
#include "game/UnkTU811.h"
#include "game_s2/UnkWeakHandle.h"
#include "types.h"

void fn_7100a55ac0(void* self, void* arg);

struct UnkTutoHandle;
void fn_7100565d38(UnkTutoHandle* handle, UnkTutoHandle** slot);

struct UnkRefl_fn_71005012bc;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_71005012bc>(void*);

struct UnkCentralUnitProto;

void fn_7100a53778(void* self, void* arg);

// A lazily resolved actor reference: the source property, a state (1 until the handle takes its
// value, 2 after) and the handle.
struct UnkSPBTutoRef_b53 {
    void* vtable;
    UnkErasedVector source;  // 0x8
    u32 state;               // 0x30
    u8 pad_0x34[4];
    base::UnkRefHandle handle;  // 0x38

    __attribute__((always_inline)) base::UnkRefCounted* Resolve() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(&source);
                fn_7100234f78(&handle, reinterpret_cast<const base::UnkRefHandle*>(&fresh));
            }
            state = 2;
        }
        return handle.ptr;
    }
    __attribute__((always_inline)) void CopyFrom(UnkSPBTutoRef_b53& other) {
        const base::UnkRefHandle* from = &other.handle;
        fn_7100234f78(&handle, from);
        state = other.state;
        fn_710023b29c(&source, &other.source);
    }
};
static_assert(sizeof(UnkSPBTutoRef_b53) == 0x40, "UnkSPBTutoRef_b53 layout");

// The handle's target (base::UnkRefCounted's layout); its actor is at +0x10.
struct UnkSPBTutoTarget_b53 : base::UnkRefCounted {
    void* field_0x10;
};

static inline void* Actor(base::UnkRefCounted* target) {
    return static_cast<UnkSPBTutoTarget_b53*>(target)->field_0x10;
}

struct UnkSPBTutoInner_b53 {
    u8 pad_0x0[0x10];
    UnkSPBTutoRef_b53 first;   // 0x10
    UnkSPBTutoRef_b53 second;  // 0x50

    // Takes copies of both references, then runs its step.
    __attribute__((always_inline)) void Run(UnkSPBTutoRef_b53& a, UnkSPBTutoRef_b53& b, void* arg) {
        first.CopyFrom(a);
        second.CopyFrom(b);
        fn_7100a53778(this, arg);
    }
};

// Keeps the unit's test after the link's.
static inline __attribute__((always_inline)) char* Pin(char* p) {
    asm("" : "+r"(p));
    return p;
}

struct UnkSPBTutoAction_b53 {
    void* vtable;
    u8 pad_0x8[0x18];
    UnkSPBTutoRef_b53 first;   // 0x20
    UnkSPBTutoRef_b53 second;  // 0x60
    UnkSPBTutoInner_b53 inner;  // 0xa0, the embedded action
    u8 pad_0x130[0x198 - 0x130];
    UnkTutoHandle* slot;  // 0x198
    u8 pad_0x1a0[0x10];
    void* field_0x1b0;

    // Moves the handle slot to the component's +0x68 list.
    __attribute__((always_inline)) void Attach(char* comp) {
        if (slot) {
            fn_7100565ef0(slot, &slot);
            slot = nullptr;
        }
        slot = reinterpret_cast<UnkTutoHandle*>(comp + 0x68);
        fn_7100565d38(slot, &slot);
    }
};

struct UnkSPBTutoEntity_b53 {
    u8 pad_0x0[0x278];
    void* field_0x278;  // 0x278
};

struct UnkSPBTutoLink_b53 {
    u8 pad_0x0[0x10];
    UnkSPBTutoEntity_b53* field_0x10;  // 0x10
};

struct UnkSPBTutoUnit_b53 {
    u8 pad_0x0[0x6d8];
    UnkSPBTutoLink_b53* field_0x6d8;  // 0x6d8
};

// Resolves the reference and gives the actor it names, or null.
static inline void* ResolveActor(UnkSPBTutoRef_b53& ref) {
    base::UnkRefCounted* target = ref.Resolve();
    return target ? Actor(target) : nullptr;
}

void CSPBTutoLogicAction_ResolveCentralUnitLinksAndRunSPRTuto(UnkSPBTutoAction_b53* self, void* arg) {
    fn_7100a55ac0(self, arg);
    if (ResolveActor(self->first) != nullptr) {
        if (char* comp = reinterpret_cast<char*>(base::reflection::refl_FindTyped<UnkRefl_fn_71005012bc>(ResolveActor(self->first))))
            self->Attach(comp);
    } else if (ResolveActor(self->second) != nullptr) {
        UnkSPBTutoUnit_b53* unit = reinterpret_cast<UnkSPBTutoUnit_b53*>(fn_71007d74b0(ResolveActor(self->second)));
        UnkSPBTutoLink_b53* link = unit->field_0x6d8;
        if (link && Pin(reinterpret_cast<char*>(unit))) {  // the link is read before the unit is tested
            UnkSPBTutoEntity_b53* entity = link->field_0x10;
            if (entity) {
                self->field_0x1b0 = entity->field_0x278;
                if (char* comp = reinterpret_cast<char*>(base::reflection::refl_FindTyped<UnkRefl_fn_71005012bc>(entity)))
                    self->Attach(comp);
            }
        }
    }
    self->inner.Run(self->first, self->second, arg);
}
