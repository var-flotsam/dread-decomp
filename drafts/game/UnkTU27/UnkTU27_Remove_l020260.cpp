// Unit 27: removes the entry stored under a key from the registry's keyed array of 0x48-byte entries
// (u64 keys). Names and layouts are placeholders.
#include "types.h"

struct UnkRegistryEntry_l023028;
UnkRegistryEntry_l023028* fn_7100023028(char* array, void* it);

struct UnkRegistryEntry_l020260 {
    u8 data[0x48];
};

struct UnkRegistryArray_l020260 {
    UnkRegistryEntry_l020260* values;
    u64* keys;
    u32 count;

    u32 IndexOf(const u64* key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == *key)
                return i;
        return count;
    }
    UnkRegistryEntry_l020260* Find(const u64* key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == *key)
                return values + i;
        return values + count;
    }
};

struct UnkRegistry_l020260 {
    u8 pad_0x0[8];
    UnkRegistryArray_l020260 array;  // 0x8
};

void fn_7100020260(UnkRegistry_l020260* self, const u64* key) {
    UnkRegistryArray_l020260& array = self->array;
    UnkRegistryEntry_l020260* it = array.Find(key);
    if (it == array.values + array.count)
        return;
    u32 index = array.IndexOf(key);
    if (index != array.count)
        fn_7100023028(reinterpret_cast<char*>(&array), array.values + index);
}
