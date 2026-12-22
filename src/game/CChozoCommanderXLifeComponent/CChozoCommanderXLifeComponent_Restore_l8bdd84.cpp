// CChozoCommanderXLifeComponent unit: restores the player's input, aim keys and hyper beam gun, then sends
// the owner's animation an action chosen by a flag. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CGunComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkAimKeyListOwner;
struct UnkSelf_343f7c;
struct UnkWeakTarget;
void fn_71003448d4(UnkAimKeyListOwner* self, bool on, base::global::CStrId* key);
void fn_71003448ec(UnkAimKeyListOwner* self, bool on, base::global::CStrId* key);
void fn_7100343f7c(UnkSelf_343f7c* self, UnkWeakTarget* other, void* const* name);
char* fn_7100846e7c(char* p0, u32 p1);
void fn_71011e4ac8(char* p0);
__attribute__((visibility("hidden"))) extern char g_unk_71727302a0[];
__attribute__((visibility("hidden"))) extern char g_unk_7172730298[];
__attribute__((visibility("hidden"))) extern void* g_unk_710164b000[];

// Sends the action `id` to the track `track`, with the default blend time, from its start.
inline bool UnkSendAction(void* target, u64 id, u64 track, UnkFlags_7101176ea8 flags, UnkFlags_7101176ea8 layers) {
    return CAnimationComponent_SendActionToTrack(
        target, id, track, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags), &g_action_blend_time_default,
        &g_anim_time_ref_start, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

struct UnkCommanderOwner_l8bdd84 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

struct UnkCommanderLife_l8bdd84 {
    u8 pad_0x0[0x30];
    UnkCommanderOwner_l8bdd84* owner;  // 0x30
};

struct UnkCommanderPlayer_l8bdd84 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    void* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkStruct_710083e9d4* guns;  // 0x2a8
    UnkAimKeyListOwner* aim;     // 0x2b0
};

void fn_71008bdd84(void* life, bool flag) {
    auto* self = static_cast<UnkCommanderLife_l8bdd84*>(life);
    auto* player = reinterpret_cast<UnkCommanderPlayer_l8bdd84*>(fn_7100dec788(g_unk_7101d47310));
    if (player) {
        if (player->input)
            fn_7100872460(player->input, false, false, g_unk_71727302a0);
        if (player->aim) {
            fn_71003448d4(player->aim, true, reinterpret_cast<base::global::CStrId*>(g_unk_7172730298));
            fn_7100352b14(player->aim, reinterpret_cast<UnkActor*>(self->owner), 1);
            fn_71003448ec(player->aim, true, reinterpret_cast<base::global::CStrId*>(g_unk_7172730298));
        }
        if (player->animation)
            UnkSendAction(player->animation, 0x84c1d4cbec00fcaaull, 0xf4061ff25a2163d6ull, 2,
                          base::global::timeline::AllLayers().bits);
        if (player->guns) {
            auto* gun = reinterpret_cast<base::reflection::ReflectedObject*>(fn_710083e9d4(
                player->guns, reinterpret_cast<const u64*>(&static_cast<const base::global::CStrId&>(
                                  base::global::CStrId("HyperBeam", true))),
                true));
            if (gun && fn_710009d50c(gun->refl_GetDynamicClass(), fn_71008424e8()))
                fn_7100846e7c(reinterpret_cast<char*>(gun), 1);
        }
        if (player->aim)
            fn_7100343f7c(reinterpret_cast<UnkSelf_343f7c*>(player->aim), reinterpret_cast<UnkWeakTarget*>(self->owner),
                          g_unk_710164b000);
    }
    void* animation = self->owner->animation;
    if (animation) {
        switch (static_cast<int>(flag)) {
            base::reflection::UnkReflTypeIdArg mode_a;
            base::reflection::UnkReflTypeIdArg mask_a;
            base::reflection::UnkReflTypeIdArg mode_b;
            base::reflection::UnkReflTypeIdArg mask_b;
        case 1:
            mode_a.id = 2;
            mask_a.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x6596032ae6e891b5ull, 0xf4061ff25a2163d6ull, &mode_a,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask_a);
            break;
        default:
            mode_b.id = 0;
            mask_b.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x6596032ae6e891b5ull, 0xf4061ff25a2163d6ull, &mode_b,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask_b);
            break;
        }
    }
    fn_71011e4ac8(reinterpret_cast<char*>(fn_7100deac84(g_unk_7101d47310)->field_0x2d0));
}
