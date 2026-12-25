// Unit 2666 Lua binding: looks a file path up in the file registry (g_unk_7101d4b5a0, created on first use)
// and returns a table with whether it was found and, when it was, its size.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct lua_State;

// A word set to zero on first use.
struct UnkRegistryZeroWord {
    u32 value;
    UnkRegistryZeroWord() { value = 0; }
};
inline UnkRegistryZeroWord& UnkRegistryDefaultWord() {
    static UnkRegistryZeroWord s_word;
    return s_word;
}

// The lookup's flags: the low five bits the default word leaves clear.
inline u32 RegistryLookupFlags_l0774b0() {
    static u32 s_flags = ~UnkRegistryDefaultWord().value & 0x1f;
    return s_flags;
}

// What the registry's lookup (vf_0x20) fills in.
struct UnkRegistryLookup_l0774b0 {
    bool found;
    u32 field_0x4;
    u64 size;  // 0x8
    u8 unk_0x10[0x20];
};

struct UnkRegistryVtable_l0774b0 {
    void* slots[4];
    void (*lookup)(UnkRegistry_0x70* self, const UnkStrPair_0x10* key, UnkRegistryLookup_l0774b0* out,
                   const u32* flags);
};

// The two string ids of the game's id table this function writes under.
struct UnkIdSlots_l0774b0 {
    u8 pad_0x0[0xf50];
    CStrId found_id;  // 0xf50
    u8 pad_0xf58[0x20c8 - 0xf58];
    CStrId size_id;  // 0x20c8
};

inline UnkIdSlots_l0774b0& IdSlots_l0774b0() {
    return reinterpret_cast<UnkIdSlots_l0774b0&>(GameManagerIdTable());
}

int fn_71010774b0(lua_State* L) {
    const char* path;
    if (!fn_71010c0270(L, "s", &path))
        return 0;

    PropertyBag bag;
    UnkRegistryLookup_l0774b0 result;
    result.found = false;
    result.field_0x4 = 0;

    UnkRegistry_0x70* reg = g_unk_7101d4b5a0;
    if (!reg) {
        reg = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(reg);
        g_unk_7101d4b5a0 = reg;
    }
    UnkStrPair_0x10 key;
    fn_710008d680(&key, path);
    alignas(8) u32 flags = RegistryLookupFlags_l0774b0();
    static_cast<UnkRegistryVtable_l0774b0*>(reg->vtable)->lookup(reg, &key, &result, &flags);
    fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&key));

    if (result.found) {
        fn_710050f4ac(&bag, IdSlots_l0774b0().found_id, true);
        fn_710033187c(&bag, IdSlots_l0774b0().size_id, (f32)result.size);
    } else {
        fn_710050f4ac(&bag, IdSlots_l0774b0().found_id, false);
    }
    return fn_71010c0b40(L, "t", &bag);
}
