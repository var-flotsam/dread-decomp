#pragma once

// CComponent: functions of this translation unit that other files call (tools/tu_map.py unit 2684,
// 0x71010c23cc-0x71010c7284). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHandleOwner_71010c4230;
struct UnkMorphBallLauncher_b57;
struct UnkParent;
struct UnkStateObject;
void fn_71010c4148(UnkStateObject* self);  // The component base's constructor.
void fn_71010c424c(UnkParent*);
void fn_71010c4228(UnkParent*);
void fn_71010c4230(UnkHandleOwner_71010c4230* self);
void fn_71010c422c(UnkMorphBallLauncher_b57* self);
char* fn_71010c4234(char*);
