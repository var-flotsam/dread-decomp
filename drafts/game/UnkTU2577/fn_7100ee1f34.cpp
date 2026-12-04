// Unit 2577: the sub-area manager's constructor: its arrays of ids, tables and the embedded objects are
// default-constructed, then the manager's own setup (fn_7100ee1840) runs. Names and layouts are placeholders.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CGameObject.h"
#include "game/UnkRenderPassSlots.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

extern void* g_unk_7101caa148[];
extern void* g_unk_7101caa1d8[];
extern void* g_unk_7101caa198[];

void fn_7100ee1840(void* self);

namespace {

using Vec = CRntVector<void*>;

// An id holding the pool's empty string.
struct UnkEmptyId {
    base::global::StringPoolEntry* data;

    UnkEmptyId() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
};

struct UnkSubObject {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;

    UnkSubObject() {
        fn_7101043904(this);
        field_0x10 = 0;
        vtable = &g_unk_7101caa198[2];
    }
};

struct UnkTunableManager {
    void** vtable = &g_unk_7101caa148[2];
    Vec list_0x8{0xf};
    Vec list_0x30{0xf};
    Vec list_0x58{0xf};
    u8 flag_0x80 = 0;
    Vec list_0x88{0xf};
    Vec list_0xb0{0xf};
    Vec list_0xd8{0xf};
    u8 flag_0x100 = 0;
    u64 field_0x108 = 0;
    u32 field_0x110 = 0;
    u64 field_0x118[2] = {0, 0};
    u64 field_0x128[2] = {0, 0};
    u64 field_0x138 = 0;
    u32 field_0x140 = 0;
    u64 field_0x148 = 0;
    u8 flag_0x150 = 1;
    u8 pad_0x151[7];
    Vec tables[14] = {Vec(0xf), Vec(0xf), Vec(0xf), Vec(0xf), Vec(0xf), Vec(0xf), Vec(0xf),
                      Vec(0xf), Vec(0xf), Vec(0xf), Vec(0xf), Vec(0xf), Vec(0xf), Vec(0xf)};  // 0x158
    CRntVector<CFilePathStrId> paths{0x1b};                                                 // 0x388
    u8 flag_0x3b0 = 0;
    Vec list_0x3b8{0xf};
    u64 field_0x3e0 = 0;
    u64 field_0x3e8 = 0;
    u64 field_0x3f0 = 0;
    u64 field_0x3f8 = 0;
    u64 field_0x400 = 0;
    u16 field_0x408 = 0;
    void** vtable_0x410 = &g_unk_7101caa1d8[2];
    u8* field_0x418 = storage;
    u8* field_0x420 = storage;
    u64 field_0x428 = 0;
    u8 storage[0x400];  // 0x430
    Vec list_0x830{0xf};
    u64 field_0x858 = 0;
    Vec list_0x860{0xf};
    Vec list_0x888{0xf};
    Vec list_0x8b0{0xf};
    UnkRenderPassSlots slots;  // 0x8d8
    UnkSubObject object;       // 0x920
    u64 field_0x930 = 0;
    Vec list_0x938{0xf};
    Vec list_0x960{0xf};
    u64 pad_0x988;
    Vec list_0x990{0xf};
    u8 flag_0x9b8 = 0;
    UnkEmptyId ids[3];
    u32 field_0x9d8 = 0;
    Vec list_0x9e0{0xf};
    Vec list_0xa08{0xf};
    Vec list_0xa30{0xf};
    u8 flag_0xa58 = 0;
    Vec list_0xa60{0xf};
    Vec list_0xa88{0xf};
    Vec list_0xab0{0xf};
    u8 flag_0xad8 = 0;
    s32 field_0xae0 = -0xffff;

    UnkTunableManager() {
        paths.Reserve(18);
        fn_7100ee1840(this);
    }
};

}  // namespace

void fn_7100ee1f34(void* self) {
    new (self) UnkTunableManager();
}
