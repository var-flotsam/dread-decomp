// CHydrogigaAIComponent's unit: what the component does when Hydrogiga is defeated: sends the
// "#MLOG_DEFEAT_BOSS_HYDROGIGA" message, resets the collisions, stops the player's object, the dropped
// items and the component, fades two music slots and runs the owner's defeat step. Names and layouts are placeholders.
// Best graded version (attempt 1, 96.7%): only the CStrId temporary and the callback share a stack slot here.
#include "base/global/CStrId.h"
#include "game/CActorComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkGameManager.h"
#include "game/UnkMlogMessage_b42a1.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU341.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CStrId;

char* fn_710034f8d8(char* p0);
void fn_7100e2e78c(void* self_, bool flag);
char* fn_71005c4824(char* p0, char* p1, char* p2);

struct UnkHydrogigaAI_l5bfb88 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
};

static inline void* DroppedItemManager() {
    if (!g_unk_71726eb3e8) {
        void* m = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(m);
        g_unk_71726eb3e8 = m;
    }
    return g_unk_71726eb3e8;
}

static inline void* MusicManager() {
    if (!g_unk_71726bc560) {
        void* m = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(m);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(m);
    }
    return g_unk_71726bc560;
}

bool fn_71005bfb88(UnkHydrogigaAI_l5bfb88* self) {
    UnkMlogMessage_b42a1 message(CStrId("#MLOG_DEFEAT_BOSS_HYDROGIGA", true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128, &message);

    if (UnkCollisionContainer* collision = self->owner->field_0x2a0)
        fn_7100861148(reinterpret_cast<UnkStruct_7100861148*>(collision));

    if (auto* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))) {
        if (void* object = player->field_0x2b0)
            fn_710034f8d8(static_cast<char*>(object));
    }

    fn_7100e2e78c(DroppedItemManager(), false);
    fn_71011995c0(g_unk_7101d47330, UnkCallback_kr{self, reinterpret_cast<void (*)()>(fn_71005c4824)});
    fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self), false);

    fn_7100fdcf2c(MusicManager(), 0, true, 0.2f);
    fn_7100fdcf2c(MusicManager(), 1, false, 0.2f);

    fn_7100232c68(self->owner);
    return true;
}
