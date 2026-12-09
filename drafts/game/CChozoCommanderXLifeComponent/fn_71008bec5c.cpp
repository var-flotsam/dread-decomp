// CChozoCommanderXLifeComponent unit: handles an event of the Chozo Commander X fight. On one kind it wakes the
// player's object; on another it records the property, sends the "#MLOG_DEFEAT_BOSS_COMMANDER_X" message, hands
// control back to the player and reports the boss's defeat records. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CChozoCommanderXLifeComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/CInputComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkMlogMessage_b42a1.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

void fn_71008bdd84(void* self, bool flag);
extern __attribute__((visibility("hidden"))) char g_unk_71727302a0[];
extern CStrId g_unk_71727302b8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727302c0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727302c8 __attribute__((visibility("hidden")));

struct UnkInventory_7101147868;
void fn_7101148b6c(UnkInventory_7101147868* self, CRntVector<UnkRecord_7101147868>* records);
void CInventoryComponent_AppendSamusInventoryRecord(UnkInventory_7101147868* self,
                                                    CRntVector<UnkRecord_7101147868>* records);
struct UnkReporter_lec4454;
struct UnkReportEntry_lec4454;
bool fn_7100ec4454(UnkReporter_lec4454* self, u32 kind, CStrId a, CStrId b,
                   CRntVector<UnkReportEntry_lec4454>* extra);

struct UnkHashed_l8bec5c {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkEventTarget_l8bec5c {
    u8 pad_0x0[0x38];
    UnkHashed_l8bec5c* kind;  // 0x38
};

struct UnkEventSender_l8bec5c {
    u8 pad_0x0[0x10];
    UnkEventTarget_l8bec5c* target;  // 0x10
};

struct UnkEvent_l8bec5c {
    u32 kind;
    u32 pad_0x4;
    UnkEventSender_l8bec5c* sender;  // 0x8
    UnkHashed_l8bec5c* type;         // 0x10
};

struct UnkPlayerInput_l8bec5c {
    virtual void vf_0x0();
};

struct UnkPlayerBody_l8bec5c {
    virtual void vf_0x0();
    u8 pad_0x8[0x511];
    bool field_0x519;
};

struct UnkPlayerView_l8bec5c {
    u8 pad_0x0[0x1c0];
    UnkPlayerBody_l8bec5c* body;  // 0x1c0
    u8 pad_0x1c8[0x10];
    void* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    void* animation;  // 0x220
    u8 pad_0x228[0x270 - 0x228];
    UnkInventory_7101147868* inventory;  // 0x270
};

struct UnkPropKey_l8bec5c {
    u8 pad_0x0[0x10];
    u64 key;  // 0x10
};

struct UnkPropEntry_l8bec5c {
    u8 pad_0x0[0x10];
};

struct UnkCommanderLife_l8bec5c {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x250];
    UnkPropEntry_l8bec5c* entries;  // 0x288
    u64* keys;                      // 0x290
    u32 count;                      // 0x298
    u8 pad_0x29c[0x2f8 - 0x29c];
    u8 items[0x28];  // 0x2f8
    u32 state;       // 0x320
    u32 pad_0x324;
    base::CountedRef handle;  // 0x328
};
static_assert(__builtin_offsetof(UnkCommanderLife_l8bec5c, handle) == 0x328, "layout");

struct UnkCounted_l8bec5c : base::RefCounted {
    void* target;  // 0x10
};

struct UnkReportBoard_l8bec5c {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};

u32 fn_71008bec5c(UnkCommanderLife_l8bec5c* self, UnkEvent_l8bec5c* event) {
    if (!event->sender || event->type->hash != 0xf4061ff25a2163d6 || !event->sender->target ||
        event->kind != 1)
        return 1;
    u64 what = event->sender->target->kind->hash;
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    switch (what) {
    case 0x87987b4938241bde:
        fn_71008bdd84(self, true);
        return 1;
    case 0x5656449f3bcd0112: {
    UnkGameManager* manager = g_unk_7101d47310;
        CBlackboard::CSection* section;
        {
            CStrId section_id = fn_71011a2fbc(manager->field_0x608);
            section = fn_71010472e0(&manager->field_0x968, section_id);
        }
    if (section) {
        u32 index = 0;
        while (index < self->count && self->keys[index] != reinterpret_cast<UnkPropKey_l8bec5c*>(&g_unk_7172730210)->key)
            ++index;
        bool value = true;
        if (!manager->field_0x968.field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = &value;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&self->entries[index]), &v);
        }
    }

    UnkMlogMessage_b42a1 message(CStrId("#MLOG_DEFEAT_BOSS_COMMANDER_X", true));
    fn_7100456b7c(reinterpret_cast<u8*>(manager) + 0x2128, &message);

    if (self->state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->items);
            fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
    if (UnkCounted_l8bec5c* counted = static_cast<UnkCounted_l8bec5c*>(self->handle.ptr)) {
        if (counted->target) {
            if (void* object = fn_71004067a4(counted->target))
                fn_71007a8280(object);
        }
    }
    fn_7100232c68(self->owner);

    if (UnkPlayerView_l8bec5c* player = reinterpret_cast<UnkPlayerView_l8bec5c*>(fn_7100dec788(g_unk_7101d47310))) {
        if (player->input)
            fn_7100872460(static_cast<UnkInputComponent*>(player->input), false, false, g_unk_71727302a0);
        if (player->animation)
            {
                mode.id = 2;
                mask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(player->animation, 0xa2a1952d1a83a040, 0xf4061ff25a2163d6, &mode,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
            }
    }
    fn_7100e8f9a0(static_cast<char*>(g_unk_7101d47310->field_0x2228), true, reinterpret_cast<CStrId*>(g_unk_71727302a0));

    if (UnkPlayerView_l8bec5c* player = reinterpret_cast<UnkPlayerView_l8bec5c*>(fn_7100dec788(g_unk_7101d47310))) {
        UnkInventory_7101147868* inventory = player->inventory;
        CRntVector<UnkRecord_7101147868> records(0xf);
        UnkRecord_7101147868 record(g_unk_71727302c8, 0x10);
        fn_71003af880(&records, static_cast<UnkRecord_7101147868&&>(record));
        fn_7101148b6c(inventory, &records);
        CInventoryComponent_AppendSamusInventoryRecord(inventory, &records);
        UnkSettings_b0158* board = g_unk_71726bc568;
        if (!board) {
            board = reinterpret_cast<UnkSettings_b0158*>(new (AllocateObject(0x30, 0x3f)) UnkReportBoard_l8bec5c());
            g_unk_71726bc568 = board;
        }
        fn_7100ec4454(reinterpret_cast<UnkReporter_lec4454*>(board), true, g_unk_71727302b8, g_unk_71727302c0,
                      reinterpret_cast<CRntVector<UnkReportEntry_lec4454>*>(&records));
        records.Free();
    }
        return 0;
    }
    case 0x6596032ae6e891b5: {
        UnkGameManager* manager = g_unk_7101d47310;
        UnkPlayerView_l8bec5c* player = reinterpret_cast<UnkPlayerView_l8bec5c*>(fn_7100dec788(manager));
        if (player && player->body) {
            player->body->field_0x519 = true;
            reinterpret_cast<void (***)(void*, u32, u32)>(player->body)[0][0x180 / 8](player->body, 0, 0);
        }
        fn_7100e8f9a0(static_cast<char*>(manager->field_0x2228), true, reinterpret_cast<CStrId*>(g_unk_71727302a0));
        return 0;
        }
    default:
        return 1;
    }
}
