// The move constructor (base::refl_IterValueMove) of the pair a string-id-keyed CRntSmallDictionary's iterator yields:
// CRntSmallDictionary<CStrId, CGameBlackboard::TPropDeltaValues>'s (fn_7100aed4ec) and
// CRntSmallDictionary<CStrId, CMinimapData::TColliderGeoDatasMap>'s (fn_7100e574c8, the same code). The dictionary's
// arrays are only taken over, so its value type does not show: u64 stands in for both.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

using UnkDictionary = base::global::CRntSmallDictionary<base::global::CStrId, u64>;

void fn_7100aed4ec(void* self, const void* other) { base::refl_IterValueMove<UnkDictionary, UnkMovedStrId>(self, other); }
void fn_7100e574c8(void* self, const void* other) { base::refl_IterValueMove<UnkDictionary, UnkMovedStrId>(self, other); }
