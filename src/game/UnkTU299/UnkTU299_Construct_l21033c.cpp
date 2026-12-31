// Unit 299: constructor of a 0x138-byte scene content object: six pointer arrays with room for 0x80 entries,
// an auxiliary object, a render object and three optional helpers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

extern char g_unk_7101a1fff8[];

struct UnkAuxObject_b0247;
struct UnkRenderOwner_1d948c;
struct UnkStruct_0x178;
struct UnkVectorLightPass_l1e5284;
struct UnkHolder_b0247;
struct UnkTU265Object;
struct UnkAuxObject_b0247;
void fn_710020e93c(UnkAuxObject_b0247* self);
void fn_71001d948c(UnkRenderOwner_1d948c* self, u32 value, bool flag);
void fn_71001e83cc(UnkStruct_0x178* self, u32 id, bool flag);
void fn_71001e5284(UnkVectorLightPass_l1e5284* self);
void fn_71001e74bc(UnkHolder_b0247* self);
void fn_71001e659c(UnkTU265Object* self);

// A pointer array that starts with room for 0x80 entries.
struct UnkArray_l21033c : base::global::CRntVector<void*> {
    UnkArray_l21033c() : CRntVector(0x38, 0x20) { Reserve(0x80); }
};

struct UnkContent_l21033c {
    void* vtable;
    void* field_0x8;
    UnkAuxObject_b0247* aux;  // 0x10
    u32 id;                   // 0x18
    void* render;             // 0x20
    UnkArray_l21033c arrays_a[2];  // 0x28
    UnkArray_l21033c arrays_b[2];  // 0x78
    UnkArray_l21033c field_0xc8;
    UnkArray_l21033c field_0xf0;
    bool with_helpers;            // 0x118
    UnkHolder_b0247* field_0x120;
    UnkVectorLightPass_l1e5284* field_0x128;
    UnkTU265Object* field_0x130;
};
static_assert(sizeof(UnkContent_l21033c) == 0x138, "content layout");

void fn_710021033c(UnkContent_l21033c* self, u32 id, bool large, bool with_helpers) {
    self->vtable = g_unk_7101a1fff8 + 0x10;
    self->field_0x8 = nullptr;
    self->id = id;
    new (&self->arrays_a[0]) UnkArray_l21033c;
    new (&self->arrays_a[1]) UnkArray_l21033c;
    new (&self->arrays_b[0]) UnkArray_l21033c;
    new (&self->arrays_b[1]) UnkArray_l21033c;
    new (&self->field_0xc8) UnkArray_l21033c;
    new (&self->field_0xf0) UnkArray_l21033c;
    self->with_helpers = with_helpers;
    self->field_0x120 = nullptr;
    self->field_0x128 = nullptr;
    self->field_0x130 = nullptr;
    auto* new_aux = static_cast<char*>(AllocateObject(0x10, 0x38));
    fn_710020e93c(reinterpret_cast<UnkAuxObject_b0247*>(new_aux));
    self->aux = reinterpret_cast<UnkAuxObject_b0247*>(new_aux);

    if (large) {
        auto* owner = static_cast<UnkRenderOwner_1d948c*>(AllocateObject(0xae58, 0x38));
        fn_71001d948c(owner, id, true);
        self->render = owner;
    } else {
        auto* owner = static_cast<UnkStruct_0x178*>(AllocateObject(0x178, 0x38));
        fn_71001e83cc(owner, id, true);
        self->render = owner;
    }

    if (self->with_helpers) {
        auto* second = static_cast<UnkVectorLightPass_l1e5284*>(AllocateObject(0x130, 8));
        fn_71001e5284(second);
        self->field_0x128 = second;
        auto* first = static_cast<UnkHolder_b0247*>(AllocateObject(0x140, 8));
        fn_71001e74bc(first);
        self->field_0x120 = first;
        auto* third = static_cast<UnkTU265Object*>(AllocateObject(0x188, 8));
        fn_71001e659c(third);
        self->field_0x130 = third;
    }
}
