// Unit 958 of tools/tu_map.py: adds a pair of marks mirrored around the vertical axis to a mark list.
// Names and layouts are placeholders.
#include <math.h>

#include "game/UnkTU958.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkMark_b256 {
    u32 field_0x8, field_0xc, field_0x10;
    f32 x, y, z;
    WeakHandle* handle;  // 0x20
    u8 flag;             // 0x28

    UnkMark_b256(const f32* v, bool f) : field_0x8(0), field_0xc(0), field_0x10(0), x(v[0]), y(v[1]), z(v[2]), handle(nullptr), flag(f) {}
    UnkMark_b256(const UnkMark_b256& o)
        : field_0x8(o.field_0x8), field_0xc(o.field_0xc), field_0x10(o.field_0x10), x(o.x), y(o.y), z(o.z), handle(nullptr) {
        AssignRef(&handle, o.handle);
        __builtin_memcpy(&flag, &o.flag, 1);
    }
    virtual ~UnkMark_b256() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

struct UnkMarkArray_b256;
void fn_710063cc8c(UnkMarkArray_b256* self, const UnkMark_b256* value);
void fn_710063c934(UnkMark_b256* self, const f32* v, WeakHandle** owner, u32 flag);

struct UnkMarkHolder_c7a4 {
    u8 pad_0x0[8];
    u8 marks[0xa8];  // 0x8
    u8 disabled;     // 0xb0

    UnkMarkArray_b256* Marks() { return reinterpret_cast<UnkMarkArray_b256*>(marks); }
};

struct UnkOwnerRef_c7a4 {
    WeakHandle* handle = nullptr;
    ~UnkOwnerRef_c7a4() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// A mark built by fn_710063c934 in place.
struct UnkBuiltMark_c7a4 {
    alignas(UnkMark_b256) u8 storage[sizeof(UnkMark_b256)];
    UnkMark_b256* get() { return reinterpret_cast<UnkMark_b256*>(storage); }
    UnkBuiltMark_c7a4(const f32* v, WeakHandle** owner) { fn_710063c934(get(), v, owner, 1); }
    ~UnkBuiltMark_c7a4() { get()->~UnkMark_b256(); }
};

void fn_710063c7a4(f32 angle, f32 scale, UnkMarkHolder_c7a4* self) {
    if (self->disabled)
        return;
    f32 rad = angle * 6.2831855f / 360.0f;
    f32 s = sinf(rad);
    f32 c = cosf(rad);
    f32 dx = c * scale;
    f32 dy = s * scale;
    {
        f32 v[3] = {dx, dy, 0.0f};
        UnkOwnerRef_c7a4 owner;
        UnkBuiltMark_c7a4 mark(v, &owner.handle);
        fn_710063cc8c(self->Marks(), mark.get());
    }
    {
        f32 v[3] = {-dx, dy, 0.0f};
        UnkOwnerRef_c7a4 owner;
        UnkBuiltMark_c7a4 mark(v, &owner.handle);
        fn_710063cc8c(self->Marks(), mark.get());
    }
}
