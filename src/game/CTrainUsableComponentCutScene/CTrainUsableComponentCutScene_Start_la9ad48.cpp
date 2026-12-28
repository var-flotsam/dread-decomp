// CTrainUsableComponentCutScene's unit (tools/tu_map.py): the cutscene use of the train. Runs the
// "Scenario.OnLevelChangeUse" script, keeps a weak handle to the user, resolves the linked cutscene and ends
// it if needed, asks the user's movement for the interact state, then starts the use (fn_7100aa0b04) and
// requests state 6, or calls its own slot 0x2b8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkInteractRequest.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern const u8 g_unk_710164b600[] __attribute__((visibility("hidden")));

struct UnkCutsceneComponent_b53;
bool fn_71007a6d6c(UnkCutsceneComponent_b53* self);

struct UnkTrainUser_la9ad48 {
    u8 pad_0x0[0x208];
    UnkInteractMovement* movement;  // 0x208
};

struct UnkTrainLink_la9ad48 {
    u8 pad_0x0[0x10];
    void* cutscene_source;  // 0x10
};

struct UnkTrainGame_la9ad48 {
    u8 pad_0x0[0x2442];
    bool field_0x2442;
};

struct UnkTrainVtable_la9ad48 {
    void* pad_0x0[0x2b8 / 8];
    void (*vf_0x2b8)(struct UnkTrain_la9ad48* self, bool flag);
};

struct UnkTrain_la9ad48 {
    UnkTrainVtable_la9ad48* vtable;
    u8 pad_0x8[0xe0];
    WeakHandle* user;  // 0xe8
    u8 pad_0xf0[0x100 - 0xf0];
    UnkUsableStateMachine machine;  // 0x100
    u8 pad_0x1b0[0x578 - 0x1b0];
    u8 field_0x578[0x28];
    u32 phase;  // 0x5a0
    u8 pad_0x5a4[0x4];
    UnkTrainLink_la9ad48* link;  // 0x5a8
};
static_assert(__builtin_offsetof(UnkTrain_la9ad48, machine) == 0x100, "layout");
static_assert(__builtin_offsetof(UnkTrain_la9ad48, link) == 0x5a8, "layout");

bool fn_7100a9ad48(UnkTrain_la9ad48* self, UnkTrainUser_la9ad48* user, const char* const* level) {
    if (!user)
        return false;
    fn_7100000790("Scenario.OnLevelChangeUse", "s", *level ? *level : g_empty_text);
    AssignRef(&self->user, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(user)));
    if (self->phase == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x578);
            fn_710031d208(reinterpret_cast<base::CountedRef*>(&self->link),
                          reinterpret_cast<const base::CountedRef*>(&handle));
        }
        self->phase = 2;
    }
    if (UnkTrainLink_la9ad48* link = self->link) {
        if (void* source = link->cutscene_source) {
            if (void* cutscene = fn_71004067a4(source)) {
                if (!fn_71007a6d6c(static_cast<UnkCutsceneComponent_b53*>(cutscene)) &&
                    reinterpret_cast<UnkTrainGame_la9ad48*>(g_unk_7101d47310)->field_0x2442)
                    fn_71007aa604(cutscene);
            }
        }
    }
    if (UnkInteractMovement* movement = user->movement) {
        UnkInteractParams params;
        RequestInteract(movement, &params);
    }
    u64 a = fn_7100aa1f50(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 6);
    u64 b = fn_7100aa1888(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 6);
    if (fn_7100aa0b04(reinterpret_cast<UnkUsableVirt_A6_b62*>(self), a, b, g_unk_710164b600))
        self->machine.Request(6);
    else
        self->vtable->vf_0x2b8(self, false);
    return true;
}
