#pragma once

// behaviortree::CHyperDashAttackAction's node as its start (0x71004496a8) and its dash start (0x7100449bdc) read
// it (tools/tu_map.py unit 662). Only the members those two use; names and layout are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkHyperDashAttackAction_l4496a8 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18, the owner
    u8 pad_0x20[0x10];
    base::global::CRntString name;  // 0x30, the attack's name
    base::global::CStrId name_property;  // 0x60, the property the name is read from, when set
    u8 pad_0x68;
    bool started;  // 0x69
    u8 pad_0x6a[6];
    bool field_0x70;  // whether the dash target was taken (fn_7100449944)
};
static_assert(__builtin_offsetof(UnkHyperDashAttackAction_l4496a8, actor) == 0x18, "layout");
static_assert(__builtin_offsetof(UnkHyperDashAttackAction_l4496a8, name) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkHyperDashAttackAction_l4496a8, name_property) == 0x60, "layout");
static_assert(__builtin_offsetof(UnkHyperDashAttackAction_l4496a8, field_0x70) == 0x70, "layout");
