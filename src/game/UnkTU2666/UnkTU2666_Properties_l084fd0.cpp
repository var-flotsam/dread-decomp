// Unit 2666 (Lua bindings): looks up the object named by argument "s" and returns a table ("t") mapping
// each of its entries' names to the name of the entry's character class ("" when it has none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDrop.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

// A character class as seen here: its name.
struct UnkCharClass_l084fd0 {
    u8 pad_0x0[0x98];
    CStrId name;  // 0x98
};

struct UnkEntry_l084fd0 {
    u8 pad_0x0[0x28];
    ReflectedObject* owner;  // 0x28
    CStrId name;             // 0x30
};

struct UnkSlot_l084fd0 {
    u8 pad_0x0[0x10];
    UnkEntry_l084fd0* entry;  // 0x10
};

struct UnkObject_l084fd0 {
    u8 pad_0x0[0x90];
    UnkSlot_l084fd0** slots;  // 0x90
    u32 count;                // 0x98
};

// The object with that name.
inline void* FindObject(UnkGameManager* manager, const char* name) {
    u32 flags_value = g_unk_71727bebb8;
    u64 key = StringCrc64(name, strlen(name));
    alignas(8) u32 flags = flags_value;
    return fn_7100deba8c(manager, &key, &flags);
}

s32 fn_7101084fd0(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;

    void* found = FindObject(g_unk_7101d47310, name);
    if (!found)
        return 1;
    auto* object = static_cast<UnkObject_l084fd0*>(fn_71007c04f0(found));
    if (!object)
        return 1;

    PropertyBag bag;
    for (UnkSlot_l084fd0** it = object->slots; it != object->slots + object->count; ++it) {
        if (!*it)
            continue;
        UnkEntry_l084fd0* entry = (*it)->entry;
        if (!entry)
            continue;
        const CStrId* class_name = &g_empty_str_id;
        ReflectedObject* owner = entry->owner;
        if (owner && fn_710009d50c(owner->refl_GetDynamicClass(), fn_71011abbd4()))
            class_name = &reinterpret_cast<UnkCharClass_l084fd0*>(owner)->name;
        CStrId key(entry->name);
        fn_710050e4dc(&bag, key, class_name->Text());
    }
    return fn_71010c0b40(L, "t", &bag);
}
