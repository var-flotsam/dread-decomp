#pragma once

// UnkClassEntryContext: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
