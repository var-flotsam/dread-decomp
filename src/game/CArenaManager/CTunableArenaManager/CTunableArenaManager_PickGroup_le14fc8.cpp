// CArenaManager::CTunableArenaManager's unit (tools/tu_map.py): picks an arena entry's next spawn group (the one the
// entry starts with, one that is not the current one, or, by a tunable chance, the one remembered in the scenario's
// blackboard section), flips the entry's flag there, remembers the group that was next, and hands the entry on with
// the new group.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <stdlib.h>

#include "base/UnkStrIdTable.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CArenaManager/CTunableArenaManager.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkTag_7100e169a4;
template <class Tag>
struct UnkSlotArray;
void fn_7100e169a4(UnkSlotArray<UnkTag_7100e169a4>* self, u32 capacity);

struct UnkArenaGroupName_le14fc8 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkArenaGroup_le14fc8 {
    u8 pad_0x0[0x30];
    UnkArenaGroupName_le14fc8* name;  // 0x30
};

// The counted handle through which an entry holds a group.
struct UnkArenaHandle_le14fc8 {
    u8 pad_0x0[0x10];
    UnkArenaGroup_le14fc8* group;  // 0x10
};

struct UnkArenaHandlePtr_le14fc8 {
    UnkArenaHandle_le14fc8* ptr;

    UnkArenaHandlePtr_le14fc8() : ptr(nullptr) {}
    UnkArenaGroup_le14fc8* Group() const { return ptr ? ptr->group : nullptr; }
};

// The entry's groups (a base::global::CRntVector whose growth is out of line).
struct UnkArenaHandles_le14fc8 {
    UnkArenaHandlePtr_le14fc8* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    bool IsEmpty() const { return count == 0; }
    const UnkArenaHandlePtr_le14fc8* begin() const { return data; }
    const UnkArenaHandlePtr_le14fc8* end() const { return data + count; }

    void Reserve(u32 n) { fn_7100e169a4(reinterpret_cast<UnkSlotArray<UnkTag_7100e169a4>*>(this), n); }
    // The handle at `index`; an index past the end first grows the array to hold it.
    UnkArenaHandlePtr_le14fc8& GrowAt(u32 index) {
        if (grow_on_access && count <= index) {
            u32 grown = capacity;
            if (grown <= index && step != 0)
                grown = (index / step + 1) * step;
            Reserve(grown);
            const u32 n = index + 1;
            Reserve(n);
            for (u32 i = count; i < n; ++i)
                new (&data[i]) UnkArenaHandlePtr_le14fc8();
            count = n;
        }
        return data[index];
    }
};

struct UnkArenaEntryData_le14fc8 {
    u8 pad_0x0[8];
    UnkArenaHandles_le14fc8 groups;     // 0x8
    CStrId first;                       // 0x30
    UnkArenaHandlePtr_le14fc8 current;  // 0x38
    u8 pad_0x40[0x18];
    UnkStrIdTable table;  // 0x58

    // The index of the group of that name; the last one's when none has it, -1 without groups.
    s32 IndexOf(const CStrId& name) const {
        s32 index = -1;
        for (const UnkArenaHandlePtr_le14fc8& handle : groups) {
            ++index;
            if (handle.ptr->group->name->name.data == name.data)
                break;
        }
        return index;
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

struct UnkArenaTunable_le14fc8 {
    u8 pad_0x0[0x24];
    f32 repeat_chance;  // 0x24
};

// A random number below `n`, 0 when there is none.
static inline u32 RandomBelow(u32 n) {
    return n ? (rand() & 0x7fff) % n : 0;
}

static inline f32 Random01() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

// Reads the string id stored under `value` in the section; false when there is none.
static inline bool ReadId(CBlackboard* blackboard, const CStrId& section, const UnkStrIdTableValue* value, CStrId* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        return fn_710051d464(s, value, out);
    return false;
}

// Stores `data` under `value` in the section, unless the blackboard is locked.
template <class T>
static inline void Store(CBlackboard* blackboard, const CStrId& section, UnkStrIdTableValue* value, const T& data) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = const_cast<T*>(&data);
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(value), &v);
        }
    }
}

// NON_MATCHING(minor): the current group's pointer is in another register.
void fn_7100e14fc8(UnkArenaEntry_ovb0108* entry, UnkGameManagerSub_0x608* owner, CBlackboard* blackboard) {
    UnkArenaEntryData_le14fc8* self = reinterpret_cast<UnkArenaEntryData_le14fc8*>(entry);
    s32 current = -1;
    if (const UnkArenaGroup_le14fc8* group = self->current.Group())
        current = self->IndexOf(group->name->name);

    s32 next;
    if (current >= 0) {
        if (self->groups.count >= 3) {
            CStrId previous;
            bool found;
            {
                CStrId section_id = fn_71011a2fbc(owner);
                UnkStrIdTableValue* value = self->Value(g_unk_71727c0920);
                found = ReadId(blackboard, section_id, value, &previous);
            }
            if (found) {
                next = self->IndexOf(previous);
                const f32 chance = Random01();
                if (!(reinterpret_cast<const UnkArenaTunable_le14fc8&>(g_tunable_arena_manager).repeat_chance >
                      chance)) {
                    // One that is neither the current group nor the remembered one.
                    const u32 last = next;
                    u32 skip = RandomBelow(self->groups.count - 2);
                    next = 0;
                    for (u32 i = 0; i < self->groups.count; ++i) {
                        if (i != last && i != (u32)current) {
                            if (skip == 0) {
                                next = i;
                                break;
                            }
                            --skip;
                        }
                    }
                }
            } else {
                next = (RandomBelow(self->groups.count - 1) + current + 1) % self->groups.count;
            }
        } else {
            next = 1 - current;
        }
    } else if (self->first.data != &g_string_pool->empty) {
        next = self->groups.IsEmpty() ? -1 : self->IndexOf(self->first);
    } else {
        next = RandomBelow(self->groups.count);
    }

    UnkArenaGroup_le14fc8* group = self->groups.GrowAt(next).Group();
    bool flag;
    {
        CStrId section_id = fn_71011a2fbc(owner);
        flag = fn_71010474f4(blackboard, section_id, self->Value(g_unk_71727c0998)->id);
    }
    if (flag) {
        CStrId section_id = fn_71011a2fbc(owner);
        Store(blackboard, section_id, self->Value(g_unk_71727c0998), true);
    } else {
        CStrId section_id = fn_71011a2fbc(owner);
        Store(blackboard, section_id, self->Value(g_unk_71727c0998), false);
    }

    CStrId name;
    bool found;
    {
        CStrId section_id = fn_71011a2fbc(owner);
        UnkStrIdTableValue* value = self->Value(g_unk_71727c0948);
        found = ReadId(blackboard, section_id, value, &name);
    }
    if (found) {
        CStrId section_id = fn_71011a2fbc(owner);
        Store(blackboard, section_id, self->Value(g_unk_71727c0920), name);
    }
    fn_7100e15cec(entry, owner, blackboard, reinterpret_cast<UnkArenaItemDef_ovb0108*>(group));
}
