// CSpawnPointComponent's unit: looks a string property up by key in a property bag and reads it into a string id.
// Names and layouts are placeholders.
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CStrId;

void fn_710007ca94(CRntFile* file, char* buf);

struct UnkPropKey {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkPropKeyRef {
    UnkPropKey* target;
};

bool fn_710112bce8(PropertyBag* bag, UnkPropKeyRef* ref, CStrId* out) {
    PropertyRecord* end = bag->records.data + bag->records.count;
    PropertyRecord* it = bag->records.data;
    u64 key = ref->target->key;
    if (bag->records.count != 0 && it->key != key) {
        for (;;) {
            if (++it == end)
                return false;
            if (it->key == key)
                break;
        }
    }
    if (it == end || it->kind != 's')
        return false;
    CRntFile_Seek(&bag->stream, it->position, 0);
    char buf[0x100];
    fn_710007ca94(&bag->stream, buf);
    CStrId id(buf, true);
    out->ReleaseAndTake(id);
    return true;
}
