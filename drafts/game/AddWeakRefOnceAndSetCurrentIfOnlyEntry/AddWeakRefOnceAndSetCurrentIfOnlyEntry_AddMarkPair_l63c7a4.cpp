// Unit 958 of tools/tu_map.py: adds a pair of ownerless marks mirrored around the vertical axis to a
// mark list, at the given angle and distance. Names and layouts are placeholders.
#include <math.h>

#include "game/UnkTU958.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkMark_b256 {
    u32 field_0x8, field_0xc, field_0x10;
    f32 x, y, z;
    WeakHandle* handle;  // 0x20
    u8 flag;                // 0x28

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

struct UnkPoint_c7a4 {
    f32 v[3];

    UnkPoint_c7a4(f32 x, f32 y, f32 z) {
        v[0] = x;
        v[1] = y;
        v[2] = z;
    }
    UnkPoint_c7a4(const UnkPoint_c7a4& o) : UnkPoint_c7a4(o.v[0], o.v[1], o.v[2]) {}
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

    UnkMark_b256* Get() { return reinterpret_cast<UnkMark_b256*>(storage); }
    UnkBuiltMark_c7a4(const f32* v, WeakHandle** owner) { fn_710063c934(Get(), v, owner, 1); }
    ~UnkBuiltMark_c7a4() { Get()->UnkMark_b256::~UnkMark_b256(); }
};

inline void AddMark(UnkMarkArray_b256* marks, UnkPoint_c7a4 position, UnkOwnerRef_c7a4 owner) {
    UnkBuiltMark_c7a4 mark(position.v, &owner.handle);
    fn_710063cc8c(marks, mark.Get());
}

void fn_710063c7a4(u8* registry, f32 angle, f32 distance) {
    UnkMarkHolder_c7a4* self = reinterpret_cast<UnkMarkHolder_c7a4*>(registry);
    if (self->disabled)
        return;
    const f32 radians = angle * 6.2831855f / 360.0f;
    const f32 s = sinf(radians);
    const f32 c = cosf(radians);
    const f32 dy = s * distance;
    const f32 dx = c * distance;
    AddMark(self->Marks(), UnkPoint_c7a4(dx, dy, 0.0f), UnkOwnerRef_c7a4());
    AddMark(self->Marks(), UnkPoint_c7a4(-dx, dy, 0.0f), UnkOwnerRef_c7a4());
}
