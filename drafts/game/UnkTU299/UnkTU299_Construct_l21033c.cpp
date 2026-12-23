// Unit 299: constructor of a 0x138-byte scene content object: six pointer arrays with room for 0x80 entries,
// an auxiliary object, a render object and three optional helpers. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

extern char g_unk_7101a1fff8[];

struct UnkAuxObject_b0247;
struct UnkRenderOwner_1d948c;
struct UnkStruct_0x178;
struct UnkTU264Object;
struct UnkHolder_b0247;
struct UnkTU265Object;
void fn_710020e93c(UnkAuxObject_b0247* self);
void fn_71001d948c(UnkRenderOwner_1d948c* self, u32 value, bool flag);
void fn_71001e83cc(UnkStruct_0x178* self, u32 id, bool flag);
void fn_71001e5284(UnkTU264Object* self);
void fn_71001e74bc(UnkHolder_b0247* self);
void fn_71001e659c(UnkTU265Object* self);

namespace {

// A pointer array that starts with room for 0x80 entries.
struct UnkArray_l21033c : base::global::CRntVector<void*> {
    UnkArray_l21033c() : CRntVector(0x38, 0x20) { Reserve(0x80); }
};

struct UnkContent_l21033c {
    UnkContent_l21033c(u32 id, bool large, bool with_helpers);

    void* vtable = g_unk_7101a1fff8 + 0x10;
    void* field_0x8 = nullptr;
    UnkAuxObject_b0247* aux;                // 0x10
    u32 id;                                 // 0x18
    void* render;                           // 0x20
    UnkArray_l21033c field_0x28;
    UnkArray_l21033c field_0x50;
    UnkArray_l21033c field_0x78;
    UnkArray_l21033c field_0xa0;
    UnkArray_l21033c field_0xc8;
    UnkArray_l21033c field_0xf0;
    bool has_helpers;                       // 0x118
    UnkHolder_b0247* field_0x120 = nullptr;
    UnkTU264Object* field_0x128 = nullptr;
    UnkTU265Object* field_0x130 = nullptr;
};
static_assert(sizeof(UnkContent_l21033c) == 0x138, "content layout");

UnkContent_l21033c::UnkContent_l21033c(u32 id, bool large, bool with_helpers)
    : id(id), has_helpers(with_helpers) {
    auto* new_aux = static_cast<UnkAuxObject_b0247*>(AllocateObject(0x10, 0x38));
    fn_710020e93c(new_aux);
    aux = new_aux;

    if (large) {
        auto* owner = static_cast<UnkRenderOwner_1d948c*>(AllocateObject(0xae58, 0x38));
        fn_71001d948c(owner, id, true);
        render = owner;
    } else {
        auto* owner = static_cast<UnkStruct_0x178*>(AllocateObject(0x178, 0x38));
        fn_71001e83cc(owner, id, true);
        render = owner;
    }

    if (has_helpers) {
        auto* second = static_cast<UnkTU264Object*>(AllocateObject(0x130, 8));
        fn_71001e5284(second);
        field_0x128 = second;
        auto* first = static_cast<UnkHolder_b0247*>(AllocateObject(0x140, 8));
        fn_71001e74bc(first);
        field_0x120 = first;
        auto* third = static_cast<UnkTU265Object*>(AllocateObject(0x188, 8));
        fn_71001e659c(third);
        field_0x130 = third;
    }
}

}  // namespace

void fn_710021033c(void* self, u32 id, bool a, bool b) {
    new (self) UnkContent_l21033c(id, a, b);
}
