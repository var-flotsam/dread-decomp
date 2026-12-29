// CBreakableTileGroupComponent: a reflected function's invoker (fn_710075d5cc) taking two ints, a pair of
// ints and a string id; the result of fn_7100758b14 is answered by reference.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::reflection::UnkReflValue;

struct UnkEnumType;
extern UnkEnumType g_type_CBreakableTileGroupComponent_STileInfo;

struct UnkIntPair_l75d5cc {
    u32 first;
    u32 second;
};

void* fn_7100758b14(void* self, u32 a, u32 b, const UnkIntPair_l75d5cc* __attribute__((noescape)) pair, const CStrId* __attribute__((noescape)) name);

UnkReflValue fn_710075d5cc(char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    void* self = reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr;
    u32 first = *base::reflection::refl_ArgValue<u32>(&a[0]);
    u32 second = *base::reflection::refl_ArgValue<u32>(&a[1]);
    const UnkIntPair_l75d5cc* src = base::reflection::refl_ArgValue<UnkIntPair_l75d5cc>(&a[2]);
    UnkIntPair_l75d5cc pair;
    pair.first = src->first;
    pair.second = src->second;
    // A copy of the string id, released by hand: its data pointer stays in a register across the call.
    base::UnkPooledString name = *base::reflection::refl_ArgValue<base::UnkPooledString>(&a[3]);
    StringPoolEntry* data = name.data;
    if (&g_string_pool->empty != data)
        ++data->ref_count;
    void* result = fn_7100758b14(self, first, second, &pair, reinterpret_cast<const CStrId*>(&name));
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, reinterpret_cast<const base::reflection::CType*>(&g_type_CBreakableTileGroupComponent_STileInfo), result, true);
    if (StringPool* pool = g_string_pool) {
        if (data && data != &pool->empty) {
            if (--data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = g_string_pool;
            }
        }
        name.data = &pool->empty;
    }
    return r;
}
