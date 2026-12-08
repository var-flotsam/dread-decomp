// CAccessPointComponent unit: the reflected setter that reads a name from the stream, the first time only. An
// empty name clears +0x91d and marks the component used; a name the dictionary at +0x5a0 knows becomes the
// current one (+0x598). It then refreshes the owner's name and stores the used flag in the scenario's
// blackboard section. Names and layouts are placeholders.
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU56.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkAccessPointOwner_la70b74 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkAccessPointValue_la70b74 {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkAccessPointEntry_la70b74 {
    u8 pad_0x0[0x28];
};

struct UnkAccessPoint_la70b74 {
    u8 pad_0x0[0x18];
    UnkAccessPointOwner_la70b74* owner;  // 0x18
    u8 pad_0x20[0x4b0];
    UnkAccessPointValue_la70b74* values;  // 0x4d0
    u64* keys;  // 0x4d8
    u32 count;  // 0x4e0
    u8 pad_0x4e4[0xac];
    bool used;  // 0x590
    u8 pad_0x591[7];
    CStrId current;  // 0x598
    base::global::CRntDictionary<CStrId, UnkAccessPointEntry_la70b74> entries;  // 0x5a0
    u8 pad_0x5e8[0x335];
    u8 field_0x91d;
    u8 pad_0x91e[0x7a];
    bool loaded;  // 0x998
};
static_assert(__builtin_offsetof(UnkAccessPoint_la70b74, entries) == 0x5a0, "");
static_assert(__builtin_offsetof(UnkAccessPoint_la70b74, field_0x91d) == 0x91d, "");
static_assert(__builtin_offsetof(UnkAccessPoint_la70b74, loaded) == 0x998, "");

void fn_7100a6e05c(UnkAccessPoint_la70b74* self, CStrId name);

// Stores the bool at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionBool(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

bool fn_7100a70b74(char* object, const void* stream) {
    auto* self = reinterpret_cast<UnkAccessPoint_la70b74*>(object);
    char text[128];
    CRntFile_ReadFormat(const_cast<void*>(stream), "s", text);
    CStrId id(text, true);
    if (self->loaded)
        return true;
    self->loaded = true;
    if (id.data == &g_string_pool->empty) {
        self->field_0x91d = 0;
        self->used = true;
        return true;
    }
    if (self->entries.Find(id)) {
        self->current = id;
        self->used = false;
    }
    fn_7100a6e05c(self, self->owner->name);
    UnkGameManager* manager = g_unk_7101d47310;
    if (!manager->field_0x608)
        return true;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_71011a2fbc(manager->field_0x608);
    u64 index = 0;
    u32 count = self->count;
    if (count) {
        u64* keys = self->keys;
        u64 key = (u64)reinterpret_cast<UnkProperty*>(g_unk_7172753148)->name.data;
        for (; index != count; ++index) {
            if (keys[index] == key)
                break;
        }
    }
    UnkAccessPointValue_la70b74* values = self->values;
    SetSectionBool(blackboard, section_id, &values[index].name, &self->used);
    return true;
}
