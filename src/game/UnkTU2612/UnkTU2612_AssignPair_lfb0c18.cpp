// Unit 2612: assignment of a pair of a 64-bit value and a string id (held in place or by
// reference, state 2) from another such pair.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkStrId2612 {
    base::global::StringPoolEntry* data;

    UnkStrId2612& operator=(const UnkStrId2612& other) {
        using base::global::StringPoolEntry;
        using base::global::StringPool;
        if (data != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = g_string_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }
};

template <class X, class Y>
struct UnkPairRef2612 {
    union {
        struct {
            X x;
            Y y;
        } values;
        struct {
            X* x;
            Y* y;
        } refs;
    };
    s32 state;

    X& GetX() { return state == 2 ? *refs.x : values.x; }
    Y& GetY() { return state == 2 ? *refs.y : values.y; }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkPairRef2612<u64, UnkStrId2612>* fn_7100fb0c18(UnkPairRef2612<u64, UnkStrId2612>* self, UnkPairRef2612<u64, UnkStrId2612>* other) {
    if (self != other) {
        self->GetX() = other->GetX();
        self->GetY() = other->GetY();
    }
    return self;
}
