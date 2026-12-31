// Unit 253: picks the vector at +0x128 from the first entry of the owner's list whose name
// contains neither "CH_" nor "DC_", or from the owner's own defaults when the global flag is clear or
// no entry qualifies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/math/Vector3.h"
#include "game/UnkGlobal_710b372a98.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

// The global object as this function reads it: one more flag than game/UnkGlobal_710b372a98.h shows.
struct UnkGlobalView_l1c12a8 {
    u8 pad_0x0[0x3183660];
    bool field_0x3183660;
};

struct UnkEntry_l1c12a8 {
    u8 pad_0x0[0x24];
    f32 field_0x24;
    u8 pad_0x28[0xc];
    f32 field_0x34;
    u8 pad_0x38[0xc];
    f32 field_0x44;
    u8 pad_0x48[0x20];
    CStrId name;
    u8 pad_0x70[0x28];
};
static_assert(sizeof(UnkEntry_l1c12a8) == 0x98, "entry size");

struct UnkEntryList_l1c12a8 {
    u8 pad_0x0[8];
    UnkEntry_l1c12a8* entries;
    u8 pad_0x10[8];
    u32 count;
};

struct UnkInfo_l1c12a8 {
    u8 pad_0x0[0x80];
    UnkEntryList_l1c12a8* list;
};

struct UnkOwner_l1c12a8 {
    u8 pad_0x0[0x38];
    Vector3 field_0x38;
    u8 pad_0x44[0x34];
    UnkInfo_l1c12a8* info;
    u8 pad_0x80[0xa8];
    Vector3 field_0x128;
};
static_assert(__builtin_offsetof(UnkOwner_l1c12a8, field_0x128) == 0x128, "layout");

struct UnkSlotsOwner_ovb0176;

// Whether the id's text contains `str`; reading the text counts a use.
static inline bool NameContains(const CStrId& id, const char* str) {
    ++id.data->reads;
    return id.data != &g_string_pool->empty && CRntString_Contains(&id.data->string, str);
}

// The first entry whose name contains neither "CH_" nor "DC_", or null.
inline UnkEntry_l1c12a8* FindEntry(UnkEntryList_l1c12a8* list) {
    UnkEntry_l1c12a8* found = nullptr;
    u32 count = list->count;
    for (u32 i = 0; i < count && !found; ++i) {
        UnkEntry_l1c12a8* entry = &list->entries[i];
        if (!NameContains(entry->name, "CH_") && !NameContains(entry->name, "DC_"))
            found = entry;
    }
    return found;
}

void fn_71001c12a8(UnkSlotsOwner_ovb0176* self) {
    UnkOwner_l1c12a8* owner = reinterpret_cast<UnkOwner_l1c12a8*>(self);
    UnkEntry_l1c12a8* found = nullptr;
    if (reinterpret_cast<UnkGlobalView_l1c12a8*>(g_unk_710b372a98)->field_0x3183660) {
        UnkEntryList_l1c12a8* list = owner->info->list;
        if (list)
            found = FindEntry(list);
    }
    if (found)
        owner->field_0x128 = Vector3(found->field_0x24, found->field_0x34, found->field_0x44);
    else
        owner->field_0x128 = owner->field_0x38;
}
