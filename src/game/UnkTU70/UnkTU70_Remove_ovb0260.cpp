// Unit 70: removing an entry from a pair of parallel arrays (24-byte values and their string ids): the
// entry's value is destroyed and its id released, the last entry takes its place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;

// Removes the entry in `slot`: its value destroyed and its id released, the last entry moved into its
// place. Returns the slot.
UnkReflValue* fn_7100093a50(UnkPropertyArrays* self, UnkReflValue* slot) {
    UnkReflValue* values = static_cast<UnkReflValue*>(self->values);
    u32 i = slot - values;
    fn_71000a1c60(&values[i]);
    self->ids[i].Reset();
    u32 last = self->count - 1;
    if (last != i) {
        values = static_cast<UnkReflValue*>(self->values);
        fn_71000a179c(&values[i], &values[last]);
        fn_71000a1c60(&static_cast<UnkReflValue*>(self->values)[self->count - 1]);
        CStrId* ids = self->ids;
        last = self->count - 1;
        __builtin_memcpy(&ids[i], &ids[last], sizeof(CStrId));
        base::global::StringPoolEntry* empty = &g_string_pool->empty;
        ids[last].data = empty;
        self->ids[self->count - 1].Reset();
    }
    --self->count;
    return &static_cast<UnkReflValue*>(self->values)[i];
}
