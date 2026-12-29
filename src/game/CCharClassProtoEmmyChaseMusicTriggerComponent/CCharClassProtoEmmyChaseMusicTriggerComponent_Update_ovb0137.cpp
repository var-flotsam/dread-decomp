// CCharClassProtoEmmyChaseMusicTriggerComponent's unit (tools/tu_map.py): the trigger's update (the music manager as src/game/CCharClassFadeOutMusicEvent/CCharClassFadeOutMusicEvent_Run_ovb0116.cpp reaches it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CActorComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassBaseTriggerComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2523.h"
#include "game/UnkEmmyRegistry_b55.h"
#include "game/UnkTU2553.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"
#include "game/UnkMask.h"

using base::global::CRntString;

struct UnkFan_A4_b74;
struct UnkPlayer;
struct UnkInventory;
struct UnkActor;
struct UnkStruct_710024fa0c;

// The music manager, created on first use.
static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

struct UnkChaseEmmyEntity_ovb0137 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
};

struct UnkChaseEmmy_ovb0137 {
    u8 pad_0x0[0x10];
    UnkChaseEmmyEntity_ovb0137* entity;  // 0x10
};

struct UnkChasePlayer_ovb0137 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
};

struct UnkChaseMusicTrigger_ovb0137 {
    u8 pad_0x0[0x9b8];
    s32 field_0x9b8;
};

// After the base update, once the player has the central unit energy, fades the chase music out
// (channel 2, mask 0x80) and switches the trigger off while an E.M.M.I. chases and the cutscene
// music is playing.
void fn_7100717108(UnkChaseMusicTrigger_ovb0137* self, f32 dt) {
    fn_7100a474f8(reinterpret_cast<UnkFan_A4_b74*>(self), dt);
    if (self->field_0x9b8 < 1)
        return;
    UnkChasePlayer_ovb0137* player = reinterpret_cast<UnkChasePlayer_ovb0137*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    UnkInventory* inventory = player->inventory;
    if (!inventory)
        return;
    CGameBBPropID& qid = ItemQualifiedId(g_unk_717275ac18);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_717275ac18), base::global::CStrId::Empty());
    if (!fn_71011428bc(inventory, qid))
        return;
    UnkEmmyList_b55& list = g_unk_71726af0a8->field_0x8;
    UnkChaseEmmy_ovb0137** items = reinterpret_cast<UnkChaseEmmy_ovb0137**>(list.storage);
    for (UnkChaseEmmy_ovb0137 **it = items, **end = items + list.count; it != end; ++it) {
        if (!fn_7100d7bea0((*it)->entity->actor, true))
            continue;
        void* manager = MusicManager();
        bool playing;
        {
            CRntString name("cut_0048firstcupowerobtention");
            playing = fn_7100fd76d4(manager, &name);
        }
        if (!playing)
            continue;
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(MusicManager()), UnkMask(2), UnkMask(0x80), -1.0f);
        fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self), false);
    }
}
