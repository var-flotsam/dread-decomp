// Unit 2666 Lua bindings: fn_7101095cf0 reads a string id from argument 1, makes an instance of the
// type registered under it, reads the optional argument 2 into it and pushes it; fn_7101079e20 reads
// a playthrough path, requests that resource, keeps it when it is a CPlaythrough and pushes it as a
// typed value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/core/CAsset.h"
#include "base/UnkDestructors.h"
#include "base/UnkPathIdsFromText.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkInlineString.h"
#include "game/UnkLuaReadScratch_b49a6.h"
#include "game/UnkResourceHandle.h"
#include "game/UnkTU25.h"
#include "game/UnkTU2620.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU426.h"
#include "game/UnkTU83.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkTypedRef;

struct lua_State;
struct UnkFormatArgs;

struct UnkVersionRegistry;
struct UnkVersionEntry;
base::reflection::UnkReflTypedPtr fn_710009d6d0(const base::reflection::CType* type, u32 flags);
int lua_type(lua_State* L, int idx);

s32 fn_7100fbde20(void* state, UnkFormatArgs* value, s32 arg0, s32 arg1);

struct UnkResourceManager;

struct UnkEnumType;
UnkEnumType* fn_71002ea9dc();

struct UnkRcBinding_b0163 {
    UnkEnumType* type;
    base::core::CAsset** ref;
};

s32 fn_7101095cf0(lua_State* L) {
    union Slot {
        Slot() {}
        ~Slot() { id.~CStrId(); }
        CStrId id;
    } slot;
    CStrId& id = slot.id;
    id.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id.data = &g_string_pool->empty;
    bool ok = false;
    {
        UnkTypedRef idRef = {base::reflection::ValueType<CStrId>(), &id};
        UnkLuaReadScratch_b49a6 scratch = {};
        fn_7100fc22a0(L, 1, &idRef, 2, &scratch);
    }
    if (id.data != &g_string_pool->empty) {
        const CType* type;
        {
                UnkVersionRegistry* registry = g_unk_7101d4c8d0;
                u64 hash = id.data->Key();
                type = reinterpret_cast<const CType*>(fn_71000a5118(registry, &hash));
        }
        if (type) {
            UnkReflTypedPtr made = fn_710009d6d0(type, 5);
            if (made.type && made.ptr) {
                void* object = made.ptr;
                UnkTypedRef ref = {reinterpret_cast<const CType*>(fn_710009dcd8(made.type, object)), object};
                if (lua_type(L, 2) != 0) {
                    UnkLuaReadScratch_b49a6 scratch = {};
                    fn_7100fc22a0(L, 2, &ref, 2, &scratch);
                }
                ok = fn_7100fbde20(L, reinterpret_cast<UnkFormatArgs*>(&ref), 0, 0) != 0;
            }
        }
    }
    return ok;
}

namespace lua_bind {
s32 RetrievePlaythrough(lua_State* L) {
    base::core::CAsset* held = nullptr;
    const char* name;
    if (fn_71010c0270(L, "s", &name)) {
        const char* text = name;
        UnkInlineString path;
        auto* str = reinterpret_cast<base::global::CRntString*>(&path);
        CRntString_InitWithAllocator(str, reinterpret_cast<base::IAllocator*>(&path.vtable));
        path.vtable = &g_unk_7101a1b750[2];
        path.field_0xb8 = 0;
        path.field_0xc0 = 0;
        CRntString_AssignCString(str, text);
        {
        union Slot {
            Slot() {}
            ~Slot() {}
            UnkResourceHandle handle;
        } slot;
        UnkResourceManager* manager = g_unk_71726ae8a8;
        UnkPathIdsFromText ids(*str);
        new (&slot.handle) UnkResourceHandle(fn_71002f7048(manager, ids.ids));
        base::core::CAsset* picked = slot.handle.ptr;
        if (picked) {
            if (!fn_710009d50c(reinterpret_cast<ReflectedObject*>(picked)->refl_GetDynamicClass(), fn_71002e970c()))
                picked = nullptr;
        }
        if (held != picked) {
            if (picked)
                ++picked->ref_count;
            if (held && --held->ref_count == 0)
                fn_710001737c(held);
            held = picked;
        }
        slot.handle.~UnkResourceHandle();
        }
        CRntString_Clear(str);
        CRntString_Destroy(str);
    }
    UnkRcBinding_b0163 binding = {fn_71002ea9dc(), &held};
    s32 result = fn_7100fbd320(L, &binding, 0, 2);
    if (held && --held->ref_count == 0)
        fn_710001737c(held);
    return result;
}
}  // namespace lua_bind
