// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): finds (or appends) the
// record keyed by two string ids and stores two floats in it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkRecord_eb498;
UnkRecord_eb498* fn_7100eeb498(base::global::CRntVector<UnkRecord_eb498>* self);

struct UnkEntry_leeb330 {
    CStrId first;
    CStrId second;
    f32 field_0x10;
    f32 field_0x14;
};

struct UnkEntries_leeb330 {
    UnkEntry_leeb330* data;
    u32 count;
    u32 capacity;

    UnkEntry_leeb330* Find(const CStrId& first, const CStrId& second) {
        UnkEntry_leeb330* it = data;
        for (UnkEntry_leeb330* end = data + count; it != end; ++it) {
            if (it->first == first && it->second == second)
                break;
        }
        return it;
    }
};

struct UnkManager_leeb330 {
    u8 pad_0x0[0x990];
    UnkEntries_leeb330 entries;
};

void fn_7100eeb330(void* manager, CStrId* a, CStrId* b, f32 x, f32 y) {
    UnkManager_leeb330* self = static_cast<UnkManager_leeb330*>(manager);
    UnkEntry_leeb330* it = self->entries.Find(*a, *b);
    if (it == &self->entries.data[self->entries.count])
        it = reinterpret_cast<UnkEntry_leeb330*>(
            fn_7100eeb498(reinterpret_cast<base::global::CRntVector<UnkRecord_eb498>*>(&self->entries)));
    it->first = *a;
    it->second = *b;
    it->field_0x10 = y;
    it->field_0x14 = x;
}
