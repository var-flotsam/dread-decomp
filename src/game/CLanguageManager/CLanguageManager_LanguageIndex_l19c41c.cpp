// The language singleton's unit (tools/tu_map.py, unit 2733): the game's language index for the
// system's desired language code, or 0x7fffffff for a code it does not know (fn_710119c41c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/oe.h>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/timeline/CEvent.h"
#include "types.h"

using base::global::CRntSmallDictionary;

// The key of a language code: its string's hash.
struct LanguageKey_l19c41c {
    u64 hash;

    explicit LanguageKey_l19c41c(const nn::settings::LanguageCode& code) { fn_710006663c(&hash, reinterpret_cast<const char*>(&code)); }
    bool operator==(const LanguageKey_l19c41c& other) const { return hash == other.hash; }
};

using LanguageTable_l19c41c = CRntSmallDictionary<LanguageKey_l19c41c, s32>;

static inline void CopyKeys_l19c41c(LanguageKey_l19c41c* to, const LanguageKey_l19c41c* from, u32 count) {
    for (u32 i = 0; i < count; ++i)
        to[i] = from[i];
}

// Appends an entry, growing both arrays by the table's step when they are full.
static inline void Add_l19c41c(LanguageTable_l19c41c& table, const LanguageKey_l19c41c& key, const s32& value) {
    if (table.count == table.capacity) {
        u32 new_capacity = table.capacity + table.step;
        if (table.count < new_capacity) {
            s32* values = static_cast<s32*>(
                table.allocator->Allocate((u64)new_capacity * sizeof(s32), 8, table.flags));
            LanguageKey_l19c41c* keys = static_cast<LanguageKey_l19c41c*>(
                table.allocator->Allocate((u64)new_capacity * sizeof(LanguageKey_l19c41c), 8, table.flags));
            if (table.values) {
                __builtin_memcpy(values, table.values, (u64)table.count * sizeof(s32));
                table.allocator->Free(table.values);
            }
            if (table.keys) {
                CopyKeys_l19c41c(keys, table.keys, table.count);
                table.allocator->Free(table.keys);
            }
            table.values = values;
            table.keys = keys;
            table.capacity = new_capacity;
        }
    }
    table.keys[table.count] = key;
    table.values[table.count] = value;
    ++table.count;
}

static inline bool Contains_l19c41c(const LanguageTable_l19c41c& table, const LanguageKey_l19c41c& key) {
    return table.Find(key) != table.End();
}

// CLEANUP(steering): barrier: keeps the second search's first test apart from the first search's
s32 fn_710119c41c() {
    LanguageTable_l19c41c table(0xe);
    Add_l19c41c(table, LanguageKey_l19c41c({"en-GB"}), 7);
    Add_l19c41c(table, LanguageKey_l19c41c({"es"}), 2);
    Add_l19c41c(table, LanguageKey_l19c41c({"fr"}), 3);
    Add_l19c41c(table, LanguageKey_l19c41c({"de"}), 4);
    Add_l19c41c(table, LanguageKey_l19c41c({"nl"}), 5);
    Add_l19c41c(table, LanguageKey_l19c41c({"it"}), 6);
    Add_l19c41c(table, LanguageKey_l19c41c({"en-US"}), 7);
    Add_l19c41c(table, LanguageKey_l19c41c({"es-419"}), 8);
    Add_l19c41c(table, LanguageKey_l19c41c({"fr-CA"}), 9);
    Add_l19c41c(table, LanguageKey_l19c41c({"ja"}), 10);
    Add_l19c41c(table, LanguageKey_l19c41c({"ko"}), 11);
    Add_l19c41c(table, LanguageKey_l19c41c({"zh-Hant"}), 12);
    Add_l19c41c(table, LanguageKey_l19c41c({"zh-Hans"}), 13);
    Add_l19c41c(table, LanguageKey_l19c41c({"ru"}), 14);

    const nn::settings::LanguageCode code = nn::oe::GetDesiredLanguage();
    const LanguageKey_l19c41c key(code);
    s32 language = 0x7fffffff;
    if (Contains_l19c41c(table, key)) {
        LanguageKey_l19c41c again = key;
        // Barrier: the second search compares the first key anew.
        asm("" : "+r"(again.hash));
        language = *table.Find(again);
    }

    if (table.keys)
        table.allocator->Free(table.keys);
    table.keys = nullptr;
    if (table.values)
        table.allocator->Free(table.values);
    table.values = nullptr;
    return language;
}
