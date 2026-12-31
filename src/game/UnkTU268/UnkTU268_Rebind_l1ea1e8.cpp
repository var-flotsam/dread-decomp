// Unit 268: rebinds the owner's (handle, object) bindings to a new list of objects. A binding whose object is
// still in the list keeps its handle; every other binding's handle goes back to the free ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CRntVector;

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
        u32 n = handle_count;
        if (n) {
            void** p = handles;
            u64 left = n;
            for (; left; ++p, --left) {
                if (*p == handle) {
                    handle_count = --n;
                    void* last = handles[n];
                    *p = last;
                    handles[handle_count] = handle;
                    break;
                }
            }
        }
    }
};
static_assert(__builtin_offsetof(UnkBinder_l1ea1e8, binding_count) == 0x178, "layout");

void fn_71001ea1e8(UnkBinder_l1ea1e8& self, const CRntVector<UnkBoundObj_l1ea1e8*>* objs) {
    bool matched[10] = {};
    UnkBinding_l1ea1e8 kept[10];
    u32 kept_count = 0;
    const u32 count = objs->count;
    UnkBoundObj_l1ea1e8* const* data = objs->data;
    // Keeps the binding of `obj`, if it has one.
    auto keep = [&](UnkBoundObj_l1ea1e8* obj) {
        bool found = false;
        const UnkBinding_l1ea1e8* binding = self.bindings;
        for (u32 j = 0; j < self.binding_count && !found; ++j, ++binding) {
            if (obj && !matched[j] && binding->obj == obj) {
                kept[kept_count++] = UnkBinding_l1ea1e8(binding->handle, obj);
                matched[j] = true;
                found = true;
            }
        }
    };
    for (u32 i = 0; i < count; ++i)
        keep(data[i]);
    for (u64 j = 0; j < self.binding_count; ++j) {
        if (!matched[j])
            self.ReleaseHandle(self.bindings[j].handle);
        self.bindings[j] = UnkBinding_l1ea1e8();
    }
    self.binding_count = kept_count;
    for (u64 i = 0; i < self.binding_count; ++i)
        self.bindings[i] = kept[i];
}
