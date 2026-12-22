// CDredhedDiveAttack's unit: whether the id the owner's animation component holds under the usual track
// kind is one of the two dive ids. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

// A copied string id whose destructor does not test for a null id.
struct UnkDredhedId_l4e5d74 {
    StringPoolEntry* data;
    UnkDredhedId_l4e5d74(StringPoolEntry* d) : data(d) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkDredhedId_l4e5d74() {
        if (StringPool* pool = g_string_pool) {
            if (data != &pool->empty && --data->ref_count == 0)
                StringPool_Release(pool, data);
        }
    }
    u64 Hash() const { return data->Key(); }
};

struct UnkDredhedOwner_l4e5d74 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;
};

struct UnkDredhedDiveAttack_l4e5d74 {
    u8 pad_0x0[0x8];
    UnkDredhedOwner_l4e5d74* owner;
};

bool fn_71004e5d74(UnkDredhedDiveAttack_l4e5d74* self) {
    if (UnkAnimationComponent* anim = self->owner->field_0x220) {
        UnkDredhedId_l4e5d74 id(fn_7101177ae8(anim, 0xf4061ff25a2163d6)->data);
        u64 hash = id.Hash();
        if (hash == 0x3449ef4cb8152ea6 || hash == 0x80486e0c85027bfd)
            return true;
    }
    return false;
}
