// SLogicPathNode unit: reflected setter that reads an index out of a value holder and erases that element of an
// array of 0x20-byte polymorphic path points (destroy it, move the later ones down one), answering a status
// {0, 0, 2, 1}. Names and layouts are placeholders.
#include "game/SLogicPathNode.h"
#include "types.h"

struct UnkPathPointE {
    void** vtable;
    u32 field_0x8;
    u32 field_0xc;
    u64 field_0x10;
    u32 field_0x18;
    u8 pad_0x1c[0x4];

    void Destroy() { reinterpret_cast<void (*)(UnkPathPointE*)>(vtable[1])(this); }
};

struct UnkPathPointVec {
    u8 pad_0x0[0x8];
    UnkPathPointE* data;
    u32 count;
};

struct UnkPathOwner {
    u8 pad_0x0[0x8];
    UnkPathPointVec* array;
};

struct UnkValueType_l05d3d0 {
    u8 pad_0x0[0x18];
    u64 size;
};

struct UnkValueHolder_l05d3d0 {
    u8* data;
    UnkValueType_l05d3d0* type;
    u8 pad_0x10[0x4];
    u32 mode;
    u32 inline_data;
};

struct UnkPathStatus {
    u64 field_0x0;
    u64 field_0x8;
    u32 field_0x10;
    u32 field_0x14;
};

static inline void EraseAt(UnkPathPointVec* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].Destroy();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkPathPointE* dst = &self->data[i];
        UnkPathPointE* src = dst + 1;
        dst->vtable = reinterpret_cast<void**>(g_unk_7101cac8f0 + 0x10);
        dst->field_0x8 = src->field_0x8;
        dst->field_0xc = src->field_0xc;
        dst->field_0x10 = src->field_0x10;
        dst->field_0x18 = src->field_0x18;
        (&self->data[i] + 1)->Destroy();
    }
    self->count = self->count - 1;
}

static inline UnkPathStatus EraseByValue(UnkPathOwner* owner, UnkValueHolder_l05d3d0* const* value) {
    UnkValueHolder_l05d3d0* v = *value;
    UnkPathPointVec* array = owner->array;
    const u8* data = (v->mode == 1 || v->type->size >= 9) ? v->data : reinterpret_cast<const u8*>(v);
    EraseAt(array, *reinterpret_cast<const u32*>(data));
    UnkPathStatus status;
    status.field_0x0 = 0;
    status.field_0x8 = 0;
    status.field_0x10 = 2;
    status.field_0x14 = 1;
    return status;
}

UnkPathStatus fn_710105d3d0(void* context, UnkPathOwner* owner, UnkValueHolder_l05d3d0* const* value) {
    return EraseByValue(owner, value);
}

// A second setter of the same kind, for another array of path points: the same code.
UnkPathStatus fn_710105d4d0(void* context, UnkPathOwner* owner, UnkValueHolder_l05d3d0* const* value) {
    return EraseByValue(owner, value);
}
