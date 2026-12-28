// A callback list (base/UnkCloneHelpers.h's UnkCallbackList layout) with a string id at +0x40: its
// constructor (fn_7100893dc8). The base sets its vtable and an empty array of callables (step 10,
// flags 0xf), the list clears its fields, stores its own vtable and default-constructs the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"

using base::global::StringPoolEntry;

struct UnkCallbackIdList {
    char* vtable;
    void* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x1c;
    u32 flags;
    base::IAllocator* allocator;
    u32 field_0x30;
    void* field_0x38;
    StringPoolEntry* id;
};

struct UnkShootCallbackSet {
    char* vtable;
    void* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x1c;
    u32 flags;
    base::IAllocator* allocator;
    u32 field_0x30;
    void* field_0x38;

    UnkShootCallbackSet() {
        vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x1c = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
        field_0x30 = 0;
        vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        field_0x38 = nullptr;
    }
};

struct UnkShootCallbackIdSet : UnkShootCallbackSet {
    base::global::CStrId id;
};

static_assert(sizeof(UnkShootCallbackIdSet) == sizeof(UnkCallbackIdList), "layout");

void fn_7100893dc8(UnkCallbackIdList* self) { new (self) UnkShootCallbackIdSet(); }
