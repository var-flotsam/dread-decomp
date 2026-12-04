// CRodotukSuckAttack's unit: its copy of the removal of a counted weak reference from a list
// (game/UnkRefList_l59cecc.h; unit 852's is fn_710059cecc). Names and layouts are placeholders.
#include "game/UnkRefList_l59cecc.h"
#include "types.h"

void fn_710066c638(UnkRefList_l59cecc* list, const UnkRefPtr& ref) {
    list->Remove(ref);
}
