// Lua bindings (unit 2666 of tools/tu_map.py, 0x7101076e20-0x7101097e40, the lua_bind functions;
// their names come from the bindings' registration strings). Each one here reads one setting of a
// lazily created manager and pushes it with fn_71010c0b40, the unit's printf-style push ("b" for a
// bool, "s" for a string).
// Holds fn_7101078d20, fn_7101085e00, fn_7101087980, fn_710108da20, fn_710108eda0, fn_710108ee00,
// fn_71010945d0 and fn_7101094e20.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../lib/lua/lua.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1643.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2728.h"
#include "game/UnkTU2768.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The managers, each a global pointer set on first use (allocated with fn_71000839a0(size, 0x3f),
// then constructed in place), and their constructors. The declarations repeat the other files'.
struct UnkUserDataOwner;  // src/game/CGameManager.cpp
struct UnkManager;

namespace {

// The instance in `*global`, created on first use.
template <class T, u64 Size>
inline T* GetOrCreate(T*& global, void (*ctor)(T*)) {
    T* p = global;
    if (!p) {
        p = static_cast<T*>(AllocateObject(Size, 0x3f));
        ctor(p);
        global = p;
    }
    return p;
}

struct UnkUserDataOwnerView_lua_bind {
    u8 pad_0x0[0x2a8];
    bool field_0x2a8;
};
struct UnkManager_71726af468View_lua_bind {
    u8 pad_0x0[0x8];
    bool field_0x8;
};
struct UnkObject_71726b2398View_lua_bind {
    u8 pad_0x0[0xf0];
    bool field_0xf0;
};
struct UnkObject_7172758b20View_lua_bind {
    u8 pad_0x0[0x38];
    bool field_0x38;
};
struct UnkObject_7101d47368View_lua_bind {
    u8 pad_0x0[0x4a2];
    bool field_0x4a2;
    bool field_0x4a3;
};
struct UnkObject_71726eb3e8View_lua_bind {
    u8 pad_0x0[0x7888];
    bool field_0x7888;
};

// The sub-area manager's current sub-area: its first member is its name.
struct UnkSubAreaName {
    CStrId name;
};
struct UnkSubAreaManagerView_lua_bind {
    u8 pad_0x0[0x3f0];
    UnkSubAreaName* current;
};

}  // namespace

// lua_bind::IsSaveDataInDummyMode
namespace lua_bind {
int IsSaveDataInDummyMode(lua_State* L) {
    UnkUserDataOwner* owner = GetOrCreate<UnkUserDataOwner, 0x2b8>(g_unk_7101d47308, fn_710120320c);
    return fn_71010c0b40(L, "b", reinterpret_cast<const UnkUserDataOwnerView_lua_bind*>(owner)->field_0x2a8);
}

// lua_bind::GetControlledAI
int GetControlledAI(lua_State* L) {
    UnkManager_71726af468* m = GetOrCreate<UnkManager_71726af468, 0x2610>(g_unk_71726af468, fn_7100da7e2c);
    return fn_71010c0b40(L, "b", reinterpret_cast<const UnkManager_71726af468View_lua_bind*>(m)->field_0x8);
}

// lua_bind::IsAttackLocked
int IsAttackLocked(lua_State* L) {
    char* m = GetOrCreate<char, 0x108>(g_unk_71726b2398, fn_71011a664c);
    return fn_71010c0b40(L, "b", reinterpret_cast<const UnkObject_71726b2398View_lua_bind*>(m)->field_0xf0);
}

// lua_bind::GetCaptionsAllowed
int GetCaptionsAllowed(lua_State* L) {
    void* m = GetOrCreate<void, 0x40>(g_unk_7172758b20, fn_7101192628);
    return fn_71010c0b40(L, "b", static_cast<const UnkObject_7172758b20View_lua_bind*>(m)->field_0x38);
}

// lua_bind::IsEnvironmentSoundEnabled
int IsEnvironmentSoundEnabled(lua_State* L) {
    void* m = GetOrCreate<void, 0x4c8>(g_unk_7101d47368, fn_7100d8ced8);
    return fn_71010c0b40(L, "b", static_cast<const UnkObject_7101d47368View_lua_bind*>(m)->field_0x4a2);
}

// lua_bind::IsEnvironmentSoundEffectsEnabled
int IsEnvironmentSoundEffectsEnabled(lua_State* L) {
    void* m = GetOrCreate<void, 0x4c8>(g_unk_7101d47368, fn_7100d8ced8);
    return fn_71010c0b40(L, "b", static_cast<const UnkObject_7101d47368View_lua_bind*>(m)->field_0x4a3);
}

// lua_bind::IsDroppedItemsAttractionEnabled
int IsDroppedItemsAttractionEnabled(lua_State* L) {
    void* m = GetOrCreate<void, 0xa0f8>(g_unk_71726eb3e8, fn_7100e211cc);
    return fn_71010c0b40(L, "b", static_cast<const UnkObject_71726eb3e8View_lua_bind*>(m)->field_0x7888);
}

// lua_bind::GetCurrentSubAreaId: the current sub-area's name, or the empty one's.
int GetCurrentSubAreaId(lua_State* L) {
    auto* m = static_cast<UnkSubAreaManagerView_lua_bind*>(GetOrCreate<void,
                                                  0xae8>(reinterpret_cast<void*&>(g_unk_7101d47360), fn_7100ee1f34));
    const CStrId& id = m->current ? m->current->name : base::global::CStrId::Empty();
    const CRntString& str = base::reflection::refl_RntStringOf(id);
    return fn_71010c0b40(L, "s", str.data ? str.data : "");
}
}  // namespace lua_bind
