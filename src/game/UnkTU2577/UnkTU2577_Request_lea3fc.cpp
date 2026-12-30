// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eea3fc requests the sub-area
// named by an id: with no change running (+0x110 clear) it is handled at once (fn_7100ee4550), otherwise a
// request (a copy of the id and three flags, the first set) is appended to the ring buffer of 64 at +0x420.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU2577.h"

using base::global::CStrId;

struct UnkPoppedRequest;

void fn_7100eea3fc(void* manager, const CStrId* id, bool a, bool b) {
    UnkSubAreaMgr_b190* self = static_cast<UnkSubAreaMgr_b190*>(manager);
    if (self->field_0x110 == 0) {
        fn_7100ee4550(static_cast<CSubAreaManager*>(manager), reinterpret_cast<const UnkPoppedRequest*>(id), a, b);
        return;
    }
    CStrId key(*id);
    UnkElement_7100eea334* slot = self->field_0x410.write;
    new (&slot->id) CStrId(key);
    slot->flags.field_0x0 = 1;
    slot->flags.field_0x1 = a;
    slot->flags.field_0x2 = b;
    UnkElement_7100eea334* next = self->field_0x410.write + 1;
    self->field_0x410.write = next == &self->field_0x410.storage[64] ? &self->field_0x410.storage[0] : next;
    ++self->field_0x410.count;
}
