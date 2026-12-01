// CCentralUnitAIComponent unit: what the component does when the Central Unit is defeated. It runs the base
// handler, marks "<scenario>#<owner>" in the counters singleton, plays the death action, wakes the door and,
// unless already reported, sends the game report records for the boss. Names and layouts are placeholders.
#include <new>

#include "base/UnkDestructors.h"
#include "base/UnkRefHandle.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "../../game_s2/UnkSpitSend.h"
#include "game/CActorComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU437.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern CStrId g_unk_71726c40f8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c4100 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c4108 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c4110 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c4118 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c4120 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c4130 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c4140 __attribute__((visibility("hidden")));

struct UnkCounters_b0166;
void fn_7100ec78e8(UnkCounters_b0166* self, const CStrId* name);
struct UnkRenderItemPair_b64a2;
void fn_710035d558(UnkRenderItemPair_b64a2* self);
void fn_71008ca284(UnkCentralUnitDoor_b46a2* door);
void fn_71003af880(base::global::CRntVector<UnkRecord_7101147868>* self, UnkRecord_7101147868&& value);
struct UnkInventory_7101147868;
void fn_7101148b6c(UnkInventory_7101147868* self, CRntVector<UnkRecord_7101147868>* records);
void CInventoryComponent_AppendSamusInventoryRecord(UnkInventory_7101147868* self,
                                                    CRntVector<UnkRecord_7101147868>* records);

struct UnkCentralOwner_l404c24;

// The owner's life component as seen here: its class (slot 0) and the death action's name (slot 0x40).
struct UnkCentralLife_l404c24 {
    virtual const base::reflection::CType* GetClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual const CStrId* DeathAction(UnkCentralOwner_l404c24* owner);
};

struct UnkCentralLifeHolder_l404c24 {
    u8 pad_0x0[0x10];
    UnkCentralLife_l404c24* life;  // 0x10
};

struct UnkCentralOwner_l404c24 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x1b8 - 0x38];
    UnkCentralLifeHolder_l404c24* life_holder;  // 0x1b8
    u8 pad_0x1c0[0x10];
    void* field_0x1d0;
    u8 pad_0x1d8[0x220 - 0x1d8];
    void* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkStruct_710024fa0c* field_0x2a0;
};

struct UnkCentralCounted_l404c24 : base::UnkRefCounted {
    void* target;  // 0x10
};

// A link to the door, resolved from the source on first use (state 1 -> 2).
struct UnkCentralLazyLink_l404c24 {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    base::UnkRefHandle handle;  // 0x38

    void Resolve() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::UnkRefHandle*>(&fresh));
            }
            state = 2;
        }
    }
    void* Get() {
        Resolve();
        UnkCentralCounted_l404c24* counted = static_cast<UnkCentralCounted_l404c24*>(handle.ptr);
        return counted ? counted->target : nullptr;
    }
};

struct UnkCentralUnitAI_l404c24 {
    u8 pad_0x0[0x30];
    UnkCentralOwner_l404c24* owner;  // 0x30
    u8 pad_0x38[0x14738 - 0x38];
    u8 life_bar[0x58];                 // 0x14738
    UnkCentralLazyLink_l404c24 door;  // 0x14790
    bool reported;                    // 0x147d0
};
static_assert(__builtin_offsetof(UnkCentralUnitAI_l404c24, door) == 0x14790, "");
static_assert(__builtin_offsetof(UnkCentralUnitAI_l404c24, reported) == 0x147d0, "");

struct UnkCentralDefeat_l404c24 {
    u8 pad_0x0[0x48];
    bool silent;  // 0x48
};

struct UnkCentralPlayer_l404c24 {
    u8 pad_0x0[0x270];
    UnkInventory_7101147868* inventory;  // 0x270
};

// The report board (0x30 bytes): the records and a flag.
struct UnkReportBoard_l404c24 {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};
void fn_7100ec4454(UnkSettings_b0158* self, bool flag, CStrId a, CStrId b,
                   CRntVector<UnkRecord_7101147868>* records);

void fn_71004053b8(UnkCentralUnitAI_l404c24* self);

static inline UnkCounters_b0166* Counters() {
    u8* counters = g_unk_71726bc558;
    if (!counters) {
        counters = static_cast<u8*>(fn_71000839a0(0x10, 0x3f));
        fn_7100ec65fc(counters);
        g_unk_71726bc558 = counters;
    }
    return reinterpret_cast<UnkCounters_b0166*>(counters);
}

static inline UnkSettings_b0158* Board() {
    UnkSettings_b0158* board = g_unk_71726bc568;
    if (!board) {
        board = reinterpret_cast<UnkSettings_b0158*>(new (fn_71000839a0(0x30, 0x3f)) UnkReportBoard_l404c24());
        g_unk_71726bc568 = board;
    }
    return board;
}

// The id's text as a string, counting the read.
static inline const CRntString& Str(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

static inline CRntString Cat(const CRntString& a, const char* b) { return CRntString_ConcatCString(&a, b); }
static inline CRntString Cat(const CRntString& a, const CRntString& b) { return CRntString_Concat(&a, &b); }

static inline void Mark(UnkCounters_b0166* counters, const CStrId& name) { fn_7100ec78e8(counters, &name); }

void fn_7100404c24(UnkCentralUnitAI_l404c24* self, UnkCentralDefeat_l404c24* defeat) {
    fn_710110cca4(self, defeat);
    UnkCounters_b0166* counters = Counters();
    Mark(counters,
         CStrId(Cat(Cat(Str(*fn_7100de9bf8(g_unk_7101d47310)), "#"), Str(self->owner->name)), true));

    // Jumped over: the death action's mode and mask get no lifetime markers, so they keep their own slots
    // (as fn_7100330c3c, src/game/CAbilityShinespark/CAbilityShinespark_Update_A2_b62.cpp).
    goto send;
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
send:
    UnkCentralOwner_l404c24* owner = self->owner;
    if (owner->animation && owner->field_0x1d0) {
        UnkCentralLife_l404c24* life = owner->life_holder->life;
        if (life && fn_710009d50c(life->GetClass(), fn_71008bbf8c())) {
            if (life->DeathAction(self->owner)->data != &g_string_pool->empty && !defeat->silent) {
                UnkCentralOwner_l404c24* o = self->owner;
                void* animation = o->animation;
                u64 action = life->DeathAction(o)->data->Key();
                mode.id = 0;
                mask.id = UnkAll_SpitSend().value;
                CAnimationComponent_SendActionToTrack(animation, action, 0xcf7107181622cb23, &mode, &g_unk_710164b958,
                                                      &g_unk_7172769740, &mask);
            }
        }
    }

    fn_71004053b8(self);
    if (UnkStruct_710024fa0c* component = self->owner->field_0x2a0)
        fn_710024fa0c(component, false);

    if (self->door.Get()) {
        if (UnkCentralUnitDoor_b46a2* door = fn_71004056fc(self->door.Get()))
            fn_71008ca284(door);
    }

    if (!self->reported) {
        if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
            UnkInventory_7101147868* inventory = reinterpret_cast<UnkCentralPlayer_l404c24*>(player)->inventory;
            s64 kind;
            {
                // The scenario's id is held (counted) while its kind is looked up.
                const CStrId& current = *fn_7100de9bf8(g_unk_7101d47310);
                const base::global::StringPoolEntry* id = current.data;
                CStrId held = current;
                // The report kind for a scenario id (fn_71004057d8, inlined).
                if (id == g_unk_71726c4110.data)
                    kind = 0x11;
                else if (id == g_unk_71726c4118.data)
                    kind = 0x12;
                else if (id == g_unk_71726c4120.data)
                    kind = 0x13;
                else if (id == g_unk_71726c4130.data)
                    kind = 0x14;
                else if (id == g_unk_71726c4140.data)
                    kind = 0x15;
                else
                    kind = -1;
            }
            if (kind >= 0) {
                CRntVector<UnkRecord_7101147868> records(0xf);
                fn_71003af880(&records, UnkRecord_7101147868(g_unk_71726c4108, kind));
                fn_7101148b6c(inventory, &records);
                CInventoryComponent_AppendSamusInventoryRecord(inventory, &records);
                fn_7100ec4454(Board(), true, g_unk_71726c40f8, g_unk_71726c4100, &records);
                records.Free();
            }
        }
    }
    fn_710035d558(reinterpret_cast<UnkRenderItemPair_b64a2*>(self->life_bar));
}
