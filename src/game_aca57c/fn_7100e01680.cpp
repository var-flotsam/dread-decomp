// Looks up the start point to use: the object's own start point id, unless the current scenario
// overrides it (the script call fills a property bag with the result, read back as a string),
// then the start point registered under the id's hash. Layouts are placeholders.
#include "../game_s7/UnkPropBagS7.h"
#include "base/global/CRntString.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"

using namespace unk_prop_bag;

// A string with 0x80 bytes of inline storage (as in fn_7100ae9a10).
struct UnkInlineString_e01680 {
    const char* str;
    u8 unk_0x8[0x28];
    void** vtable;
    u8 buffer[0x80];
    u64 field_0xb8;
    u32 field_0xc0;
};

bool fn_7100e03d78(UnkPropBag* bag, const char* function, const char* args, ...);  // runs a script call
bool fn_7100e03f50(UnkPropBag* bag, const u64* key, UnkInlineString_e01680* out, bool flag);  // reads a string


struct UnkObj_7100e01680 {
    u8 unk_0x0[0x518];
    UnkInlineString_e01680 field_0x518;
    u8 unk_0x5e0[0x28];
    UnkGameManagerSub_0x608* field_0x608;  // the start points
};

// A string id built from a string out of line and released like CStrId.
struct UnkBuiltId_e01680 {
    union {
        CStrId id;
    };

    explicit UnkBuiltId_e01680(const UnkInlineString_e01680& str) {
        CStrId_ConstructFromRntString(&id, *reinterpret_cast<const base::global::CRntString*>(&str), true);
    }
    ~UnkBuiltId_e01680() { id.~CStrId(); }
};

struct UnkHashedName {
    u8 unk_0x0[0x30];
    u64 hash;
};

// NON_MATCHING(major): fails tools/equiv_test.py --any-kind (2026-12-04). Was minor: the id's stack slot (8 bytes higher in the original) and the order of the
// final hash load against the start-point lookup's argument setup.
void* fn_7100e01680(UnkObj_7100e01680* self) {
    UnkBuiltId_e01680 built(self->field_0x518);
    CStrId& id = built.id;
    UnkPropBag bag;
    if (fn_7100e03d78(&bag, "CurrentScenario.GetStartPointOverride", "")) {
        UnkInlineString_e01680 s;
        auto* str = reinterpret_cast<base::global::CRntString*>(&s);
        CRntString_InitWithAllocator(str, reinterpret_cast<base::IAllocator*>(&s.vtable));
        s.vtable = &g_unk_7101a1b750[2];
        s.field_0xb8 = 0;
        s.field_0xc0 = 0;
        u64 key = StringCrc64("StartPoint", 10);
        if (fn_7100e03f50(&bag, &key, &s, false) && s.str && *s.str) {
            UnkBuiltId_e01680 built_tmp(s);
            CStrId& tmp = built_tmp.id;
            // Move-assign: release the old id, then take over the new one.
            id.~CStrId();
            id.data = tmp.data;
            tmp.data = &g_string_pool->empty;
        }
        CRntString_Clear(str);
        CRntString_Destroy(str);
    }
    if (id.data == &g_string_pool->empty)
        return nullptr;
    u64 hash = reinterpret_cast<UnkHashedName*>(id.data)->hash;
    return fn_71011a3d74(self->field_0x608, &hash);
}
