// Unit 811 (CEmmyAIComponent hint): appends a copy of a 0x48-byte record (copied by fn_7100331c7c) to a
// fixed list of eight, then sorts the list (std::sort, fn_7100566930). Result: 1 added, 2 full, 3 added and
// now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityShinespark.h"
#include "game/UnkVisitResult_b0040.h"
#include "types.h"

#include <new>

struct UnkEntry_7100566930;
struct UnkCmp_7100566930;
void fn_7100566930(UnkEntry_7100566930*, UnkEntry_7100566930*, UnkCmp_7100566930&);

#pragma pack(push, 4)
struct UnkHit_l5668a8 {
    u64 unk_0x0[9];
    UnkHit_l5668a8(const UnkHit_l5668a8& other) { fn_7100331c7c(this, &other); }
};
#pragma pack(pop)
static_assert(sizeof(UnkHit_l5668a8) == 0x48, "UnkHit_l5668a8 layout");

struct UnkHitOrder_l5668a8 {};

// A fixed-capacity list: a count, then room for N elements.
template <typename T, int N>
struct UnkFixedList_l5668a8 {
    u32 count;
    u8 storage[N * sizeof(T)];

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }

    // Copies the element in when there is room: 1 added, 2 full, 3 added and now full.
    UnkVisitResult_b0040 Add(const T& value) {
        s32 room = N - count;
        if (room <= 0) {
            return UnkVisitResult_b0040(2);
        }
        new (&begin()[count]) T(value);
        ++count;
        return UnkVisitResult_b0040(room == 1 ? 3 : 1);
    }
};

struct UnkHitList_l5668a8 {
    u8 pad_0x0[0x8];
    UnkFixedList_l5668a8<UnkHit_l5668a8, 8> hits;  // 0x8
};

// Sorts with a copy of the comparator, as std::sort takes it.
static inline void Sort(UnkHit_l5668a8* first, UnkHit_l5668a8* last, UnkHitOrder_l5668a8 order) {
    fn_7100566930(reinterpret_cast<UnkEntry_7100566930*>(first), reinterpret_cast<UnkEntry_7100566930*>(last),
                  reinterpret_cast<UnkCmp_7100566930&>(order));
}

UnkVisitResult_b0040 fn_71005668a8(UnkHitList_l5668a8* self, const UnkHit_l5668a8& hit) {
    UnkVisitResult_b0040 result = self->hits.Add(hit);
    Sort(self->hits.begin(), self->hits.end(), UnkHitOrder_l5668a8());
    return result;
}
