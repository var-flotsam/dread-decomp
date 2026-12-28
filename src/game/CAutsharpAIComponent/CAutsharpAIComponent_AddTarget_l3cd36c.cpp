// Unit 572 (CAutsharpAIComponent): adds a target to the fixed list of 64 (u32 count at +0x8, 0x48-byte
// records from +0xc), then sorts the list by the comparator kept after it (+0x120c). Result: 1 added,
// 2 full, 3 added and now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "game/CAimComponent.h"
#include "types.h"

struct UnkEntry_71003cd6e0;
struct UnkCmp_71003cd6e0;
void fn_71003cd6e0(UnkEntry_71003cd6e0*, UnkEntry_71003cd6e0*, UnkCmp_71003cd6e0&);
s32 fn_71003cd4fc(const UnkCmp_71003cd6e0*, const UnkEntry_71003cd6e0&, const UnkEntry_71003cd6e0&);

typedef base::FixedVector<UnkAimTarget, 0x40> UnkTargetArray_l3cd36c;

// The comparator: a position and an axis.
struct UnkTargetOrder_l3cd36c {
    u32 words[6];

    UnkTargetOrder_l3cd36c(const UnkTargetOrder_l3cd36c& other) {
        for (u32 i = 0; i < 6; ++i)
            words[i] = other.words[i];
    }
    s32 operator()(const UnkAimTarget& a, const UnkAimTarget& b) const {
        return fn_71003cd4fc(reinterpret_cast<const UnkCmp_71003cd6e0*>(this),
                             reinterpret_cast<const UnkEntry_71003cd6e0&>(a),
                             reinterpret_cast<const UnkEntry_71003cd6e0&>(b));
    }
};

struct UnkTargetList_l3cd36c {
    void* vtable;
    UnkTargetArray_l3cd36c array;  // 0x8
    UnkTargetOrder_l3cd36c order;  // 0x120c
};
static_assert(__builtin_offsetof(UnkTargetList_l3cd36c, order) == 0x120c, "layout");

struct UnkAddResult_l3cd36c {
    s32 code;
    UnkAddResult_l3cd36c(s32 c) : code(c) {}
    UnkAddResult_l3cd36c(const UnkAddResult_l3cd36c& other) : code(other.code) {}
};

static inline void PushBack(UnkTargetArray_l3cd36c& array, const UnkAimTarget& target) {
    new (&array.storage[array.count * sizeof(UnkAimTarget)]) UnkAimTarget(target);
    ++array.count;
}

static inline UnkAddResult_l3cd36c Add(UnkTargetList_l3cd36c* self, const UnkAimTarget& target) {
    s32 room = 0x40 - self->array.count;
    if (room <= 0) {
        u32 index = self->array.count - 1;
        UnkAddResult_l3cd36c result(2);
        const UnkAimTarget& last = self->array.items()[index];
        // Faithful: the original copies the last record over the one at count - 1, which is itself.
        if (self->order(target, last)) {
            UnkAimTarget& back = self->array.items()[self->array.count - 1];
            if (&last != &back)
                back = last;
        }
        return result;
    }
    PushBack(self->array, target);
    return UnkAddResult_l3cd36c(room == 1 ? 3 : 1);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkAddResult_l3cd36c fn_71003cd36c(UnkTargetList_l3cd36c* self, const UnkAimTarget* target) {
    UnkAddResult_l3cd36c result = Add(self, *target);
    UnkAimTarget* begin = self->array.items();
    UnkAimTarget* end = begin + self->array.count;
    UnkTargetOrder_l3cd36c order = self->order;
    fn_71003cd6e0(reinterpret_cast<UnkEntry_71003cd6e0*>(begin), reinterpret_cast<UnkEntry_71003cd6e0*>(end),
                  reinterpret_cast<UnkCmp_71003cd6e0&>(order));
    return result;
}
