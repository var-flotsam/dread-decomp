// CAbilitySpeedBooster's unit (tools/tu_map.py unit 435): stops the speed booster. While active, swaps the
// player's timeline ids by the movement state and `on`, re-arms the shinespark ids when it is charged, then
// calls fn_71002f9460(self, 0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbility.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkSelf_710030c0c0;

extern const u64 g_unk_7101649090;
extern const u64 g_unk_7101649098;
extern const u64 g_unk_71016490a0;
extern const u64 g_unk_71016490a8;
extern const u64 g_unk_71016490b0;
extern const u64 g_unk_71016490b8;
extern const u64 g_unk_71016490c0;
extern const u64 g_unk_71016490c8;

struct UnkStateHolder_l33e688 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkMovement_l33e688 {
    u8 pad_0x0[0xf9];
    u8 field_0xf9;
    u8 pad_0xfa[0x3a8 - 0xfa];
    u8 field_0x3a8;
    u8 pad_0x3a9[0x2d08 - 0x3a9];
    UnkStateHolder_l33e688* field_0x2d08;
};
static_assert(__builtin_offsetof(UnkMovement_l33e688, field_0x2d08) == 0x2d08, "layout");

struct UnkShinespark_l33e688 {
    u8 pad_0x0[0x6b0];
    UnkStateHolder_l33e688* field_0x6b0;
};

struct UnkSpeedBooster_l33e688 {
    u8 pad_0x0[0x20];
    UnkStateHolder_l33e688* state_holder;  // 0x20
    u8 pad_0x28[0xb4 - 0x28];
    s32 state;  // 0xb4
    u8 pad_0xb8[0xc0 - 0xb8];
    UnkAbilitySet* abilities;  // 0xc0
    u8 pad_0xc8[0x394 - 0xc8];
    u8 field_0x394;
    u8 pad_0x395[0x3b8 - 0x395];
    UnkStateHolder_l33e688* field_0x3b8;

    bool InState(s32 s) const {
        s32 current = state;
        if (current == 7) {
            if (!state_holder)
                return false;
            current = state_holder->state;
        }
        return current == s;
    }
};
static_assert(__builtin_offsetof(UnkSpeedBooster_l33e688, field_0x3b8) == 0x3b8, "layout");

inline void SetMask(UnkTimelineComponent* timeline, const u64& id) {
    alignas(8) u32 mask = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, &id, &mask, false, -1.0f);
}

// Removes `id` if it is set, then sets it to the mask of all timeline layers.
inline void ResetMask(UnkTimelineComponent* timeline, const u64* id) {
    if (fn_7100a2cfe8(timeline, id))
        fn_7100a2b7b8(timeline, id);
    SetMask(timeline, *id);
}

void fn_710033e688(UnkSpeedBooster_l33e688* self, bool on) {
    if (self->InState(6) || self->field_0x394) {
        if (auto* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))) {
            if (auto* timeline = static_cast<UnkTimelineComponent*>(player->field_0x2e8)) {
                fn_7100a2b7b8(timeline, &g_unk_7101649030);
                UnkStateHolder_l33e688* boost = self->field_0x3b8;
                if (boost && boost->state == 1 && self->field_0x394) {
                    if (on) {
                        SetMask(timeline, g_unk_7101649090);
                    } else {
                        SetMask(timeline, g_unk_7101649098);
                    }
                } else if (auto* movement = static_cast<UnkMovement_l33e688*>(player->field_0x208)) {
                    UnkStateHolder_l33e688* holder = movement->field_0x2d08;
                    s32 kind = holder ? holder->state : 0;
                    bool other = false;
                    if (holder) {
                        if (kind == 1 || (kind == 8 && movement->field_0xf9)) {
                            if (fn_71009e75e8(reinterpret_cast<UnkFlagged*>(movement))) {
                                if (on) {
                                    SetMask(timeline, g_unk_71016490a0);
                                } else {
                                    ResetMask(timeline, &g_unk_71016490a0);
                                    SetMask(timeline, g_unk_71016490a8);
                                }
                            } else {
                                other = true;
                            }
                        } else if (kind == 3) {
                            if (on) {
                                SetMask(timeline, g_unk_71016490c0);
                            } else {
                                ResetMask(timeline, &g_unk_71016490c0);
                                SetMask(timeline, g_unk_71016490c8);
                            }
                        } else if (kind == 8) {
                            other = movement->field_0x3a8 != 0;
                        } else {
                            other = (kind | 4) == 6;
                        }
                    }
                    if (other) {
                        if (on) {
                            SetMask(timeline, g_unk_71016490b0);
                        } else {
                            if (fn_7100a2cfe8(timeline, &g_unk_7101649028))
                                fn_7100a2b7b8(timeline, &g_unk_7101649028);
                            SetMask(timeline, g_unk_71016490b8);
                        }
                    }
                } else if (player->field_0x210) {
                    if (on) {
                        SetMask(timeline, g_unk_71016490b0);
                    } else {
                        SetMask(timeline, g_unk_71016490b8);
                    }
                }
                if (on) {
                    auto* ability = fn_71003012f8(self->abilities, fn_7100327d14());
                    if (ability) {
                        auto* obj = reinterpret_cast<base::reflection::ReflectedObject*>(ability);
                        if (fn_710009d50c(obj->refl_GetDynamicClass(), fn_71003255a4())) {
                            UnkStateHolder_l33e688* charge =
                                reinterpret_cast<UnkShinespark_l33e688*>(ability)->field_0x6b0;
                            if (charge && charge->state == 2) {
                                SetMask(timeline, g_unk_7101649030);
                                SetMask(timeline, StringCrc64("ability_shinespark_allow_activation_no_transition", 0x31));
                            }
                        }
                    }
                }
            }
        }
    }
    fn_71002f9460(reinterpret_cast<UnkSelf_710030c0c0*>(self), 0);
}
