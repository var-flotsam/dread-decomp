// Unit 2566 (CMinimapManager::CTunableMinimapManager): the address of the keyed entry that stands for a type id
// (some ids stand in for others, a few have none); null when there is none. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkTU2564.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71727c80f8;
extern CStrId g_unk_71727c8100;
extern CStrId g_unk_71727c81e0;

struct UnkTypeEntry_lea1b94 {
    u8 bytes[0xc8];
};

// Entries with a string-id key array alongside.
struct UnkTypeEntries_lea1b94 {
    UnkTypeEntry_lea1b94* values;
    CStrId* keys;
    u32 count;

    UnkTypeEntry_lea1b94* End() { return &values[count]; }
    UnkTypeEntry_lea1b94* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return End();
    }
    UnkTypeEntry_lea1b94* FindOrNull(const CStrId& key) {
        UnkTypeEntry_lea1b94* v = Find(key);
        return v == End() ? nullptr : v;
    }
};

struct UnkTypeData_lea1b94 {
    u8 pad_0x0[0xa8];
    UnkTypeEntries_lea1b94 entries;  // 0xa8
};

struct UnkTypeOwner_lea1b94 {
    u8 pad_0x0[0x60];
    UnkTypeData_lea1b94* data;  // 0x60
};

u64 fn_7100ea1b94(void* self, const void* a) {
    UnkTypeOwner_lea1b94* owner = static_cast<UnkTypeOwner_lea1b94*>(self);
    const CStrId& type = *static_cast<const CStrId*>(a);
    if (type.data == &g_string_pool->empty || type.data == g_unk_71727c8198.data ||
        type.data == g_unk_71727c81a8.data)
        return 0;
    if (type.data == g_unk_71727c81c0.data)
        return reinterpret_cast<u64>(owner->data->entries.FindOrNull(g_unk_71727c80f8));
    else if (type.data == g_unk_71727c81d0.data)
        return reinterpret_cast<u64>(owner->data->entries.FindOrNull(g_unk_71727c8100));
    else if (type.data == g_unk_71727c81b0.data)
        return reinterpret_cast<u64>(owner->data->entries.FindOrNull(g_unk_71727c80f8));
    else if (type.data == g_unk_71727c81e0.data)
        return 0;
    else
        return reinterpret_cast<u64>(owner->data->entries.FindOrNull(g_unk_71727c8108));
}
