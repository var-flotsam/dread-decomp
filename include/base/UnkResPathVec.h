#pragma once

// A list of file-path ids, a base::global::CRntVector of CFilePathStrId (base/global/CRntVector.h): the
// resource registry's records keep one (src/base/UnkResRegistry.cpp), and a sub-area change builds
// them (src/game/CSubAreaManager.cpp). Growing it is out of line (fn_7100018450); its copy
// constructor is inlined where it is used. Inferred names, layouts and comments are unchecked unless marked.

#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkResPathVec : base::global::CRntVector<base::global::CFilePathStrId> {
    explicit UnkResPathVec(u32 flags) : CRntVector(flags) {}
    UnkResPathVec(const UnkResPathVec& other);  // inline in src/base/UnkResRegistry.cpp
};
static_assert(sizeof(UnkResPathVec) == 0x28, "UnkResPathVec layout");

// Grows the list to at least `capacity` ids, moving them (src/base/core/CAsset/fn_7100018450.cpp): the
// vector's reserve, out of line for file-path ids.
void fn_7100018450(base::global::CRntVector<base::global::CFilePathStrId>* vec, u32 capacity);
UnkResPathVec* fn_71000d0958(UnkResPathVec* self, const UnkResPathVec* other);
