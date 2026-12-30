#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

// The layout of game/SonarCollider.h's SonarCollider, with its destructor in the slot the component's destructors call.
struct UnkElement_7100a0f7b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual ~UnkElement_7100a0f7b4();  // 0x30
    u8 pad_0x8[0x18];
};

// A CDemolitionBlockSonarTargetComponent, as its destructors take it.
struct UnkDemolitionBlockSonarTarget_7100a0f7b4 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkRefObject* field_0x40;
    base::global::CRntVector<UnkElement_7100a0f7b4> field_0x48;
};
