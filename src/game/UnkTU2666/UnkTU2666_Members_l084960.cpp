// Unit 2666 (Lua bindings): looks up the object named by argument "s" and returns a table ("t") mapping
// the name of each of its members' actors to that actor's second name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CStrId.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CDrop.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct UnkNamed_l084960 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkActorInfo_l084960 {
    u8 pad_0x0[0x30];
    UnkNamed_l084960* named;  // 0x30
    u8 pad_0x38[0x10];
    CStrId value;  // 0x48
};

struct UnkActor_l084960 {
    u8 pad_0x0[0x10];
    UnkActorInfo_l084960* info;  // 0x10
};

// One member, 0x40 bytes; fn_71003df2d0 gives its actor.
struct UnkMember_l084960 {
    u8 pad_0x0[0x40];
};

struct UnkObject_l084960 {
    u8 pad_0x0[0x68];
    UnkMember_l084960* members;  // 0x68
    u32 count;                   // 0x70
};

// The object with that name.
inline void* FindObject(UnkGameManager* manager, const char* name) {
    u32 flags_value = g_unk_71727bebb8;
    u64 key = StringCrc64(name, strlen(name));
    alignas(8) u32 flags = flags_value;
    return fn_7100deba8c(manager, &key, &flags);
}

s32 fn_7101084960(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;

    void* found = FindObject(g_unk_7101d47310, name);
    if (!found)
        return 1;
    auto* object = static_cast<UnkObject_l084960*>(fn_71007c04f0(found));
    if (!object)
        return 1;

    PropertyBag bag;
    UnkMember_l084960* end = object->members + object->count;
    for (UnkMember_l084960* it = object->members; it != end; ++it) {
        auto* actor = reinterpret_cast<UnkActor_l084960*>(
            *fn_71003df2d0(reinterpret_cast<UnkSwifterMember_ovb0114*>(it)));
        UnkActorInfo_l084960* info = actor->info;
        CStrId key(info->named->name);
        fn_710050e4dc(&bag, key, info->value.Text());
    }
    return fn_71010c0b40(L, "t", &bag);
}
