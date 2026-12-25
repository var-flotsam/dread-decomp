#pragma once

// CRobotAIComponent as its own functions and its subclasses' read it (tools/tu_map.py unit 982): the owner at
// +0x30 and, at +0x146c8, the object that names the id its reset sets on the owner's timeline (vf_0xd8).
// The Autool's AI component (CAutoolAIComponent) derives from it. A placeholder layout: only the members the
// hand-written files touch are spelled out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkActor;
struct UnkRobotIdSource;

struct UnkRobotAIComponent {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkRobotIdSource* id_source;  // 0x146c8
};
static_assert(__builtin_offsetof(UnkRobotAIComponent, owner) == 0x30, "UnkRobotAIComponent layout");
static_assert(__builtin_offsetof(UnkRobotAIComponent, id_source) == 0x146c8, "UnkRobotAIComponent layout");
