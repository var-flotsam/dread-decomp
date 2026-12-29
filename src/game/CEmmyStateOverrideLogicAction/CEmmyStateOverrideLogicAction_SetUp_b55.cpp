// CEmmyStateOverrideLogicAction unit (tools/tu_map.py, the name from reflection): the action's set-up. After
// the base set-up (fn_7100a55ac8) it copies the global list of E.M.M.I. entries (g_unk_71726af0a8: a count
// and 4-byte-aligned ref-counted pointers) and, for each entry's actor (+0x10): in mode 0 (+0x10 of the
// action) resets its override (fn_7100541dc8(1), clears the +0x29f25 flag, fn_7100545138, fn_7100541de4,
// fn_7100544a34 with g_unk_71726ded60); in mode 1, when the actor's animation component plays a
// fn_7100c0f988 track, the flag is clear and vtable slot 0x7d8 says no, calls fn_7100541dc8(0) and sets
// the flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/CountedRef.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmyPatrolAction.h"
#include "types.h"

struct UnkTutoExitAction_b47;

struct UnkEmmyActor_b55 {
    virtual void vf_0();

    u8 pad_0x8[0x28];
    char* field_0x30;
    u8 pad_0x38[0x29eed];
    u8 field_0x29f25;
};

void fn_7100541dc8(UnkEmmyActor_b55* self, bool on);

struct UnkEmmyEntry_b55 : base::RefCounted {
    u8 pad_0xc[4];
    UnkEmmyActor_b55* actor;  // 0x10
};

struct __attribute__((packed, aligned(4))) UnkEmmyEntryPtr_b55 {
    base::CountedRef h;
};

template <u32 N>
struct UnkEmmyEntryList_b55 {
    u32 count;
    UnkEmmyEntryPtr_b55 items[N];

    UnkEmmyEntryList_b55(const UnkEmmyEntryList_b55& other) {
        for (u64 i = 0; i < other.count; ++i) {
            items[i].h.ptr = nullptr;
            items[i].h.Set(other.items[i].h.ptr);
        }
        count = other.count;
    }
    UnkEmmyEntryPtr_b55* end() {
        return reinterpret_cast<UnkEmmyEntryPtr_b55*>(reinterpret_cast<u64>(items) + u64(count) * sizeof(UnkEmmyEntryPtr_b55));
    }
    ~UnkEmmyEntryList_b55() {
        for (u64 i = 0; i < count; ++i) {
            base::RefCounted* p = items[i].h.ptr;
            if (p && --p->ref_count == 0)
                p->Delete();
        }
    }
};

using UnkEmmyList_b55 = UnkEmmyEntryList_b55<2>;
struct UnkEmmyRegistry_b55 {
    u8 pad_0x0[8];
    UnkEmmyList_b55 list;  // 0x8
};

struct UnkEmmyStateOverrideAction_b55 {
    u8 pad_0x0[0x10];
    u32 mode;  // 0x10
};

static inline UnkAnimationComponent* Anim(UnkEmmyActor_b55* a) {
    return static_cast<UnkAnimationComponent*>(reinterpret_cast<UnkActor*>(a->field_0x30)->field_0x220);
}

void CEmmyStateOverrideLogicAction_ApplyModeToGlobalActorList(UnkEmmyStateOverrideAction_b55* self) {
    fn_7100a55ac8(reinterpret_cast<UnkTutoExitAction_b47*>(self));
    UnkEmmyList_b55 list(g_unk_71726af0a8->list);
    for (UnkEmmyEntryPtr_b55* it = list.items; it != list.end(); ++it) {
        UnkEmmyActor_b55* actor = it->h.ptr ? static_cast<UnkEmmyEntry_b55*>(it->h.ptr)->actor : nullptr;
        switch (self->mode) {
        case 0:
            fn_7100541dc8(actor, true);
            actor->field_0x29f25 = 0;
            fn_7100545138(actor);
            fn_7100541de4(actor);
            fn_7100544a34(actor, g_unk_71726ded60, true);
            break;
        case 1: {
            u8& flag = actor->field_0x29f25;
            if (fn_710117b348(Anim(actor), fn_7100c0f988()) && !flag) {
                auto vf = (*reinterpret_cast<bool (***)(UnkEmmyActor_b55*)>(actor))[0x7d8 / 8];
                if (!vf(actor)) {
                    fn_7100541dc8(actor, false);
                    flag = 1;
                }
            }
            break;
        }
        }
    }
}
