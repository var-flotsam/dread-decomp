// CArenaManager::CTunableArenaManager's unit (tools/tu_map.py): reads an arena entry's "AllDead" flag from the
// scenario's blackboard section and, while it is not set, hands the entry on with the item named by the
// second property, or without one. Names and layouts are placeholders.
#include "base/UnkStrIdTable.h"
#include "base/global/CStrId.h"
#include "game/CArenaManager/CTunableArenaManager.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkTUProperty.h"
#include "types.h"

#include <algorithm>

#include "../../../game_s7/UnkIter.h"

using base::global::CStrId;

struct UnkArenaItemName_le14908 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkArenaItemDef_le14908 {
    u8 pad_0x0[0x30];
    UnkArenaItemName_le14908* name;  // 0x30
};

// An intrusively refcounted object.
struct UnkArenaRefObj_le14908 {
    u8 pad_0x0[0x10];
    UnkArenaItemDef_le14908* def;  // 0x10
};

struct UnkArenaRefPtr_le14908 {
    UnkArenaRefObj_le14908* ptr;
};

struct UnkArenaEntryData_le14908 {
    u8 pad_0x0[8];
    UnkArenaRefPtr_le14908* items;  // 0x8
    u32 item_count;                 // 0x10
    u8 pad_0x14[0x2c];
    bool all_dead;  // 0x40
    u8 pad_0x41[0x17];
    UnkStrIdTable table;  // 0x58

    UnkArenaRefPtr_le14908* begin() { return items; }
    UnkArenaRefPtr_le14908* end() { return items + item_count; }
    // The item named `key`, or end().
    UnkArenaRefPtr_le14908* Find(const CStrId& key) {
        return std::find_if(UnkIter<UnkArenaRefPtr_le14908>{begin()}, UnkIter<UnkArenaRefPtr_le14908>{end()},
                            [key](const UnkArenaRefPtr_le14908& e) {
                                return e.ptr->def->name->name.data == key.data;
                            })
            .p;
    }
    // The blackboard value named by `property`.
    UnkStrIdTableValue* Value(const UnkProperty& property) {
        u64 index = 0;
        u32 count = table.count;
        if (count) {
            CStrId* keys = table.keys;
            base::global::StringPoolEntry* key = property.name.data;
            for (; index != count; ++index) {
                if (keys[index].data == key)
                    break;
            }
        }
        return &table.values[index];
    }
};

struct UnkArenaEntry2_b46a3;
struct UnkArenaEntry_ovb0108;
struct UnkArenaItemDef_ovb0108;

void fn_7100e14fc8(UnkArenaEntry_ovb0108* entry, UnkGameManagerSub_0x608* owner, CBlackboard* blackboard);
void fn_7100e15cec(UnkArenaEntry_ovb0108* entry, UnkGameManagerSub_0x608* owner, CBlackboard* blackboard,
                   UnkArenaItemDef_ovb0108* item);

// Reads the string id stored under `value` in the section; false when there is none.
static inline bool ReadId(CBlackboard* blackboard, const CStrId& section, const UnkStrIdTableValue* value, CStrId* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        return fn_710051d464(s, value, out);
    return false;
}

void fn_7100e14908(UnkArenaEntry2_b46a3* entry, void* owner, void* context) {
    UnkArenaEntryData_le14908* self = reinterpret_cast<UnkArenaEntryData_le14908*>(entry);
    UnkGameManagerSub_0x608* scenario = static_cast<UnkGameManagerSub_0x608*>(owner);
    CBlackboard* blackboard = static_cast<CBlackboard*>(context);
    self->all_dead = false;
    {
        CStrId section_id = fn_71011a2fbc(scenario);
        UnkStrIdTableValue* value = self->Value(g_unk_71727c0970);
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section_id))
            fn_710006d11c(s, &value->id, &self->all_dead);
    }
    if (self->all_dead)
        return;

    CStrId id;
    bool found;
    {
        CStrId section_id = fn_71011a2fbc(scenario);
        UnkStrIdTableValue* value = self->Value(g_unk_71727c0948);
        found = ReadId(blackboard, section_id, value, &id);
    }
    if (found) {
        UnkArenaRefPtr_le14908* it = self->Find(id);
        if (it != self->end()) {
            UnkArenaItemDef_le14908* item = it->ptr ? it->ptr->def : nullptr;
            fn_7100e15cec(reinterpret_cast<UnkArenaEntry_ovb0108*>(self), scenario, blackboard,
                          reinterpret_cast<UnkArenaItemDef_ovb0108*>(item));
        }
    } else {
        fn_7100e14fc8(reinterpret_cast<UnkArenaEntry_ovb0108*>(self), scenario, blackboard);
    }
}
