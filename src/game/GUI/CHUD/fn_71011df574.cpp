// Copies of fn_7100eaf85c (src/game_aca57c/fn_7100ad17ec.cpp), which the binary
// repeats at other addresses: fn_71011df574.
// Equality of two iterator values over 0x80-byte records keyed by a word (base::UnkIterValue's
// layout, the state at 0x88): the keys are compared, then the records by their word at 8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "game/GUI/UnkAeionIdStorage.h"
#include "game/UnkIdWordPair.h"
#include "game/UnkRecord80.h"
#include "types.h"

using UnkRecord80IterValue = base::UnkIterValue<UnkRecord80, u32>;

// (base::operator== for iterator values, inlined.)
static inline bool Equal(const UnkRecord80IterValue* a, const UnkRecord80IterValue* b) {
    u32 ka = a->state == 2 ? *a->ref.index : a->value.index;
    u32 kb = b->state == 2 ? *b->ref.index : b->value.index;
    if (ka != kb)
        return false;
    const UnkRecord80* x = a->state == 2 ? a->ref.element : &a->value.element;
    const UnkRecord80* y = b->state == 2 ? b->ref.element : &b->value.element;
    return x->field_0x8 == y->field_0x8;
}

// Free of an array (base::global::CRntVector's layout) of string ids paired with a word: each id is
// released (and left as the empty id) before the array is freed.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"

using base::global::StringPoolEntry;
using base::global::StringPool;


template <class T>
static inline void Clear(base::global::CRntVector<T>* self) {
    if (self->data) {
        for (u64 i = 0; i < self->count; ++i)
            self->data[i].~T();
        self->count = 0;
        self->allocator->Free(self->data);
        self->capacity = 0;
    }
}

// Clang 9, the matching compiler, ignores the asm label on the destructor and emits its mangled
// symbol, so this alias gives the definition the address's name; a newer Clang (the port's) names
// the definition by its label.
#if defined(__clang__) && __clang_major__ <= 9
void fn_71011df574(UnkAeionIdStorage_l1df1b0*) __attribute__((alias("_ZN25UnkAeionIdStorage_l1df1b0D2Ev")));
#endif

UnkAeionIdStorage_l1df1b0::~UnkAeionIdStorage_l1df1b0() {
    Clear(reinterpret_cast<base::global::CRntVector<UnkIdWordPair>*>(array));
}

// The same for an array of 0x18-byte records led by a path id, after a word, in another unit.
struct UnkPathIdRecord_0x18 {
    UnkPathIdTwoStep path;
    u64 field_0x8;
    u64 field_0x10;
};

struct UnkWordPathIdRecords {
    u64 field_0x0;
    base::global::CRntVector<UnkPathIdRecord_0x18> records;  // 0x8
};

void fn_7100ffc598(UnkWordPathIdRecords* self) { Clear(&self->records); }

