// The CMinimapData unit (unit 2563): constructor of a record with an empty string id, a vtable
// pointer, four empty arrays and two empty bounding boxes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

struct UnkBounds_le50c98 {
    f32 min_x = 3.4028235e38f;
    f32 min_y = 3.4028235e38f;
    f32 max_x = -3.4028235e38f;
    f32 max_y = -3.4028235e38f;
};

struct UnkMinimapRecord_le50c98 {
    base::global::CStrId id;  // 0x0
    u32 field_0x8;
    void** vtable;  // 0x10
    base::global::CRntVector<void*> list_a;  // 0x18
    bool field_0x40;
    u32 field_0x44[6];
    u8 pad_0x5c[8];
    u32 field_0x64[4];
    base::global::CRntVector<void*> list_b;  // 0x78
    base::global::CRntVector<void*> list_c;  // 0xa0
    UnkBounds_le50c98 bounds_a;                        // 0xc8
    base::global::CRntVector<void*> list_d;  // 0xd8
    base::global::CRntVector<void*> list_e;  // 0x100
    UnkBounds_le50c98 bounds_b;                        // 0x128
};

// src/game/CMinimapData.cpp calls it on an untyped element.
// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100e50c98(void* record) {
    auto* self = static_cast<UnkMinimapRecord_le50c98*>(record);
    self->id.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->id.data = &g_string_pool->empty;
    self->field_0x8 = 0;
    self->vtable = g_unk_7101cac938 + 2;
    new (&self->list_a) base::global::CRntVector<void*>(0xf);
    self->field_0x40 = true;
    for (u32& v : self->field_0x44)
        v = 0;
    for (u32& v : self->field_0x64)
        v = 0;
    new (&self->list_b) base::global::CRntVector<void*>(0xf);
    new (&self->list_c) base::global::CRntVector<void*>(0xf);
    self->bounds_a.min_x = self->bounds_a.min_y = 3.4028235e38f;
    self->bounds_a.max_x = self->bounds_a.max_y = -3.4028235e38f;
    new (&self->list_d) base::global::CRntVector<void*>(0xf);
    new (&self->list_e) base::global::CRntVector<void*>(0xf);
    new (&self->bounds_b) UnkBounds_le50c98();
}
