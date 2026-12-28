// CChozoCommanderUltimateGrabAttack's unit (tools/tu_map.py unit 658): per-frame update of the grab. Advances
// the timer at +0x140; unless the attack was already used (+0x13b) or the owner's attack is a melee damage
// track, a chozo commander AI component on the owner hits the player's life component with a damage request;
// then, while the player's attack is a fade-to-black death track and the life (+0x54) is not positive, starts
// or runs down the +0x144 countdown.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoCommanderUltimateGrabAttack.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkPlayerObject.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec_710048a194.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using UnkAttack = UnkAnimationComponent;

struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;
extern const u64 g_unk_7101649668 __attribute__((visibility("hidden")));

struct UnkPlayer {
    u8 pad_0x0[0x1c0];
    UnkPlayerObject* field_0x1c0;
    u8 pad_0x1c8[0x58];
    UnkAttack* field_0x220;
};

struct UnkOwner {
    u8 pad_0x0[0x38];
    u8 field_0x38[1];
    u8 pad_0x39[0x1e7];
    UnkAttack* field_0x220;
};

struct UnkGrabRequest_l4411 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x11];
    bool field_0x21;
    u8 pad_0x22[0xd6];
    f32 field_0xf8;
    u8 pad_0xfc[0x4];

    UnkGrabRequest_l4411() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkGrabRequest_l4411() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};

struct UnkGrabLife_l4411 {
    void** vtable;
    u8 pad_0x8[0x4c];
    f32 life;  // 0x54
    u8 pad_0x58[0x4];
    bool guarded;  // 0x5c

    void vf_0x168(f32 value, bool flag) {
        reinterpret_cast<void (*)(UnkGrabLife_l4411*, f32, bool)>(vtable[0x168 / 8])(this, value, flag);
    }
};

struct UnkGrabAI {
    void** vtable;
    u8 pad_0x8[0x15a4];
    f32 field_0x15ac;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkGrabAI*)>(vtable[0])(this);
    }
};

struct UnkAIHolder {
    u8 pad_0x0[0x10];
    UnkGrabAI* ai;
};

struct UnkGrabOwner {
    u8 pad_0x0[0x240];
    UnkAIHolder* holder;
};

struct UnkGrabSelf {
    u8 pad_0x0[0x8];
    UnkGrabOwner* owner;
    u8 pad_0x10[0x12b];
    bool used;  // 0x13b
    u8 pad_0x13c[4];
    f32 field_0x140;
    f32 field_0x144;
};

void fn_7100441134(UnkGrabSelf* self, f32 delta) {
    self->field_0x140 = self->field_0x140 + delta;
    if (!self->used) {
        if (!fn_710117b348(fn_7100defcd4(g_unk_7101d47310)->field_0x220, fn_7100d19258())) {
            UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
            UnkAIHolder* holder = self->owner->holder;
            if (holder) {
                UnkGrabAI* ai = holder->ai;
                if (ai) {
                    UnkGrabLife_l4411* life = reinterpret_cast<UnkGrabLife_l4411*>(player->field_0x1c0);
                    bool isAI = fn_710009d50c(ai->vf_0x0(), reinterpret_cast<const base::reflection::CType*>(fn_710044d0c0()));
                    if (life && isAI) {
                        UnkGrabRequest_l4411 request;
                        request.field_0x21 = true;
                        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), ai->field_0x15ac);
                        AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
                        fn_7101166c6c(reinterpret_cast<UnkGrabLife_A2_b71*>(life), reinterpret_cast<UnkGrabRequest_A2_b71*>(&request));
                        f32 damage = request.field_0xf8;
                        player = fn_7100dec788(g_unk_7101d47310);
                        if (player) {
                            auto* playerLife = reinterpret_cast<UnkGrabLife_l4411*>(player->field_0x1c0);
                            if (playerLife) {
                                self->used = true;
                                if (!playerLife->guarded || !(playerLife->life <= damage))
                                    playerLife->vf_0x168(playerLife->life - damage, true);
                                fn_7100dcdc18(reinterpret_cast<void*>(g_unk_71726bc570));
                            }
                        }
                    }
                }
            }
        }
    }
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (player) {
        UnkPlayerObject* object = player->field_0x1c0;
        if (object) {
            UnkAttack* attack = player->field_0x220;
            if (attack && fn_710117b348(attack, fn_7100c19578()) && object->field_0x54 <= 0.0f) {
                f32 timer = self->field_0x144;
                if (timer < 0.0f) {
                    player = fn_7100dec788(g_unk_7101d47310);
                    if (player)
                        fn_7100d7c828(reinterpret_cast<UnkActor*>(player), &g_unk_7101649668, false);
                    void* effects = g_unk_7101d47310->field_0x1040;
                    if (!fn_7101053a7c(effects) && !fn_7101053a0c(effects)) {
                        self->field_0x144 = 0.33f;
                        UnkVec_710048a194 position;
                        position.xy = 0;
                        position.z = 0;
                        fn_7101053850(effects, &position, 1, 0.33f, 1.0f);
                    }
                } else {
                    timer = timer - delta;
                    self->field_0x144 = timer;
                    if (timer < 0.0f)
                        object->vf_0x180(0, 0);
                }
            }
        }
    }
}
