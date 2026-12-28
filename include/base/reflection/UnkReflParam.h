#pragma once

// A reflected function's parameter list, returned in memory by fn_710009b050: each parameter's name and type.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CType.h"
#include "types.h"

struct UnkEnumType;
struct UnkReflParam {
    base::global::CStrId name;
    const base::reflection::CType* type;
};
struct UnkEnumNames : base::global::CRntVector<UnkReflParam> {
    UnkEnumNames(const UnkEnumNames& other);
};
UnkEnumNames fn_710009b050(const UnkEnumType* type);
