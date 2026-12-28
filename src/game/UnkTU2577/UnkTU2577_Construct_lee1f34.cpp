// CSubAreaManager's unit (tools/tu_map.py unit 2577): the manager's constructor. Every list starts empty, the
// path list with room for 18 paths, then the sub-area group names are set up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CGameObject.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

extern void* g_unk_7101caa148[];
extern void* g_unk_7101caa1d8[];
extern void* g_unk_7101caa198[];

void fn_7100ee1840();

namespace {

using UnkList_lee1f34 = CRntVector<void*>;

// A list whose changes wait while it is locked (base/DeferredSet.h).
struct UnkListeners_lee1f34 {
    UnkList_lee1f34 items{0xf};
    UnkList_lee1f34 pending_add{0xf};
    UnkList_lee1f34 pending_remove{0xf};
    bool locked = false;
};

// Two events' listeners.
struct UnkEvents_lee1f34 {
    UnkListeners_lee1f34 field_0x0;
    UnkListeners_lee1f34 field_0x80;
};

// The six id lists a sub-area change fills.
struct UnkIdLists_lee1f34 {
    UnkList_lee1f34 field_0x0{0xf};
    UnkList_lee1f34 field_0x28{0xf};
    UnkList_lee1f34 field_0x50{0xf};
    UnkList_lee1f34 field_0x78{0xf};
    UnkList_lee1f34 field_0xa0{0xf};
    UnkList_lee1f34 field_0xc8{0xf};
};
static_assert(sizeof(UnkIdLists_lee1f34) == 0xf0, "layout");

struct UnkPaths_lee1f34 {
    CRntVector<base::UnkStrIdMemberOf<g_file_path_pool>> paths{0x1b};

    UnkPaths_lee1f34() { paths.Reserve(18); }
};

// The ring of 64 requests.
struct UnkRequestRing_lee1f34 {
    void** vtable = &g_unk_7101caa1d8[2];
    u8* head = storage;
    u8* tail = storage;
    u64 count = 0;
    u8 storage[0x400];

    UnkRequestRing_lee1f34() {}
};

// A chained map with 11 buckets.
struct UnkMap_lee1f34 {
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 0xe;
    u32 count = 0;
    UnkList_lee1f34 buckets{0xe};
    void* head = nullptr;
    void* tail = nullptr;

    UnkMap_lee1f34() { buckets.Resize(11); }
};
static_assert(sizeof(UnkMap_lee1f34) == 0x48, "layout");

// A CGameObject.
struct UnkGameObject_lee1f34 {
    void** vtable;
    u8 pad_0x8[0x8];

    UnkGameObject_lee1f34() {
        fn_7101043904(this);
        vtable = &g_unk_7101caa198[2];
    }
};

struct UnkSubAreaMgr_lee1f34 {
    void** vtable = &g_unk_7101caa148[2];
    UnkEvents_lee1f34 field_0x8;
    u32 field_0x108 = 0;
    u32 field_0x10c = 0;
    u32 field_0x110 = 0;
    u64 field_0x118 = 0;
    u64 field_0x120 = 0;
    u64 field_0x128 = 0;
    u64 field_0x130 = 0;
    u64 field_0x138 = 0;
    u32 field_0x140 = 0;
    void* field_0x148 = nullptr;
    bool field_0x150 = true;
    UnkIdLists_lee1f34 field_0x158;
    UnkIdLists_lee1f34 field_0x248;
    UnkList_lee1f34 field_0x338{0xf};
    UnkList_lee1f34 field_0x360{0xf};
    UnkPaths_lee1f34 field_0x388;
    bool field_0x3b0 = false;
    UnkList_lee1f34 field_0x3b8{0xf};
    void* field_0x3e0 = nullptr;
    void* field_0x3e8 = nullptr;
    void* field_0x3f0 = nullptr;  // the current sub-area
    void* field_0x3f8 = nullptr;  // the previous one
    void* field_0x400 = nullptr;
    bool field_0x408 = false;
    bool field_0x409 = false;
    UnkRequestRing_lee1f34 field_0x410;
    UnkList_lee1f34 field_0x830{0xf};
    void* field_0x858 = nullptr;
    UnkList_lee1f34 field_0x860{0xf};
    UnkList_lee1f34 field_0x888{0xf};
    UnkList_lee1f34 field_0x8b0{0xf};
    UnkMap_lee1f34 field_0x8d8;
    UnkGameObject_lee1f34 field_0x920;
    void* field_0x930 = nullptr;
    UnkList_lee1f34 field_0x938{0xf};
    UnkList_lee1f34 field_0x960{0xf};
    f32 field_0x988;
    UnkList_lee1f34 field_0x990{0xf};
    bool field_0x9b8 = false;
    CStrId field_0x9c0;
    CStrId field_0x9c8;
    CStrId field_0x9d0;
    u32 field_0x9d8 = 0;
    UnkEvents_lee1f34 field_0x9e0;
    bool field_0xae0 = true;
    bool field_0xae1 = false;
    u16 field_0xae2 = 0xffff;

    UnkSubAreaMgr_lee1f34() { fn_7100ee1840(); }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee1f34, field_0x388) == 0x388, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee1f34, field_0x8d8) == 0x8d8, "layout");
static_assert(sizeof(UnkSubAreaMgr_lee1f34) == 0xae8, "layout");

}  // namespace

// The constructor, under the name and signature game/UnkTU2577.h declares it with (its callers pass raw memory).
void fn_7100ee1f34_lee1f34(CSubAreaManager* self) asm("_Z13fn_7100ee1f34Pv");
void fn_7100ee1f34_lee1f34(CSubAreaManager* self) {
    new (self) UnkSubAreaMgr_lee1f34();
}
