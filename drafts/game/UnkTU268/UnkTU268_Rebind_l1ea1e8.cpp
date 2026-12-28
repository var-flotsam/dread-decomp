// Unit 268: rebinds the owner's (handle, object) bindings to a new list of objects. A binding whose object is
// still in the list keeps its handle; every other binding's handle goes back to the free ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkBoundObj_l1ea1e8;

struct UnkBinding_l1ea1e8 {
    void* handle;
    UnkBoundObj_l1ea1e8* obj;

    UnkBinding_l1ea1e8() : handle(nullptr), obj(nullptr) {}
    UnkBinding_l1ea1e8(void* h, UnkBoundObj_l1ea1e8* o) : handle(h), obj(o) {}
};

struct UnkBinder_l1ea1e8 {
    u8 pad_0x0[0x38];
    void* handles[10];  // 0x38, the first `handle_count` are in use
    u32 handle_count;   // 0x88
    u8 pad_0x8c[0x4c];
    UnkBinding_l1ea1e8 bindings[10];  // 0xd8
    u32 binding_count;                // 0x178

    // Moves `handle` out of the handles in use (to just past them).
    void ReleaseHandle(void* handle) {
        void** slot = handles;
        for (u32 i = 0; i < handle_count; ++i, ++slot) {
            if (*slot == handle) {
                --handle_count;
                *slot = handles[handle_count];
                handles[handle_count] = handle;
                return;
            }
        }
    }
};
static_assert(__builtin_offsetof(UnkBinder_l1ea1e8, binding_count) == 0x178, "layout");

void fn_71001ea1e8(UnkBinder_l1ea1e8& self, const base::global::CRntVector<UnkBoundObj_l1ea1e8*>* objs) {
    bool matched[10] = {};
    UnkBinding_l1ea1e8 kept[10];
    u32 kept_count = 0;
    UnkBoundObj_l1ea1e8* const* data = objs->data;
    const u32 count = objs->count;
    for (u32 i = 0; i < count; ++i) {
        UnkBoundObj_l1ea1e8* obj = data[i];
        for (u32 j = 0; j < self.binding_count; ++j) {
            if (obj && !matched[j] && self.bindings[j].obj == obj) {
                void* handle = self.bindings[j].handle;
                matched[j] = true;
                kept[kept_count++] = UnkBinding_l1ea1e8(handle, obj);
                break;
            }
        }
    }
    for (u32 j = 0; j < self.binding_count; ++j) {
        if (!matched[j])
            self.ReleaseHandle(self.bindings[j].handle);
        self.bindings[j] = UnkBinding_l1ea1e8();
    }
    self.binding_count = kept_count;
    for (u32 i = 0; i < self.binding_count; ++i)
        self.bindings[i] = kept[i];
}
