// CSpawnGroupComponent's unit: the holder (a callback set, vtable g_unk_7101cb2880) at an index of an array
// of them, growing the array up to it when the index is past the end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSpawnGroupComponent.h"
#include "game/UnkCallbackSetGrow.h"
#include "game/UnkSpawnHolder.h"
#include "game/UnkTU2704.h"
#include "types.h"

UnkSpawnHolder* fn_710111a968(base::global::CRntVector<UnkSpawnHolder>* self, u32 index) {
    auto* holders = reinterpret_cast<base::global::CRntVector<UnkGrownSet<g_unk_7101cb2880>>*>(self);
    return reinterpret_cast<UnkSpawnHolder*>(SetAt<fn_710111fd80>(holders, index));
}
