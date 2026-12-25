// Unit 2666 (lua_bind): advances the first actor's current attack index to the next attack in its list
// that has an enabled entry, wrapping to the start.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAttack.h"
#include "game/CCharClassAttack.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkAttackTarget_A2_b68;
struct UnkAttackListSelf_b0143;

struct UnkAttackEntry_l086370 {
    u8 pad_0x0[0x10];
    bool enabled;
};

struct UnkAttackAI_l086370 {
    u8 pad_0x0[0x1780];
    base::global::CStrId id;
    u32 index;
};
struct UnkAttackActor_l086370 {
    u8 pad_0x0[0x240];
    UnkAttackAI_l086370* ai;
};
struct UnkAttackHolder_l086370 {
    u8 pad_0x0[0x10];
    UnkAttackActor_l086370* actor;
};

static inline UnkAttackEntry_l086370* GetEntry_l086370(CAttack* attack, u32 i) {
    return static_cast<UnkAttackEntry_l086370*>(
        fn_71003646b0(reinterpret_cast<UnkAttackTarget_A2_b68*>(attack->char_class), i));
}

namespace lua_bind {
s32 SwitchSelectedAIAttackPreset(lua_State*) {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    if (UnkAttackHolder_l086370* holder = *reinterpret_cast<UnkAttackHolder_l086370**>(manager)) {
        if (UnkAttackActor_l086370* actor = holder->actor) {
            if (UnkAttackAI_l086370* ai = actor->ai) {
                u32 index = 0;
                if (ai->id.data != &g_string_pool->empty) {
                    CAttack* attack = fn_7101105148(reinterpret_cast<UnkAttackListSelf_b0143*>(ai), ai->id.Text());
                    if (attack) {
                        s32 i = ai->index + 1;
                        for (; i < fn_71003623a4(attack); ++i) {
                            UnkAttackEntry_l086370* entry = GetEntry_l086370(attack, i);
                            if (entry && entry->enabled)
                                break;
                        }
                        if (i < fn_71003623a4(attack)) {
                            index = i;
                        } else {
                            for (i = 0; i < fn_71003623a4(attack); ++i) {
                                UnkAttackEntry_l086370* entry = GetEntry_l086370(attack, i);
                                if (entry && entry->enabled) {
                                    index = i;
                                    break;
                                }
                            }
                        }
                    }
                }
                ai->index = index;
            }
        }
    }
    return 0;
}
}  // namespace lua_bind
