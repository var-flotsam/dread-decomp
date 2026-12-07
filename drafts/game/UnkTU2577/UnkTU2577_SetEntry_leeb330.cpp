// CSubAreaManager::CTunableSubAreaManager unit: finds (or appends) the record keyed by two string ids and
// stores two floats in it. Names and layouts are placeholders.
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

    UnkEntry_leeb330* Find(const u64* a, const u64* b) {
        UnkEntry_leeb330* it = data;
        UnkEntry_leeb330* end = data + count;
        u64 keyA = *a;
        u64 keyB = *b;
        for (; it != end; ++it) {
            if (*reinterpret_cast<const u64*>(&it->first) == keyA && *reinterpret_cast<const u64*>(&it->second) == keyB)
                break;
        }
        return it;
    }
};

struct UnkManager_leeb330 {
    u8 pad_0x0[0x990];
    UnkEntries_leeb330 entries;
};

void fn_7100eeb330(UnkManager_leeb330* self, const CStrId* first, const CStrId* second, f32 x, f32 y) {
    UnkEntry_leeb330* it = self->entries.Find(reinterpret_cast<const u64*>(first), reinterpret_cast<const u64*>(second));
    if (it == &self->entries.data[self->entries.count])
        it = reinterpret_cast<UnkEntry_leeb330*>(
            fn_7100eeb498(reinterpret_cast<base::global::CRntVector<UnkRecord_eb498>*>(&self->entries)));
    it->first = *first;
    it->second = *second;
    it->field_0x10 = y;
    it->field_0x14 = x;
}
