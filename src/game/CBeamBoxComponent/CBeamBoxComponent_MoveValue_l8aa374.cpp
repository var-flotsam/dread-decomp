// CBeamBoxComponent's unit (tools/tu_map.py unit 1355): moves the (index, entry) pair an iterator value holds
// or refers to into another, for an array of callback sets each with a string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/UnkCallbackBase.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;

// A string id whose move releases the old string, then takes the other's and leaves it the empty
// string of the pool it last loaded.
struct UnkMovedStrId_l8aa374 : CStrId {
    void Take(UnkMovedStrId_l8aa374& other) {
        StringPool* pool = g_string_pool;
        if (pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
        data = other.data;
        other.data = &pool->empty;
    }
};

// A callback set with the refcounted owner it belongs to.
struct UnkCallbackSet_l8aa374 : UnkCallbackBase {
    virtual void vf8();
    base::CountedRef owner;

    UnkCallbackSet_l8aa374& operator=(UnkCallbackSet_l8aa374&& other) {
        fn_710031d208(&owner, &other.owner);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
        other.field_0x30 = 0;
        fn_7100ad3588(&other.callbacks);
        if (base::RefCounted* p = other.owner.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            other.owner.ptr = nullptr;
        }
        return *this;
    }
};

struct UnkEntry_l8aa374 {
    UnkCallbackSet_l8aa374 set;
    UnkMovedStrId_l8aa374 id;
};

using UnkEntryValue_l8aa374 = base::UnkIterValue<UnkEntry_l8aa374, u32>;

UnkEntryValue_l8aa374* fn_71008aa374(UnkEntryValue_l8aa374* self, UnkEntryValue_l8aa374* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        UnkEntry_l8aa374& src = other->value.element;
        UnkEntry_l8aa374& dst = self->Element();
        dst.set = static_cast<UnkCallbackSet_l8aa374&&>(src.set);
        dst.id.Take(src.id);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        UnkEntry_l8aa374& src = *other->ref.element;
        UnkEntry_l8aa374& dst = self->Element();
        dst.set = static_cast<UnkCallbackSet_l8aa374&&>(src.set);
        dst.id.Take(src.id);
    }
    return self;
}
