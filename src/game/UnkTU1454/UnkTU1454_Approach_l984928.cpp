// Unit 1454 (tools/tu_map.py): fn_7100984928 switches the state machine at +0xe0 to state 2 when the target is
// out of reach (fn_7100984d24), else to state 1, sends the owner's animation component the matching id and
// resets the values at +0x3c0 (a switch on the result: each case's send arguments keep their own stack slots).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGrappleSwing_TU1454.h"
#include "game/UnkTU1450.h"
#include "../../game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkNpc_b0248;
bool fn_7100984d24(UnkNpc_b0248* self);

struct UnkIdHolder_l984928 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkOwner_l984928 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkLink_l984928 {
    u8 pad_0x0[0x30];
    UnkOwner_l984928* owner;
};

struct UnkVec2_l984928 {
    f32 x, y;
};

struct Unk_l984928 {
    u8 pad_0x0[0xe0];
    UnkSwingMachine_TU1454 machine;  // 0xe0
    u8 pad_0x190[0x3c0 - 0x190];
    bool field_0x3c0;
    UnkVec2_l984928 field_0x3c4;
    f32 field_0x3cc;
    u8 pad_0x3d0[0x3dc - 0x3d0];
    bool out_of_reach;
};
static_assert(__builtin_offsetof(Unk_l984928, out_of_reach) == 0x3dc, "layout");

void fn_7100984928(Unk_l984928* self) {
    UnkLink_l984928* link = reinterpret_cast<UnkLink_l984928*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)));
    UnkAnimationComponent* animation = link->owner->animation;
    switch (fn_7100984d24(reinterpret_cast<UnkNpc_b0248*>(self))) {
    case true:
        self->machine.Request(2);
        self->out_of_reach = false;
        base::reflection::UnkReflTypeIdArg reach_mode;
        reach_mode.id = 0;
        base::reflection::UnkReflTypeIdArg reach_mask;
        reach_mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0x21b0cb7fad9ee1b6, 0xf4061ff25a2163d6, &reach_mode, &g_action_blend_time_default, &g_anim_time_ref_start, &reach_mask);
        break;
    case false:
        self->machine.Request(1);
        self->out_of_reach = true;
        u64 hash = reinterpret_cast<UnkIdHolder_l984928*>(GameManagerIdTable().field_0x1280.data)->hash;
        base::reflection::UnkReflTypeIdArg near_mode;
        near_mode.id = 0;
        base::reflection::UnkReflTypeIdArg near_mask;
        near_mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &near_mode, &g_action_blend_time_default, &g_anim_time_ref_start, &near_mask);
        break;
    }
    self->field_0x3c0 = true;
    self->field_0x3c4.x = 0.0f;
    self->field_0x3c4.y = 0.0f;
    self->field_0x3cc = 0.0f;
}
