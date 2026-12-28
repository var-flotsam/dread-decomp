#pragma once

// UnkTU365: the pairs of outline edges that fn_71002a3088 finds between the corners of one outline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game/UnkTU365_Corners.h"
#include "game/UnkTileOutline.h"
#include "types.h"

// One edge of an outline.
struct UnkEdgeRef_l2a3088 {
    UnkTileOutline* outline;  // 0x0
    u32 index;                // 0x8
};

// Two edges whose corners the test accepted.
struct UnkEdgePair_l2a3088 {
    UnkTileOutline* outline_a;  // 0x0
    u32 index_a;                // 0x8
    UnkTileOutline* outline_b;  // 0x10
    u32 index_b;                // 0x18
    f32 field_0x1c;
    f32 field_0x20;
    f32 field_0x24;
    f32 field_0x28;
    UnkEdgePair_l2a3088* next;  // 0x30
};
static_assert(sizeof(UnkEdgePair_l2a3088) == 0x38, "UnkEdgePair_l2a3088 layout");

using UnkEdgePairs_l2a3088 = base::UnkVtableList<UnkEdgePair_l2a3088>;

// A polygon collection shape: its outlines.
struct UnkShape_l2a3088 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();
    u8 pad_0x8[0xa0];
    UnkTileOutline* outlines;  // 0xa8
    u32 outline_count;         // 0xb0
};
static_assert(__builtin_offsetof(UnkShape_l2a3088, outlines) == 0xa8, "UnkShape_l2a3088 layout");

struct UnkOwner_l2a3088 {
    u8 pad_0x0[0x158];
    UnkShape_l2a3088* shape;  // 0x158
};

// Whether two corners see each other past `shape`.
bool fn_71002a33e4(void* self, const UnkCorner_l297468* a, const UnkCorner_l297468* b, UnkShape_l2a3088* shape,
                   bool flag, UnkEdgePairs_l2a3088* pairs);

// Adds the pair of two edges.
static inline void AddPair_l2a3088(UnkEdgePairs_l2a3088* pairs, UnkEdgeRef_l2a3088 a, UnkEdgeRef_l2a3088 b) {
    auto* pair = static_cast<UnkEdgePair_l2a3088*>(
        pairs->allocator->Allocate(sizeof(UnkEdgePair_l2a3088), 8, pairs->flags));
    if (!pair)
        return;
    pair->outline_a = a.outline;
    pair->index_a = a.index;
    pair->outline_b = b.outline;
    pair->index_b = b.index;
    pair->field_0x1c = 0.0f;
    pair->field_0x20 = 0.0f;
    pair->field_0x24 = 0.0f;
    pair->field_0x28 = 0.0f;
    pair->next = nullptr;
    pairs->PushBack(pair);
}

// Adds to `out` every pair of edges of `outline` whose corners see each other past the shape of `owner`.
void fn_71002a3088(void* self, UnkTileOutline* outline, UnkOwner_l2a3088* owner, UnkEdgePairs_l2a3088* out);
