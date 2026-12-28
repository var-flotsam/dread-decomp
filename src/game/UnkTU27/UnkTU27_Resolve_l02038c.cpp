// Unit 27 of tools/tu_map.py (the resource registry): the resource the ids name. The registry's flat
// map at +0x8 (0x48-byte values, string-id keys at +0x10, count at +0x18) is searched by the ids'
// string id, and the found entry's factory (+0x8) makes the resource (vtable slot 1). The flag and
// the last argument are not read.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAssetResRef.h"
#include "base/core/CAsset.h"
#include "base/UnkStrIdPathPair.h"
#include "game/UnkTU27.h"
#include "types.h"


struct UnkResFactory_l02038c {
    virtual void vf_0x0();
    virtual UnkAssetResRef Make();
};

struct UnkResFactoryEntry_l02038c {
    u8 pad_0x0[0x8];
    UnkResFactory_l02038c* factory;
    u8 pad_0x10[0x38];
};

struct UnkResFactoryMap_l02038c {
    UnkResFactoryEntry_l02038c* values;
    base::global::StringPoolEntry** keys;
    u32 count;

    UnkResFactoryEntry_l02038c* Find(base::global::StringPoolEntry* const& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};

struct UnkResRegistry_l02038c {
    u8 pad_0x0[0x8];
    UnkResFactoryMap_l02038c factories;
};

UnkAssetResRef MakeResourceFromRegistryFactory(UnkRegistry_7100d92158* registry, const base::core::AssetID* ids, bool a, void* b) {
    UnkResFactoryMap_l02038c& factories = reinterpret_cast<UnkResRegistry_l02038c*>(registry)->factories;
    UnkAssetResRef result;
    UnkResFactoryEntry_l02038c* it = factories.Find(ids->id.data);
    if (it != factories.values + factories.count && it->factory)
        result = it->factory->Make();
    return result;
}
