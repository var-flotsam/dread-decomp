// Unit 2608 of tools/tu_map.py: the environment data kept under a string id in a dictionary, added when
// there is none: a new one is built, moved into the dictionary and named after the id.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "types.h"

using base::global::CStrId;

namespace env_move {
struct CEnvironmentData;
}

void fn_7100f42880(env_move::CEnvironmentData* self);
void fn_7100f44fd8(env_move::CEnvironmentData* self, env_move::CEnvironmentData* other);

// The 0x3a8-byte environment data the dictionary keeps under a name; built, moved and destroyed out of line.
struct UnkEnvEntry_lf9c2c0 {
    u8 pad_0x0[0x3a0];
    base::global::StringPoolEntry* name;  // 0x3a0, a string id

    UnkEnvEntry_lf9c2c0() { fn_7100f42880(reinterpret_cast<env_move::CEnvironmentData*>(this)); }
    UnkEnvEntry_lf9c2c0(UnkEnvEntry_lf9c2c0&& other) {
        fn_7100f44fd8(reinterpret_cast<env_move::CEnvironmentData*>(this),
                      reinterpret_cast<env_move::CEnvironmentData*>(&other));
    }
    ~UnkEnvEntry_lf9c2c0() { fn_7100d8f9e4(this); }

    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkEnvEntry_lf9c2c0) == 0x3a8);

using UnkEnvMap_lf9c2c0 = base::global::CRntDictionary<CStrId, UnkEnvEntry_lf9c2c0>;

UnkEnvEntry_lf9c2c0& fn_7100f9c2c0(UnkEnvMap_lf9c2c0* map, const CStrId& key) {
    if (map->Find(key))
        return map->FindNode(key)->value;
    UnkEnvEntry_lf9c2c0& entry = map->Insert(key, UnkEnvEntry_lf9c2c0())->value;
    entry.Name() = key;
    return entry;
}
