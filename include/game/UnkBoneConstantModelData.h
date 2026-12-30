#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoneConstantResource.h"
#include "game/UnkBoneConstantSlots.h"
#include "game/UnkSlotRecord252.h"
#include "types.h"

// What the pointer at +0x50 of UnkBoneConstantModel (game/UnkBoneConstantModel.h) points to. UnkInnerBlock_71006935a4
// (game/UnkActorBlock_71006935a4.h), UnkDoorGfx_b0251 (game/UnkDoorGfx_b0251.h), UnkReturnAreaModel_ovb0123
// (game/UnkReturnAreaOwner_ovb0123.h), UnkCutsceneActorState_ovb0062 (game/UnkCutsceneActorState_ovb0062.h),
// UnkModel_ovb0032 (game/UnkModel_ovb0032.h) and UnkModelInstance_l938fcc (game/UnkMultiModel_A5_b67.h) are other
// views.
struct UnkBoneConstantModelData {
    u8 pad_0x0[0x138];
    UnkBoneConstantResource* field_0x138;

    UnkSlotRecord252* Element(u32 index) const {
        return reinterpret_cast<UnkSlotRecord252*>(field_0x138->slots->nodes[index]);
    }
};
