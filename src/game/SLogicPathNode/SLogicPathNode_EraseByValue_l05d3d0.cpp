// SLogicPathNode unit: reflected setter that reads an index out of a value holder and erases that element of an
// array of 0x20-byte polymorphic path points (destroy it, move the later ones down one), answering a status
// {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CTypedValue.h"
#include "game/SLogicPathNode.h"
#include "game/UnkPathPointVec.h"
#include "types.h"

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

static inline base::reflection::CTypedValue EraseByValue(UnkPathOwner* owner, UnkValueHolder_l05d3d0* const* value) {
    UnkValueHolder_l05d3d0* v = *value;
    UnkPathPointVec* array = owner->array;
    const u8* data = (v->mode == 1 || v->type->size >= 9) ? v->data : reinterpret_cast<const u8*>(v);
    EraseAt(array, *reinterpret_cast<const u32*>(data));
    base::reflection::CTypedValue status;
    status.data = nullptr;
    status.type = nullptr;
    status.alloc_flags = 2;
    status.by_reference = 1;
    return status;
}

base::reflection::CTypedValue fn_710105d3d0(void* context, UnkPathOwner* owner, UnkValueHolder_l05d3d0* const* value) {
    return EraseByValue(owner, value);
}

// A second setter of the same kind, for another array of path points: the same code.
base::reflection::CTypedValue fn_710105d4d0(void* context, UnkPathOwner* owner, UnkValueHolder_l05d3d0* const* value) {
    return EraseByValue(owner, value);
}
