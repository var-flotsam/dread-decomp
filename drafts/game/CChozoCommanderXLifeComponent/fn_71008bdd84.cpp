// CChozoCommanderXLifeComponent's unit: gives the player back what the commander took (input on, the aim
// object's key list, a hyper beam reset) and sends the commander's and the player's animations their request.
// Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkAimKeyListOwner;
void fn_71003448d4(UnkAimKeyListOwner* self, bool on, base::global::CStrId* key);
void fn_71003448ec(UnkAimKeyListOwner* self, bool on, base::global::CStrId* key);
char* fn_7100846e7c(char* p0, u32 p1);
void fn_71011e4ac8(char* p0);
void fn_7100343f7c(void* self, UnkWeakTarget* other, void* const* name);
extern __attribute__((visibility("hidden"))) char g_unk_71727302a0[];
extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_7172730298;
extern __attribute__((visibility("hidden"))) void* const g_unk_710164b000;

struct UnkChozoPlayer_l8bdd84 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    void* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkStruct_710083e9d4* guns;  // 0x2a8
    UnkAimKeyListOwner* aim;     // 0x2b0
};

struct UnkChozoLife_l8bdd84 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

static inline void SendMode(void* animation, u64 hash, u32 mode_value) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = mode_value;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = UnkAll_SpitSend().value;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, &mode, &g_unk_710164b958, &g_unk_7172769740, &mask);
}

void fn_71008bdd84(UnkChozoLife_l8bdd84* self, bool flag) {
    if (auto* player = reinterpret_cast<UnkChozoPlayer_l8bdd84*>(fn_7100dec788(g_unk_7101d47310))) {
        if (player->input)
            fn_7100872460(player->input, false, false, g_unk_71727302a0);
        if (player->aim) {
            fn_71003448d4(player->aim, true, &g_unk_7172730298);
            fn_7100352b14(player->aim, self->owner, 1);
            fn_71003448ec(player->aim, true, &g_unk_7172730298);
        }
        if (player->animation)
            SendMode(player->animation, 0x84c1d4cbec00fcaaull, 2);
        if (player->guns) {
            base::global::UnkStrId id("HyperBeam", true);
            auto* beam = reinterpret_cast<base::reflection::ReflectedObject*>(fn_710083e9d4(player->guns, reinterpret_cast<const u64*>(&id), true));
            if (beam && fn_710009d50c(beam->refl_GetDynamicClass(), fn_71008424e8()))
                fn_7100846e7c(reinterpret_cast<char*>(beam), 1);
        }
        if (player->aim)
            fn_7100343f7c(player->aim, reinterpret_cast<UnkWeakTarget*>(self->owner), &g_unk_710164b000);
    }
    if (void* animation = self->owner->field_0x220) {
        if (flag) {
            base::reflection::UnkReflTypeIdArg mode_on;
            mode_on.id = 2;
            base::reflection::UnkReflTypeIdArg mask_on;
            mask_on.id = UnkAll_SpitSend().value;
            CAnimationComponent_SendActionToTrack(animation, 0x6596032ae6e891b5ull, 0xf4061ff25a2163d6ull, &mode_on, &g_unk_710164b958,
                                                  &g_unk_7172769740, &mask_on);
        } else {
            base::reflection::UnkReflTypeIdArg mode_off;
            mode_off.id = 0;
            base::reflection::UnkReflTypeIdArg mask_off;
            mask_off.id = UnkAll_SpitSend().value;
            CAnimationComponent_SendActionToTrack(animation, 0x6596032ae6e891b5ull, 0xf4061ff25a2163d6ull, &mode_off, &g_unk_710164b958,
                                                  &g_unk_7172769740, &mask_off);
        }
    }
    fn_71011e4ac8(reinterpret_cast<char*>(fn_7100deac84(g_unk_7101d47310)->field_0x2d0));
}
