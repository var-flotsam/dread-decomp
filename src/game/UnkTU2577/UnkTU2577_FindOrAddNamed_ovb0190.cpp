// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eeebb0: finds the object of the array at +0x830 (owned, 0x38 bytes, id at +8) with the given id, else builds one (fn_7100fb4b4c), names it and appends it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkNamedObjectPtr_b190.h"
#include "game/UnkNamedObject_b190.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;

void fn_7100fb4b4c(UnkNamedObject_b190* self);

UnkNamedObject_b190* fn_7100eeebb0(UnkSubAreaMgr_b190* self, const CStrId* id) {
    for (u32 i = 0; i < self->vSubareaSetups.count; ++i) {
        UnkNamedObject_b190* o = fn_7100eee97c(&self->vSubareaSetups, i)->ptr;
        if (o->name.data == id->data)
            return o;
    }
    UnkNamedObject_b190* o = static_cast<UnkNamedObject_b190*>(AllocateObject(0x38, 0x53));
    fn_7100fb4b4c(o);
    if (!o)
        return o;
    o->name = *id;
    self->vSubareaSetups.EmplaceBack(UnkNamedObjectPtr_b190(o));
    return o;
}
