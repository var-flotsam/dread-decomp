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

    UnkRegistryEntry_l020260* End() { return values + count; }
    UnkRegistryEntry_l020260* Find(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return values + i;
        return End();
    }
    u32 IndexOf(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return i;
        return count;
    }
    void Erase(UnkRegistryEntry_l020260* it) {
        fn_7100023028(reinterpret_cast<char*>(this), it);
    }
    void Remove(const u64& key) {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i] == key) {
                u64 index = (u32)i;
                if (index != count)
                    Erase(values + index);
                return;
            }
        }
    }
};

struct UnkRegistry_l020260 {
    u8 pad_0x0[8];
    UnkRegistryArray_l020260 array;  // 0x8
};

void fn_7100020260(UnkRegistry_l020260* self, const u64& key) {
    if (self->array.Find(key) != self->array.End())
        self->array.Remove(key);
}
