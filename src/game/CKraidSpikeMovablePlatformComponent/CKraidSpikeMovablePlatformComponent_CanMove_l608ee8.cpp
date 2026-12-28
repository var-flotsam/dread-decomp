// CKraidSpikeMovablePlatformComponent unit (tools/tu_map.py unit 931): whether the platform may move: the base
// check (fn_710095268c) has to pass and, when there is a player with a life component, fn_7101161088 has to say
// no to that component. The answer is a whole word (0 or 1).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CLifeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkKraidSpikePlatform_l608ee8;

struct UnkKraidSpikePlayer_l608ee8 {
    u8 pad_0x0[0x1b8];
    void* life;  // 0x1b8
};

bool fn_710095268c(UnkKraidSpikePlatform_l608ee8* self);

// 1 while fn_7101161088 says no to the player's life component. Its answer is read as a byte's low bit here.
static inline u32 MayMove_l608ee8(void* life) {
    u8 answer = reinterpret_cast<u8 (*)(void*)>(fn_7101161088)(life);
    return !(answer & 1);
}

u32 fn_7100608ee8(UnkKraidSpikePlatform_l608ee8* self) {
    bool allowed = fn_710095268c(self);
    if (allowed) {
        auto* player = reinterpret_cast<UnkKraidSpikePlayer_l608ee8*>(fn_7100dec788(g_unk_7101d47310));
        if (player && player->life)
            return MayMove_l608ee8(player->life);
    }
    return allowed;
}
