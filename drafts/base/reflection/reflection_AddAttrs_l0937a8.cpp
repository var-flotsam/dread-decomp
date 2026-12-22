// base::reflection's unit (tools/tu_map.py unit 70): adds another element's attributes to these, each one
// replacing a value already held under its key. Names and layouts are placeholders.
#include <new>

#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::Attributes;
using base::reflection::CType;
using base::reflection::UnkReflValue;

// Removes the entry whose value is `slot`.
void* fn_7100093a50(char* self, void* slot);

struct UnkAttrValue_l0937a8 : UnkReflValue {
    ~UnkAttrValue_l0937a8() { fn_71000a1c60(this); }

    // Where the value is: in `data` itself when its type fits in 8 bytes and it is owned.
    const void* Address() const {
        if (!type)
            return nullptr;
        return by_reference == 1 || type->m_size > 8 ? data : this;
    }
};

// The layout of Attributes: values and their keys side by side.
struct UnkAttrArrays_l0937a8 {
    UnkAttrValue_l0937a8* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;

    UnkAttrValue_l0937a8* End() { return &values[count]; }

    UnkAttrValue_l0937a8* Find(const base::UnkIterValue<UnkAttrValue_l0937a8, CStrId>& entry) {
        if (count != 0) {
            base::global::StringPoolEntry* name = entry.Index().data;
            for (u64 i = 0; i < count; ++i)
                if (keys[i].data == name)
                    return &values[i];
        }
        return End();
    }

    void Add(const CStrId& key, const UnkAttrValue_l0937a8& value) {
        if (count == capacity)
            fn_7100093dd0(reinterpret_cast<UnkPropertyArrays*>(this), step + count);
        new (&keys[count]) CStrId(key);
        UnkAttrValue_l0937a8* dst = &values[count];
        dst->data = nullptr;
        dst->type = nullptr;
        dst->kind = value.kind;
        fn_71000a18d4(dst, value.type, value.Address(), 0);
        ++count;
    }
};

void fn_71000937a8(Attributes* self_, const Attributes* other_) {
    auto* self = reinterpret_cast<UnkAttrArrays_l0937a8*>(self_);
    auto* other = reinterpret_cast<const UnkAttrArrays_l0937a8*>(other_);
    base::UnkIterValue<UnkAttrValue_l0937a8, CStrId> end;
    base::UnkIterValue<UnkAttrValue_l0937a8, CStrId> it;
    end.SetRef(&other->keys[other->count], &other->values[other->count]);
    it.SetRef(other->keys, other->values);
    for (; it.ref.index != end.ref.index; ++it.ref.index, ++it.ref.element) {
        UnkAttrValue_l0937a8* slot = self->Find(it);
        if (slot != self->End())
            fn_7100093a50(reinterpret_cast<char*>(self), slot);
        self->Add(it.Index(), it.Element());
    }
}
