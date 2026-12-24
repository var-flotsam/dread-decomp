#pragma once

// UnkTU212: functions of this translation unit that other files call (tools/tu_map.py unit 212,
// 0x7100194a9c-0x710019545c). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkNamedNode;
struct UnkObject_710019506c;
void fn_710019506c(UnkObject_710019506c* self);
// The child at `index`.
UnkNamedNode* fn_7100195304(UnkNamedNode* node, u32 index);
// The first node at or under `node` with a payload (or null).
UnkNamedNode* FindFirstDescendantWithPayload(UnkNamedNode* node);
