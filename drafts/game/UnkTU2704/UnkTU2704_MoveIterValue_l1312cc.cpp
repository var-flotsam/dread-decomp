// CSpawnPointComponent's unit (tools/tu_map.py unit 2704): move-constructs the cached (index, element) value of
// a callback set iterator, from a value or from a reference pair. Names and layouts are placeholders.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkSpawnSetBase_l1312cc {
    char* vtable;
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                         // 0x30

    UnkSpawnSetBase_l1312cc() : vtable(reinterpret_cast<char*>(g_unk_7101a20998) + 0x10), state(0) {}
};

struct UnkSpawnSet_l1312cc : UnkSpawnSetBase_l1312cc {
    base::CountedRef handle;  // 0x38

    UnkSpawnSet_l1312cc(UnkSpawnSet_l1312cc& other) {
        vtable = reinterpret_cast<char*>(g_unk_7101cb2880) + 0x10;
        handle.ptr = nullptr;
        handle.Set(other.handle.ptr);
        state = other.state;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
};

struct UnkSpawnIterValue_l1312cc {
    struct Value {
        u32 index;
        UnkSpawnSet_l1312cc element;  // 0x8
    };
    struct Ref {
        u32* index;
        UnkSpawnSet_l1312cc* element;
    };
    alignas(8) u8 storage[0x40 + 8];
    u32 state;  // 0x48

    UnkSpawnIterValue_l1312cc(UnkSpawnIterValue_l1312cc& other) : state(0) {
        Value* value = reinterpret_cast<Value*>(storage);
        if (other.state == 1) {
            state = 1;
            Value* from = reinterpret_cast<Value*>(other.storage);
            value->index = from->index;
            new (&value->element) UnkSpawnSet_l1312cc(from->element);
        } else if (other.state == 2) {
            state = 1;
            Ref* ref = reinterpret_cast<Ref*>(other.storage);
            UnkSpawnSet_l1312cc* element = ref->element;
            value->index = *ref->index;
            new (&value->element) UnkSpawnSet_l1312cc(*element);
        }
    }
};

void fn_71011312cc(UnkSpawnIterValue_l1312cc* self, UnkSpawnIterValue_l1312cc* other) {
    new (self) UnkSpawnIterValue_l1312cc(*other);
}
