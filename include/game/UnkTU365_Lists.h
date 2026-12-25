#pragma once

// UnkTU365: the node list and tile outline its passes build on the stack, and the passes that fill them.
// Each pass defines its own list types over the node (their destructors differ).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "game/UnkTU109.h"
#include "types.h"

struct UnkCollisionObject;
struct UnkTileOutlineList;

struct UnkNode30_l291390 {
    u8 pad_0x0[0x30];
    UnkNode30_l291390* next;  // 0x30
};

struct UnkPart_l291390 {
    u8 data[0x40];
    UnkPart_l291390() { fn_7100123eb4(reinterpret_cast<UnkTileOutlineList*>(this)); }
    ~UnkPart_l291390() { fn_7100123fb0(reinterpret_cast<UnkTileOutlineList*>(this)); }
};

s32 fn_710028f954(UnkNoArg, UnkCollisionObject* entry, base::UnkVtableList<UnkNode30_l291390>* list,
                  UnkPart_l291390* part, void* extra);
void fn_7100290b20(UnkNoArg, UnkPart_l291390* part, base::UnkVtableList<UnkNode30_l291390>* a,
                   base::UnkVtableList<UnkNode30_l291390>* b, base::UnkVtableList<UnkNode30_l291390>* c,
                   bool flag);
