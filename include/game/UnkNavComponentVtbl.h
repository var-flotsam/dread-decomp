#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNavQuery;
struct UnkNavComponent;
struct UnkNavMeshHits;
struct UnkNavPathCandidate;

struct UnkNavComponentVtbl {
    u8 pad_0x0[0x548];
    void (*vf_0x548)(UnkNavComponent* self, u16 cell, UnkNavQuery* query, UnkNavMeshHits* hits);
    void (*vf_0x550)(UnkNavComponent* self, u16 cell, UnkNavQuery* query, UnkNavMeshHits* hits);
    u8 pad_0x558[0x10];
    // The side filter a navigation query asks (the query's filter callback, UnkNavSideFilter).
    bool (*vf_0x568)(UnkNavComponent* self, u16 cell, u8 side, void* a3, void* a4, u64 a5, u32 a6, u32 a7);
    u8 pad_0x570[0x8];
    // Whether a path candidate may use the cell (fn_710110fbb4, fn_71005576e4).
    bool (*vf_0x578)(UnkNavComponent* self, UnkNavPathCandidate* candidate, u16 cell);
};
