#pragma once

// UnkIdValues: one definition for the 3 sources that each wrote it out. Name and layout are placeholders.
#include <new>
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkClearedArray.h"
#include "game/UnkIdPairCopy.h"
#include "game/UnkRecord118.h"
#include "game/UnkReleasedStrId.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU2566.h"
#include "game/UnkUnionRefObject.h"
#include "game/UnkUnionRefPtr.h"
#include "types.h"

struct UnkIdValues {
    UnkReleasedStrId id;
    u32 field_0x8;
    u32 field_0xc;

    UnkIdValues(UnkIdValues&& other)
        : id(static_cast<UnkReleasedStrId&&>(other.id)), field_0x8(other.field_0x8), field_0xc(other.field_0xc) {}
};
