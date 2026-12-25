// A callback list (base/UnkCloneHelpers.h's UnkCallbackList layout) with a string id at +0x40: its
// constructor (fn_7100893dc8). The base sets its vtable and an empty array of callables (step 10,
// flags 0xf), the list clears its fields, stores its own vtable and default-constructs the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

void fn_7100893dc8(UnkCallbackIdList* self) {
    __builtin_memset(&self->data, 0, 0x40);
    self->flags = 0xf;
    self->vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
    self->step = 10;
    self->field_0x1c = true;
    self->allocator = GetDefaultAllocator();
    self->field_0x30 = 0;
    self->field_0x38 = nullptr;
    self->id = nullptr;
    self->vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->id = &g_string_pool->empty;
}
