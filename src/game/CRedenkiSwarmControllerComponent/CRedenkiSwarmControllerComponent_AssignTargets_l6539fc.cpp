// CRedenkiSwarmControllerComponent's unit (977): assigns swarm members to target points by an auction.
// Every member bids for the target whose value to it less the target's price is highest; a displaced member
// is queued again. Members left over take the target of the highest value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::global::CRntVector;

struct UnkParent_71007455dc;

// The "no owner" index.
extern u32 g_unk_7101a5aee4;

struct UnkClone_fn_710065b7f4;
extern template void base::refl_ResizeSubVecs(
    base::global::CRntVector<base::UnkCloneSubVec<UnkClone_fn_710065b7f4>>*, u32);
extern template unsigned int& base::global::CRntVector<unsigned int>::GrowAt(u32);

// A target's current price and the member holding it.
namespace {
struct UnkTargetClaim_l6539fc {
    f32 price = 0.0f;
    u32 owner = g_unk_7101a5aee4;
    ~UnkTargetClaim_l6539fc() {}
};
}  // namespace

// A queue of member indices, nodes from an allocator.
struct UnkIndexQueue_l6539fc {
    struct Node {
        u32 value;
        Node* next;
    };

    base::IAllocator* allocator = GetDefaultAllocator();
    Node* head = nullptr;
    Node* tail = nullptr;
    u32 count = 0;

    ~UnkIndexQueue_l6539fc() {
        for (Node* n = head; n;) {
            Node* next = n->next;
            allocator->Free(n);
            n = next;
        }
    }

    void PushBack(const u32& value) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, 0x13));
        if (!n)
            return;
        n->value = value;
        n->next = nullptr;
        if (count == 0) {
            head = n;
            tail = n;
            count = 1;
        } else {
            tail->next = n;
            tail = n;
            n->next = nullptr;
            ++count;
        }
    }

    u32 PopFront() {
        u32 value = head->value;
        if (head) {
            Node* next = head->next;
            allocator->Free(head);
            if (--count == 0)
                tail = next;
            head = next;
        }
        return value;
    }
};

// What the targets are worth to a member, one per target; frees its array.
struct UnkValueRow_l6539fc : CRntVector<f32> {
    UnkValueRow_l6539fc(UnkValueRow_l6539fc&&) = default;
    ~UnkValueRow_l6539fc() { Free(); }
};
using UnkValueTable_l6539fc = CRntVector<UnkValueRow_l6539fc>;

// fn_710065b7f4: resizes the table to `n` rows.
inline void ResizeRows_l6539fc(UnkValueTable_l6539fc& rows, u32 n) {
    base::refl_ResizeSubVecs(
        reinterpret_cast<base::global::CRntVector<base::UnkCloneSubVec<UnkClone_fn_710065b7f4>>*>(&rows), n);
}

// The row at `i`, growing the table to it.
inline UnkValueRow_l6539fc& RowAt_l6539fc(UnkValueTable_l6539fc& rows, u32 i) {
    if (rows.grow_on_access && rows.count <= i) {
        if (rows.capacity <= i && rows.step != 0) {
            u32 grown = (i / rows.step + 1) * rows.step;
            rows.Reserve(grown);
        }
        ResizeRows_l6539fc(rows, i + 1);
    }
    return rows.data[i];
}

inline UnkValueRow_l6539fc& LastRow_l6539fc(UnkValueTable_l6539fc& rows) {
    u32 n = rows.count;
    UnkValueRow_l6539fc* end = &rows.data[n];
    return n ? end[-1] : *end;
}

// Resizes the array to `n` elements: value-initialised new ones, or the ones past the end destroyed.
template <class T>
inline void Resize_l6539fc(CRntVector<T>& array, u32 n) {
    if (array.count < n) {
        array.Reserve(n);
        if constexpr (__is_trivially_copyable(T)) {
            __builtin_memset(&array.data[array.count], 0, (u64)(n - array.count) * sizeof(T));
        } else {
            for (u32 i = array.count; i < n; ++i)
                new (&array.data[i]) T();
        }
        array.count = n;
    } else if (array.count > n) {
        array.Truncate(n);
    }
}

CRntVector<u32> fn_71006539fc(void* self, const CRntVector<UnkParent_71007455dc*>& members,
                              const CRntVector<base::math::CVector3D>& targets,
                              f32 (*evaluate)(const UnkVec3Result&, const base::math::CVector3D&)) {
    u32 targetCount = targets.count;
    UnkIndexQueue_l6539fc queue;
    UnkValueTable_l6539fc table(0xf);

    // Queue every member and fill its row of values.
    u32 memberCount = members.count;
    for (u32 i = 0; i < memberCount; ++i) {
        queue.PushBack(i);
        UnkVec3Result pos = fn_7100745e24(members.data[i]);
        ResizeRows_l6539fc(table, table.count + 1);
        UnkValueRow_l6539fc& row = LastRow_l6539fc(table);
        for (u32 j = 0; j < targetCount; ++j)
            row.PushBack(evaluate(pos, targets.data[j]));
    }

    CRntVector<UnkTargetClaim_l6539fc> claims(0xf);
    Resize_l6539fc(claims, targetCount);

    // Bid until only the members that cannot get a target are left.
    u32 spare = memberCount < targetCount ? 0 : memberCount - targetCount;
    const f32 increment = 1.0f / ((f32)targetCount + 1.0f);
    while (queue.count > spare) {
        u32 member = queue.PopFront();
        UnkValueRow_l6539fc& row = RowAt_l6539fc(table, member);
        f32 best = row.data[0] - claims.GrowAt(0).price;
        u32 bestTarget = 0;
        for (u32 k = 1; k < targetCount; ++k) {
            f32 value = row.data[k] - claims.GrowAt(k).price;
            if (value > best) {
                best = value;
                bestTarget = k;
            }
        }
        if (best >= 0.0f) {
            UnkTargetClaim_l6539fc& claim = claims.GrowAt(bestTarget);
            if (claim.owner != g_unk_7101a5aee4)
                queue.PushBack(claim.owner);
            claim.owner = member;
            claim.price += increment;
        }
    }

    CRntVector<u32> result(0xf);
    Resize_l6539fc(result, memberCount);
    for (u32 j = 0; j < targetCount; ++j)
        result.GrowAt(claims.GrowAt(j).owner) = j;

    // The members left over take the target that is worth most to them.
    for (u32 r = 0; r < spare; ++r) {
        if (queue.count == 0)
            continue;
        u32 member = queue.PopFront();
        UnkValueRow_l6539fc& row = RowAt_l6539fc(table, member);
        u32 bestTarget = 0;
        if (targetCount >= 2) {
            f32 best = row.data[0];
            for (u32 k = 1; k < targetCount; ++k) {
                if (row.data[k] > best) {
                    best = row.data[k];
                    bestTarget = k;
                }
            }
        }
        result.GrowAt(member) = bestTarget;
    }

    claims.Free();
    table.Free();
    return result;
}
