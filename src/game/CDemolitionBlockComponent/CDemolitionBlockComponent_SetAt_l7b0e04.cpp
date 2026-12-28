// CDemolitionBlockComponent's unit: the callback set (vtable g_unk_7101a33fa0) at an index of an array of
// them, growing the array up to it when the index is past the end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCentralUnitAIComponent.h"
#include "game/CDemolitionBlockComponent.h"
#include "game/UnkCallbackSetGrow.h"
#include "game/UnkLink_71007b0e04.h"
#include "types.h"

UnkAccessLink_la6e354* fn_71007b0e04(UnkLinkList_71007b0e04* list, u32 index) {
    auto* sets = reinterpret_cast<base::global::CRntVector<UnkGrownSet<g_unk_7101a33fa0>>*>(list);
    return reinterpret_cast<UnkAccessLink_la6e354*>(SetAt<fn_71007b1928>(sets, index));
}
