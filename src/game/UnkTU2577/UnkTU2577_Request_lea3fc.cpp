// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eea3fc requests the sub-area
// named by an id: with no change running (+0x110 clear) it is handled at once (fn_7100ee4550), otherwise a
// request (a copy of the id and three flags, the first set) is appended to the ring buffer of 64 at +0x420.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkObject_7100eea334.h"
#include "game/UnkTU2577.h"

using base::global::CStrId;

struct UnkPoppedRequest;

void fn_7100eea3fc(void* manager, const CStrId* id, bool a, bool b) {
    UnkObject_7100eea334* self = static_cast<UnkObject_7100eea334*>(manager);
    if (self->field_0x110 == 0) {
        fn_7100ee4550(static_cast<CSubAreaManager*>(manager), reinterpret_cast<const UnkPoppedRequest*>(id), a, b);
        return;
    }
    CStrId key(*id);
    UnkElement_7100eea334* slot = self->write;
    new (&slot->id) CStrId(key);
    slot->field_0x8 = 1;
    slot->field_0x9 = a;
    slot->field_0xa = b;
    UnkElement_7100eea334* next = self->write + 1;
    self->write = next == &self->storage[64] ? &self->storage[0] : next;
    ++self->count;
}
