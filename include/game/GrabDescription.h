#pragma once

// GrabDescription (inferred name; no reflection type, RTTI or string names it): what a grab is set up with, 0x88
// bytes. CCharClassGrabComponent keeps a list of them, read from its file (fn_71007906cc) with the kind by name
// ("Default", "Grabber" or "Grabbed"); CGrabComponent holds the one of the grab it is in (+0xf8), copied there by
// fn_710113ab6c; CUsableComponent holds its own (+0x40), which it hands to the player's grab component when the use
// animation is a grab (fn_7100aa0b04, fn_710113d940). fn_7100431cec destroys the three ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "types.h"

// GrabLimits (inferred name): where the other actor has to be for the grab, as fn_710113d4f4 checks it; read from the
// file by fn_7100790cbc.
struct GrabLimits {
    base::math::CVector3D min;  // 0x0: the least offset of the other actor from the owner's grab bone
    base::math::CVector3D max;  // 0xc: the greatest offset
    f32 other_max_drop;         // 0x18: how high above the ground the other actor may be; negative for any height
    f32 owner_max_drop;         // 0x1c: the same for the owner
    u32 other_ground;           // 0x20: bit 1 wants the other actor on the ground, bit 2 off it
    u32 owner_ground;           // 0x24: the same for the owner
};
static_assert(sizeof(GrabLimits) == 0x28, "GrabLimits layout");

struct GrabDescription {
    s32 kind;                            // 0x0: 1 "Default", 2 "Grabber", 3 "Grabbed", 0 for any other name
    base::global::CStrId other_class;    // 0x8: the character class of the other actor it applies to
    base::global::CStrId action;         // 0x10: the action the owner's animation component is sent
    base::global::CStrId other_action;   // 0x18: the action the other actor's is sent; empty for the same one
    bool send_actions;                   // 0x20: whether taking the grab sends the actions (fn_710113c060)
    u32 field_0x24;                      // 0x24: read from the file
    bool field_0x28;                     // 0x28: read from the file
    bool disabled;                       // 0x29: refuses every grab when it is 1 (fn_710113d4f4); read from the file
    bool field_0x2a;                     // 0x2a: fn_710113b8cc reads it when the grab ends
    bool field_0x2b;                     // 0x2b: read from the file; fn_710113c304 reads it
    bool field_0x2c;                     // 0x2c: read from the file; fn_710113c304 reads it
    // 0x30: when the grabbed actor's animation is synchronised with the grabber's (fn_710113dbb4): 0 once it plays
    // the grabber's action, which it is sent; 1 while both play the same one; 2 always.
    s32 sync_mode;
    GrabLimits limits;                   // 0x34: checked for every grab (fn_710113d25c, fn_710113d378)
    GrabLimits start_limits;             // 0x5c: checked as well before the grab starts (fn_710113d25c)
};
static_assert(sizeof(GrabDescription) == 0x88, "GrabDescription layout");
