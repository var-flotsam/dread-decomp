// CLightManager unit (tools/tu_map.py, the name from reflection): a reflected function that removes
// the entry named by the string-id argument from the manager's map at +0x148 (buckets at +0x158,
// count at +0x160, modulus at +0x164): when found, its value at +8 is released (fn_7100019fc0) and
// the map erases the key (fn_7100e0b52c). Returns whether it was found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCache.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkLightManager.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;

struct UnkLightMap_b41a3;
void* fn_7100e0b52c(UnkLightMap_b41a3* map, const CStrId* key);

UnkReflValue fn_7100e0dbf4(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    char* target = static_cast<char*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    const CStrId* id;
    if (!arg->type)
        id = nullptr;
    else if (arg->by_reference == 1 || arg->type->m_size > 8)
        id = static_cast<const CStrId*>(arg->data);
    else
        id = reinterpret_cast<const CStrId*>(arg);
    UnkLightMap_ovb0060* map = &reinterpret_cast<UnkLightManager*>(target)->entries;
    bool removed = false;
    if (map->count != 0) {
        base::global::StringPoolEntry* key = id->data;
        u32 index = key->Hash() % map->capacity;
        UnkLightNode_ovb0060** bucket = map->buckets + index;
        if (bucket) {
            for (UnkLightNode_ovb0060* node = *bucket; node; node = node->chain) {
                if (node->key == key) {
                    fn_7100019fc0(&node->value, false);
                    fn_7100e0b52c(reinterpret_cast<UnkLightMap_b41a3*>(map), id);
                    removed = true;
                    break;
                }
            }
        }
    }
    bool found = removed;
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &found, false);
    return r;
}
