// Unit 27: removes the entry stored under a key from the registry's flat map of 0x48-byte entries (u64 keys),
// when the map has one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRegistryEntry_l023028;
UnkRegistryEntry_l023028* fn_7100023028(char* array, void* it);

struct UnkRegistryEntry_l020260 {
    u8 data[0x48];
};

struct UnkRegistryMap_l020260 {
    UnkRegistryEntry_l020260* values;
    u64* keys;
    u32 count;

    UnkRegistryEntry_l020260* Find(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
    UnkRegistryEntry_l020260* End() { return &values[count]; }
};

struct UnkRegistry_l020260 {
    u8 pad_0x0[8];
    UnkRegistryMap_l020260 map;  // 0x8
};

void fn_7100020260(UnkRegistry_l020260* self, const u64& key) {
    UnkRegistryMap_l020260& map = self->map;
    if (map.Find(key) == map.End())
        return;
    for (u64 i = 0; i < map.count; ++i) {
        if (map.keys[i] == key) {
            UnkRegistryEntry_l020260* entry = &map.values[static_cast<u32>(i)];
            if (entry != map.End())
                fn_7100023028(reinterpret_cast<char*>(&map), entry);
            return;
        }
    }
}
