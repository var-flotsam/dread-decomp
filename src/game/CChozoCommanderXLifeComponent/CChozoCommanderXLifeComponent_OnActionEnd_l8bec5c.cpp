// CChozoCommanderXLifeComponent unit: handles the end of an action on the main track. After the action that
// restores the player (0x8798...) it hands control back; after the defeat (0x5656...) it stores "Dead" in the
// scenario's blackboard, sends "#MLOG_DEFEAT_BOSS_COMMANDER_X", plays the linked cutscene, hides the owner and reports
// the defeat; after the last one (0x6596...) it kills the player. Returns false for the last two.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CChozoCommanderXLifeComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/CInputComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkMlogMessage_b42a1.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2569.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkInventory_7101147868;
void CInventoryComponent_AppendSamusInventoryRecord(UnkInventory_7101147868* self,
                                                    CRntVector<UnkRecord_7101147868>* records);

// The name under which the player's input is held.
extern __attribute__((visibility("hidden"))) char g_unk_71727302a0[];
extern CStrId g_unk_71727302b8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727302c0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727302c8 __attribute__((visibility("hidden")));

static const u64 kMainTrack = 0xf4061ff25a2163d6;

struct UnkNamed_l8bec5c {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkAction_l8bec5c {
    u8 pad_0x0[0x38];
    UnkNamed_l8bec5c* name;  // 0x38
};

struct UnkPlaying_l8bec5c {
    u8 pad_0x0[0x10];
    UnkAction_l8bec5c* action;  // 0x10
};

struct UnkActionEvent_l8bec5c {
    u32 kind;
    UnkPlaying_l8bec5c* playing;  // 0x8
    UnkNamed_l8bec5c* track;      // 0x10
};

struct UnkPlayerLife_l8bec5c;
struct UnkPlayerLifeVtable_l8bec5c {
    void* pad_0x0[0x180 / 8];
    void (*vf_0x180)(UnkPlayerLife_l8bec5c* self, u32 a, u32 b);
};
struct UnkPlayerLife_l8bec5c {
    const UnkPlayerLifeVtable_l8bec5c* vtable;
    u8 pad_0x8[0x511];
    bool field_0x519;
};

struct UnkPlayerView_l8bec5c {
    u8 pad_0x0[0x1c0];
    UnkPlayerLife_l8bec5c* life;  // 0x1c0
    u8 pad_0x1c8[0x10];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    void* animation;  // 0x220
    u8 pad_0x228[0x270 - 0x228];
    UnkInventory_7101147868* inventory;  // 0x270
};

static inline UnkPlayerView_l8bec5c* Player() {
    return reinterpret_cast<UnkPlayerView_l8bec5c*>(fn_7100dec788(g_unk_7101d47310));
}

struct UnkLinkCounted_l8bec5c : base::RefCounted {
    void* target;  // 0x10
};

// A link to an entity, resolved from the source on first use (state 1 -> 2).
struct UnkLazyLink_l8bec5c {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    void Resolve() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
    }
    void* Get() {
        Resolve();
        UnkLinkCounted_l8bec5c* counted = static_cast<UnkLinkCounted_l8bec5c*>(handle.ptr);
        return counted ? counted->target : nullptr;
    }
};

struct UnkSavedValue_l8bec5c {
    CStrId id;
    u64 field_0x8;
};

struct UnkCommanderXLife_l8bec5c {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x250];
    UnkSavedValue_l8bec5c* values;  // 0x288: the saved properties' ids, by name
    u64* keys;                      // 0x290
    u32 count;                      // 0x298
    u8 pad_0x29c[0x2f0 - 0x29c];
    UnkLazyLink_l8bec5c cutscene;  // 0x2f0

    // The saved id of a property (one past the end when there is none).
    CStrId& SavedId(const UnkProperty& property) {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* names = keys;
            u64 key = reinterpret_cast<u64>(property.name.data);
            for (; index != n; ++index) {
                if (names[index] == key)
                    break;
            }
        }
        return values[index].id;
    }
};
static_assert(__builtin_offsetof(UnkCommanderXLife_l8bec5c, cutscene) == 0x2f0, "layout");

// Sends the action `id` to the main track with `mode`.
static inline void SendAction(void* target, u64 id, UnkSpawnFlags_le0014c mode, UnkSpawnFlags_le0014c layers) {
    CAnimationComponent_SendActionToTrack(
        target, id, kMainTrack, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&mode),
        &g_action_blend_time_default, &g_anim_time_ref_start,
        reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

// Stores the flag at `value` under `id` in the blackboard's section, unless the blackboard is locked.
static inline void StoreFlag(CBlackboard* blackboard, CBlackboard::CSection* section, CStrId& id, bool* value) {
    if (!blackboard->field_0xe8) {
        UnkTypedValue v;
        v.type = base::reflection::ValueType<bool>();
        v.value = value;
        fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&id), &v);
    }
}

// The message by a text id taken by value.
static inline UnkMlogMessage_b42a1 MlogMessage(CStrId text) { return UnkMlogMessage_b42a1(text); }

// The report board (0x30 bytes): the records and a flag.
struct UnkReportBoard_l8bec5c {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};

static inline UnkSettings_b0158* Board() {
    UnkSettings_b0158* board = g_unk_71726bc568;
    if (!board) {
        board = reinterpret_cast<UnkSettings_b0158*>(new (AllocateObject(0x30, 0x3f)) UnkReportBoard_l8bec5c());
        g_unk_71726bc568 = board;
    }
    return board;
}

bool fn_71008bec5c(UnkCommanderXLife_l8bec5c* self, UnkActionEvent_l8bec5c* event) {
    if (!event->playing || event->track->hash != kMainTrack)
        return true;
    UnkAction_l8bec5c* action = event->playing->action;
    if (!action || event->kind != 1)
        return true;

    switch (action->name->hash) {
    case 0x87987b4938241bde:
        fn_71008bdd84(self, true);
        return true;
    case 0x5656449f3bcd0112: {
        UnkGameManager* manager = g_unk_7101d47310;
        CBlackboard* blackboard = &manager->field_0x968;
        if (CBlackboard::CSection* section = fn_71010472e0(blackboard, fn_71011a2fbc(manager->field_0x608))) {
            CStrId& id = self->SavedId(g_unk_7172730210);
            bool dead = true;
            StoreFlag(blackboard, section, id, &dead);
        }

        UnkMlogMessage_b42a1 message = MlogMessage(CStrId("#MLOG_DEFEAT_BOSS_COMMANDER_X", true));
        fn_7100456b7c(&g_unk_7101d47310->pad_0x20a9[0x2128 - 0x20a9], &message);

        if (self->cutscene.Get()) {
            if (void* cutscene = fn_71004067a4(self->cutscene.Get()))
                fn_71007a8280(cutscene);
        }
        fn_7100232c68(self->owner);

        if (UnkPlayerView_l8bec5c* player = Player()) {
            if (player->input)
                fn_7100872460(player->input, false, false, g_unk_71727302a0);
            if (void* animation = player->animation)
                SendAction(animation, 0xa2a1952d1a83a040, UnkSpawnFlags_le0014c(2),
                           UnkSpawnFlags_le0014c(base::global::timeline::AllLayers().bits));
        }
        fn_7100e8f9a0(static_cast<char*>(g_unk_7101d47310->field_0x2228), true,
                      reinterpret_cast<CStrId*>(g_unk_71727302a0));

        if (UnkPlayerView_l8bec5c* player = Player()) {
            UnkInventory_7101147868* inventory = player->inventory;
            CRntVector<UnkRecord_7101147868> records(0xf);
            fn_71003af880(&records, UnkRecord_7101147868(g_unk_71727302c8, s64(0x10)));
            fn_7101148b6c(inventory, &records);
            CInventoryComponent_AppendSamusInventoryRecord(inventory, &records);
            fn_7100ec4454(reinterpret_cast<UnkReporter_lec4454*>(Board()), true, g_unk_71727302b8, g_unk_71727302c0,
                          reinterpret_cast<CRntVector<UnkReportEntry_lec4454>*>(&records));
            records.Free();
        }
        return false;
    }
    case 0x6596032ae6e891b5: {
        UnkPlayerView_l8bec5c* player = Player();
        if (player && player->life) {
            player->life->field_0x519 = true;
            player->life->vtable->vf_0x180(player->life, 0, 0);
        }
        fn_7100e8f9a0(static_cast<char*>(g_unk_7101d47310->field_0x2228), true,
                      reinterpret_cast<CStrId*>(g_unk_71727302a0));
        return false;
    }
    }
    return true;
}
