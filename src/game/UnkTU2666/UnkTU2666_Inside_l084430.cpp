// Unit 2666 (Lua bindings): looks up the object named by argument "s" and returns a table ("t") mapping
// the name of each entry in its trigger list to the name of the entry's character class ("" when it has
// none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

// A character class as seen here: its name.
struct UnkCharClass_l084430 {
    u8 pad_0x0[0x98];
    CStrId name;  // 0x98
};

struct UnkEntry_l084430 {
    u8 pad_0x0[0x28];
    ReflectedObject* owner;  // 0x28
    CStrId name;             // 0x30
};

struct UnkSlot_l084430 {
    u8 pad_0x0[0x10];
    UnkEntry_l084430* entry;  // 0x10
};

// One element of the list, 0x18 bytes, kept on 4-byte boundaries.
struct __attribute__((packed, aligned(4))) UnkElement_l084430 {
    UnkSlot_l084430* slot;  // 0x0
    u8 pad_0x8[0x10];
};

struct UnkList_l084430 {
    u8 pad_0x0[0x60];
    u32 count;                          // 0x60
    UnkElement_l084430 elements[1];     // 0x64
};
static_assert(__builtin_offsetof(UnkList_l084430, elements) == 0x64, "elements");

// The object with that name.
inline void* FindObject(UnkGameManager* manager, const char* name) {
    u32 flags_value = g_unk_71727bebb8;
    u64 key = StringCrc64(name, strlen(name));
    alignas(8) u32 flags = flags_value;
    return fn_7100deba8c(manager, &key, &flags);
}

// The object as a character class, or null when it is not one.
static inline UnkCharClass_l084430* AsCharClass(ReflectedObject* object) {
    if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71011abbd4()))
        return reinterpret_cast<UnkCharClass_l084430*>(object);
    return nullptr;
}

s32 fn_7101084430(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;

    void* found = FindObject(g_unk_7101d47310, name);
    if (!found)
        return 1;
    auto* list = static_cast<UnkList_l084430*>(fn_7100d7842c(found));
    if (!list)
        return 1;

    PropertyBag bag;
    for (UnkElement_l084430* it = list->elements; it != list->elements + list->count; ++it) {
        if (!it->slot)
            continue;
        UnkEntry_l084430* entry = it->slot->entry;
        if (!entry)
            continue;
        const CStrId* class_name = &g_empty_str_id;
        if (entry->owner && fn_710009d50c(entry->owner->refl_GetDynamicClass(), fn_71011abbd4()))
            class_name = &AsCharClass(entry->owner)->name;
        CStrId key(entry->name);
        fn_710050e4dc(&bag, key, class_name->Text());
    }
    return fn_71010c0b40(L, "t", &bag);
}
