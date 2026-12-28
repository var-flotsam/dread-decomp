#pragma once

// UnkBoundValueArray: one definition for the 4 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkAssignedString.h"
#include "base/ErasedValueVector.h"
#include "base/UnkFreedString.h"
#include "base/UnkFreedVectorPair.h"
#include "base/UnkHandleCallbackSet.h"
#include "base/UnkHandleObj.h"
#include "base/CountedRef.h"
#include "base/UnkValueFlag.h"
#include "base/UnkValueString.h"
#include "base/UnkValues2.h"
#include "base/UnkValues2Memberwise.h"
#include "base/UnkValuesCallbacks.h"
#include "base/UnkValuesIdHalf.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkIdPolyRecord.h"
#include "game/UnkPartsRecord.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU365.h"
#include "game/UnkValuePairRef.h"
#include "game/UnkValuesIdArrays.h"
#include "types.h"

struct UnkBoundValueArray {
    u32 value;
    UnkFreedVector<u32>* array;
    UnkValuePairRef<u32, UnkFreedVector<u32>> pair;
};
