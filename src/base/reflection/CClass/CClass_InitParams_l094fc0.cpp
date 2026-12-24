// base::reflection::CClass's unit (72): for each type of the owner's vector, appends the next given value when it has a
// type; otherwise appends an empty value and the type and, when the owner's slot 0x60 gives more than 0, a copy of
// the property arrays its slot 0x50 gives for the index. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "types.h"

using base::global::CRntVector;
using base::reflection::CType;
using base::reflection::UnkReflValue;

void fn_7100095d68(UnkPropertyArrays* self, const UnkPropertyArrays* other);
void fn_7100094fc0(void* self, void* owner, void* x2);

namespace unk_l094fc0 {
struct UnkArgValue : UnkReflValue {
    UnkArgValue() {
        data = nullptr;
        type = nullptr;
        kind = 2;
        by_reference = 1;
    }
    UnkArgValue(const UnkArgValue& other) { fn_71000a179c(this, &other); }
    ~UnkArgValue() { fn_71000a1c60(this); }
};

struct UnkProperties_l094fc0;

struct UnkOwner_l094fc0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual const UnkProperties_l094fc0* vf_0x50(u32 index);
    virtual void vf_0x58();
    virtual s32 vf_0x60();
    CRntVector<const CType*> types;
};

struct UnkSelf_l094fc0 {
    void* vtable;
    CRntVector<const CType*> types;
    u8 pad_0x30[0xc0 - 0x30];
    CRntVector<UnkArgValue> values;
    UnkReflValue field_0xe8;
    CRntVector<void*> field_0x100;
};
static_assert(__builtin_offsetof(UnkSelf_l094fc0, field_0x100) == 0x100, "layout");

struct UnkValueList {
    UnkArgValue* data;
    u32 count;
};

}

static inline void AppendValue(CRntVector<unk_l094fc0::UnkArgValue>& values,
                               const unk_l094fc0::UnkArgValue& value) {
    u32 n = values.count;
    u32 new_capacity = values.capacity;
    if (new_capacity <= n && values.step != 0)
        new_capacity = (n / values.step + 1) * values.step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    values.Reserve(new_capacity);
    new (&values.data[values.count]) unk_l094fc0::UnkArgValue(value);
    ++values.count;
}

using namespace unk_l094fc0;

namespace {
struct UnkPropertyArraysCopy : UnkPropertyArrays {
    UnkPropertyArraysCopy(const UnkPropertyArraysCopy& other) { fn_7100095d68(this, &other); }
};

struct UnkPropertyTail {
    const CType* field_0x0;
    u32 field_0x8;

    UnkPropertyTail() : field_0x0(nullptr), field_0x8(0) {}
    UnkPropertyTail(const UnkPropertyTail& other) = default;
};

struct UnkOwnedProperties : UnkPropertyArraysCopy, UnkPropertyTail {
    UnkOwnedProperties(const UnkOwnedProperties& other) : UnkPropertyArraysCopy(other), UnkPropertyTail(other) {}
    ~UnkOwnedProperties() {
        if (ids)
            for (u64 i = 0; i < count; ++i)
                ids[i].~CStrId();
        if (values)
            for (u64 i = 0; i < count; ++i)
                static_cast<UnkArgValue*>(values)[i].~UnkArgValue();
        count = 0;
        if (ids)
            allocator->Free(ids);
        if (values)
            allocator->Free(values);
    }
};
static_assert(sizeof(UnkOwnedProperties) == 0x38, "layout");

}

void fn_7100094fc0(void* self_ptr, void* owner_ptr, void* args_ptr) {
    UnkSelf_l094fc0* self = static_cast<UnkSelf_l094fc0*>(self_ptr);
    UnkOwner_l094fc0* owner = static_cast<UnkOwner_l094fc0*>(owner_ptr);
    UnkValueList* args = static_cast<UnkValueList*>(args_ptr);

    CRntVector<const CType*> types(owner->types);
    self->values.Reserve(args->count);
    UnkArgValue* arg = args->data;
    const u32 given_count = args->count;
    const s32 value_0x60 = owner->vf_0x60();
    const UnkArgValue* const given_end = arg + given_count;
    u32 i = 0;
    for (const CType* type : types) {
        if (arg == given_end || !arg->type) {
            AppendValue(self->values, UnkArgValue());
            self->types.PushBack(type);
            if (value_0x60 > 0) {
                UnkOwnedProperties copy(*reinterpret_cast<const UnkOwnedProperties*>(owner->vf_0x50(i)));
                self->field_0x100.PushBack(&copy);
            }
        } else {
            AppendValue(self->values, *arg);
        }
        arg = arg == given_end ? arg : arg + 1;
        ++i;
    }
    types.Free();
}
