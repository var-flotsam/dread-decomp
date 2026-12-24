#pragma once

// UnkClassEntryContext: one definition for the 2 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkClassEntry.h"
#include "base/core/CBaseObject.h"
#include "base/reflection/CClass.h"
#include "game/UnkTU85.h"
#include "reflected/base/core/CBaseObject.h"
#include "types.h"

struct UnkClassEntryContext {
    const base::reflection::CClass* cls;
    UnkNode* object;
};
