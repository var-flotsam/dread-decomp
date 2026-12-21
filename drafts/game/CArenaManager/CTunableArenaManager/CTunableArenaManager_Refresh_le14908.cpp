// CArenaManager::CTunableArenaManager's unit (tools/tu_map.py): reads an arena entry's "AllDead" flag from the
// scenario's blackboard section; while it is not set, looks up the item named by the second property and
// hands the entry on with that item, or without one. Names and layouts are placeholders.
#include "base/UnkStrIdTable.h"
#include "base/global/CStrId.h"
#include "game/CArenaManager/CTunableArenaManager.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

// An empty string id, built in place (CStrId has no default constructor; the original's is inline).
struct UnkEmptyStrId_le14908 {
    alignas(8) u8 storage[sizeof(CStrId)];

    UnkEmptyStrId_le14908() {
        Id().data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        Id().data = &g_string_pool->empty;
    }
    ~UnkEmptyStrId_le14908() { Id().~CStrId(); }
    CStrId& Id() { return *reinterpret_cast<CStrId*>(storage); }
};

struct UnkArenaItemName_le14908 {
    u8 pad_0x0[0x30];
    CStrId field_0x30;  // 0x30
};

struct UnkArenaItemDef_le14908 {
    u8 pad_0x0[0x30];
    UnkArenaItemName_le14908* field_0x30;  // 0x30
};

// An intrusively refcounted object (count at +0x8), released through the virtual at +0x10.
struct UnkArenaRef_le14908 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();

    s32 field_0x8;                           // 0x8
    UnkArenaItemDef_le14908* field_0x10;  // 0x10
};

struct UnkArenaRefPtr_le14908 {
    UnkArenaRef_le14908* ptr;
};

struct UnkArenaEntry_le14908 {
    u8 pad_0x0[8];
    UnkArenaRefPtr_le14908* items;  // 0x8
    u32 item_count;                 // 0x10
    u8 pad_0x14[0x2c];
    bool all_dead;  // 0x40
    u8 pad_0x41[0x17];
    UnkStrIdTable table;  // 0x58

    UnkArenaRefPtr_le14908* end() { return items + item_count; }
    UnkArenaRefPtr_le14908* Find(const CStrId& key) {
        UnkArenaRefPtr_le14908* it = items;
        UnkArenaRefPtr_le14908* last = end();
        for (; it != last; ++it) {
            if (it->ptr->field_0x10->field_0x30->field_0x30.data == key.data)
                break;
        }
        return it;
    }
};

static inline u64 IndexOf(const UnkStrIdTable& table, const UnkPropertyName& key) {
    u32 count = table.count;
    for (u64 i = 0; i != count; ++i) {
        if (table.keys[i].data == key.data)
            return i;
    }
    return count;
}

void fn_7100e14fc8(UnkArenaEntry_le14908* entry, UnkGameManagerSub_0x608* owner, CBlackboard* blackboard);
void fn_7100e15cec(UnkArenaEntry_le14908* entry, UnkGameManagerSub_0x608* owner, CBlackboard* blackboard,
                   UnkArenaItemDef_le14908* item);

void fn_7100e14908(UnkArenaEntry_le14908* self, UnkGameManagerSub_0x608* owner, CBlackboard* blackboard) {
    self->all_dead = false;
    {
        CStrId section_id = fn_71011a2fbc(owner);
        u64 index = IndexOf(self->table, g_unk_71727c0970.name);
        UnkStrIdTableValue* value = &self->table.values[index];
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section_id))
            fn_710006d11c(s, &value->id, &self->all_dead);
    }
    if (self->all_dead)
        return;

    UnkEmptyStrId_le14908 empty;
    CStrId& id = empty.Id();
    bool found = false;
    {
        CStrId section_id = fn_71011a2fbc(owner);
        u64 index = IndexOf(self->table, g_unk_71727c0948.name);
        UnkStrIdTableValue* value = &self->table.values[index];
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section_id))
            found = fn_710051d464(s, value, &id);
    }
    if (!found) {
        fn_7100e14fc8(self, owner, blackboard);
    } else {
        UnkArenaRefPtr_le14908* it;
        {
            CStrId key = id;
            it = self->Find(key);
        }
        if (it != self->end()) {
            UnkArenaItemDef_le14908* item = it->ptr ? it->ptr->field_0x10 : nullptr;
            fn_7100e15cec(self, owner, blackboard, item);
        }
    }
}
