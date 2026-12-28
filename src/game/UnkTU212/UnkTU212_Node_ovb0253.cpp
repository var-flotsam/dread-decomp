// Unit 212 (a node with a transform and an id list, no reliable name): its default and move
// constructors, and the refresh of its matrices from the parent's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

// Zeroed, then the diagonal set in reverse (the order the original stores).
static inline void SetIdentity(base::math::Matrix44* m) {
    for (u32 i = 0; i < 16; ++i)
        m->m[i] = 0.0f;
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

struct UnkNode_b0253 {
    u64 field_0x0;   // 0x0
    u64 field_0x8;   // 0x8
    u64 field_0x10;  // 0x10
    base::math::Matrix44 matrix;  // 0x18
    void* field_0x58;  // 0x58
    void* field_0x60;  // 0x60
    CStrId id;  // 0x68
    base::global::CRntVector<void*> list;  // 0x70
};
static_assert(__builtin_offsetof(UnkNode_b0253, id) == 0x68, "UnkNode_b0253 layout");
static_assert(__builtin_offsetof(UnkNode_b0253, list) == 0x70, "UnkNode_b0253 layout");
static_assert(sizeof(UnkNode_b0253) == 0x98, "UnkNode_b0253 layout");

void fn_7100194a9c(UnkNode_b0253* self) {
    self->field_0x0 = 0;
    self->field_0x8 = 0;
    self->field_0x10 = 0;
    SetIdentity(&self->matrix);
    self->field_0x58 = nullptr;
    self->field_0x60 = nullptr;
    self->id.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->id.data = &g_string_pool->empty;
    new (&self->list) base::global::CRntVector<void*>(10);
}

void fn_7100194ba4(UnkNode_b0253* self, UnkNode_b0253* other) {
    self->field_0x0 = other->field_0x0;
    self->field_0x8 = other->field_0x8;
    self->field_0x10 = other->field_0x10;
    SetIdentity(&self->matrix);
    self->field_0x58 = other->field_0x58;
    self->field_0x60 = other->field_0x60;
    self->id.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->id.data = &g_string_pool->empty;
    self->list.data = other->list.data;
    self->list.count = other->list.count;
    self->list.capacity = other->list.capacity;
    self->list.step = other->list.step;
    self->list.grow_on_access = other->list.grow_on_access;
    self->list.flags = other->list.flags;
    self->list.allocator = other->list.allocator;
    __builtin_memset(&other->list, 0, 0x10);
    __builtin_memset(&other->field_0x0, 0, 0x18);
    other->field_0x58 = nullptr;
    other->field_0x60 = nullptr;
}

struct UnkXformOwner_b0253 {
    u8 pad_0x0[0x18];
    base::math::Matrix44 matrix;  // 0x18
};

struct UnkXformNode_b0253 {
    UnkXformOwner_b0253* parent;  // 0x0
    u8 pad_0x8[0x8];
    const base::math::Matrix44* local;  // 0x10
    base::math::Matrix44 matrix;  // 0x18
    u8 pad_0x58[0x0];
    const base::math::Matrix44* other;  // 0x58
    base::math::Matrix44* out;  // 0x60
};
static_assert(__builtin_offsetof(UnkXformNode_b0253, out) == 0x60, "UnkXformNode_b0253 layout");

void fn_7100195114(UnkXformNode_b0253* self) {
    if (self->parent) {
        base::math::Matrix44 m = fn_71000127c8(self->parent->matrix, *self->local);
        base::math::CopyMatrix(&self->matrix, m);
    } else {
        base::math::CopyMatrix(&self->matrix, *self->local);
    }
    if (self->out) {
        base::math::Matrix44 m = fn_71000127c8(self->matrix, *self->other);
        base::math::CopyMatrix(self->out, m);
    }
}
