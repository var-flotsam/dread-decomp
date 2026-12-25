// Unit 302: builds one subtree of a box tree in depth-first order. The node takes in the boxes of a range; a
// range of one becomes a leaf, a longer one is split at the mean of its centres along the axis they vary most on
// (as Bullet's quantised tree does) and both halves are built after the node.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkByAxis_7100213380.h"
#include "game/UnkPoolBox.h"
#include "game/UnkTU270.h"
#include "game/UnkTU301.h"
#include "game/UnkTU302.h"
#include "game/UnkTU307.h"
#include "../../game_s7/UnkIter.h"
#include "types.h"

using base::global::CRntVector;
using base::math::Vector3;

using UnkTree_l1ec378 = CRntVector<UnkTreeNode_ovb0254>;

struct UnkBoxSlot_b0247;
struct UnkUnit300Object_b65a1;

base::math::Vector3 fn_7100211a84(UnkUnit300Object_b65a1* self);
void fn_7100212438(UnkViewBox_b0247* self, UnkPoolBox* other);
void fn_710021257c(UnkPoolBox* self, UnkBoxSlot_b0247* const* first, UnkBoxSlot_b0247* const* last);
void fn_7100213380(UnkIter<UnkBoxQ_7100213380>, UnkIter<UnkBoxQ_7100213380>, UnkByAxis_7100213380&);

struct UnkCells_l212a80 {
    s32 min[3];
    s32 max[3];
};

// A box and its corners quantised to tenths. The box is kept as raw storage, as its base constructor is out of
// line and the vtable is set after it.
struct UnkCellBox_l212a80 {
    alignas(8) u8 storage[sizeof(UnkPoolBox)];
    UnkCells_l212a80 cells;  // 0x20

    UnkPoolBox* Box() { return reinterpret_cast<UnkPoolBox*>(storage); }
    const UnkPoolBox* Box() const { return reinterpret_cast<const UnkPoolBox*>(storage); }

    // Leaves the cells unset.
    UnkCellBox_l212a80(const Vector3& min, const Vector3& max) { fn_7100215dcc(Box(), &min, &max); }
    explicit UnkCellBox_l212a80(UnkCellBox_l212a80& other) {
        {
            Vector3 min = other.Box()->GetMin();
            Vector3 max = other.Box()->GetMax();
            fn_7100215dcc(Box(), &min, &max);
        }
        Quantise();
    }
    ~UnkCellBox_l212a80() { fn_7100215e1c(Box()); }
    UnkCellBox_l212a80& operator=(const UnkCellBox_l212a80& other) {
        Box()->min = other.Box()->min;
        Box()->max = other.Box()->max;
        cells = other.cells;
        return *this;
    }

    void Quantise() {
        UnkPoolBox* box = Box();
        *reinterpret_cast<const char**>(box) = g_unk_7101a20090 + 0x10;
        Vector3 min = box->GetMin();
        Vector3 max = box->GetMax();
        SetCells(min, max);
    }

    void SetCells(const Vector3& min, const Vector3& max) {
        cells.min[0] = (s32)(min.x * 10.0f);
        cells.min[1] = (s32)(min.y * 10.0f);
        cells.min[2] = (s32)(min.z * 10.0f);
        cells.max[0] = (s32)(max.x * 10.0f);
        cells.max[1] = (s32)(max.y * 10.0f);
        cells.max[2] = (s32)(max.z * 10.0f);
    }
};
static_assert(sizeof(UnkCellBox_l212a80) == 0x38, "layout");

// A node of the tree.
struct UnkNode_l212a80 {
    alignas(8) u8 storage[sizeof(UnkCellBox_l212a80)];
    u32 link;  // 0x38: for a leaf its entry, else the next node to visit when the box is missed

    UnkCellBox_l212a80& Cell() { return *reinterpret_cast<UnkCellBox_l212a80*>(storage); }
    const UnkCellBox_l212a80& Cell() const { return *reinterpret_cast<const UnkCellBox_l212a80*>(storage); }

    explicit UnkNode_l212a80(UnkCellBox_l212a80& box) {
        fn_7100212438(reinterpret_cast<UnkViewBox_b0247*>(this), box.Box());
    }
    explicit UnkNode_l212a80(UnkNode_l212a80& other) {
        new (storage) UnkCellBox_l212a80(other.Cell());
        link = other.link;
    }
    ~UnkNode_l212a80() { fn_7100215e1c(Cell().Box()); }
    UnkNode_l212a80& operator=(const UnkNode_l212a80& other) {
        Cell() = other.Cell();
        link = other.link;
        return *this;
    }
};
static_assert(sizeof(UnkNode_l212a80) == 0x40, "layout");

// Sets the cells of `box` and rebuilds `node` around it.
static inline void SetBox(UnkNode_l212a80& node, UnkCellBox_l212a80&& cell_box) {
    UnkPoolBox* box = cell_box.Box();
    *reinterpret_cast<const char**>(box) = g_unk_7101a20090 + 0x10;
    const Vector3 min = box->GetMin();
    const Vector3 max = box->GetMax();
    cell_box.SetCells(min, max);
    node = UnkNode_l212a80(cell_box);
}

using UnkNodes_l212a80 = CRntVector<UnkNode_l212a80>;

static inline void Reserve(UnkNodes_l212a80* nodes, u32 n) {
    fn_71001ec680(reinterpret_cast<CRntVector<UnkTreeNode_ovb0254>*>(nodes), n);
}

// Reserves n nodes and adds empty ones up to that many.
static inline void Grow(UnkNodes_l212a80* nodes, u32 n) {
    Reserve(nodes, n);
    for (u32 i = nodes->count; i < n; ++i)
        fn_710021234c(reinterpret_cast<UnkViewBox_b0247*>(&nodes->data[i]));
    nodes->count = n;
}

// Appends an empty node.
static inline UnkNode_l212a80& AddNode(UnkNodes_l212a80* nodes) {
    const u32 n = nodes->count + 1;
    Grow(nodes, n);
    UnkNode_l212a80* end = &nodes->data[n];
    return n ? end[-1] : *end;
}

// The node at `index`, growing the array to it when it may grow.
static inline UnkNode_l212a80& NodeAt(UnkNodes_l212a80* nodes, u32 index) {
    if (nodes->grow_on_access && nodes->count <= index) {
        u32 n = nodes->capacity;
        if (n <= index && nodes->step != 0)
            n = (index / nodes->step + 1) * nodes->step;
        Reserve(nodes, n);
        Grow(nodes, index + 1);
    }
    return nodes->data[index];
}

static inline f32 Component(const Vector3& v, u32 axis) { return (&v.x)[axis]; }

// The axis with the largest of the three values.
static inline u32 LargestAxis(const Vector3& v) {
    if (v.x < v.y && v.z < v.y)
        return 1;
    if (v.x < v.z && v.y < v.z)
        return 2;
    return 0;
}

static inline bool IsBelow(UnkNode_l212a80* node, u32 axis, f32 split) {
    const Vector3 center = fn_7100211a84(reinterpret_cast<UnkUnit300Object_b65a1*>(node));
    return Component(center, axis) < split;
}

static inline void Swap(UnkNode_l212a80& a, UnkNode_l212a80& b) {
    UnkNode_l212a80 held(a);
    a = b;
    b = held;
}

// Moves the nodes whose centre is below `split` to the front and returns the first of the others.
static inline UnkNode_l212a80* Partition(UnkNode_l212a80* first, UnkNode_l212a80* last, u32 axis, f32 split) {
    for (;;) {
        for (;;) {
            if (first == last)
                return first;
            if (!IsBelow(first, axis, split))
                break;
            ++first;
        }
        do {
            if (first == --last)
                return first;
        } while (!IsBelow(last, axis, split));
        Swap(*first, *last);
        ++first;
    }
}

static inline void Sort(UnkNode_l212a80* first, UnkNode_l212a80* last, UnkByAxis_7100213380 by_axis) {
    using Iter = UnkIter<UnkBoxQ_7100213380>;
    fn_7100213380(Iter{reinterpret_cast<UnkBoxQ_7100213380*>(first)},
                  Iter{reinterpret_cast<UnkBoxQ_7100213380*>(last)}, by_axis);
}

void fn_7100212a80(UnkTree_l1ec378* tree_, UnkTree_l1ec378* leaves_, u32 first, u32 last, u32 max_depth, u32 depth) {
    UnkNodes_l212a80* tree = reinterpret_cast<UnkNodes_l212a80*>(tree_);
    UnkNodes_l212a80* leaves = reinterpret_cast<UnkNodes_l212a80*>(leaves_);

    UnkNode_l212a80& node = AddNode(tree);
    {
        const f32 largest = 3.4028235e38f;
        SetBox(node, UnkCellBox_l212a80(Vector3(largest, largest, largest), Vector3(-largest, -largest, -largest)));
    }
    {
        UnkBoxSlot_b0247* begin = reinterpret_cast<UnkBoxSlot_b0247*>(&leaves->data[first]);
        UnkBoxSlot_b0247* end = reinterpret_cast<UnkBoxSlot_b0247*>(&leaves->data[last]);
        fn_710021257c(node.Cell().Box(), &begin, &end);
    }

    const u32 count = last - first;
    if (count >= 2 && depth == max_depth) {
        // Too deep: the rest of the range follows as a flat list of leaves.
        UnkCellBox_l212a80 bounds(node.Cell());
        node = NodeAt(leaves, first);
        for (u32 i = first + 1; i < last; ++i) {
            UnkNode_l212a80& leaf = AddNode(tree);
            leaf = NodeAt(leaves, i);
        }
    } else if (count >= 2) {
        const Vector3 mean =
            fn_7100212794(UnkNoArg(), reinterpret_cast<UnkBoxArray_l212794*>(leaves), first, last);
        const Vector3 variance =
            fn_71002128f4(UnkNoArg(), reinterpret_cast<UnkBoxArray_l2128f4*>(leaves), first, last, &mean);
        const u32 axis = LargestAxis(variance);
        UnkNode_l212a80* split =
            Partition(&leaves->data[first], &leaves->data[last], axis, Component(mean, axis));
        u32 middle = split - leaves->data;
        const u32 third = count / 3;
        if (middle <= first + third || middle >= last - 1 - third) {
            Sort(&leaves->data[first], &leaves->data[last], UnkByAxis_7100213380{axis});
            middle = first + count / 2;
        }
        fn_7100212a80(tree_, leaves_, first, middle, max_depth, depth + 1);
        fn_7100212a80(tree_, leaves_, middle, last, max_depth, depth + 1);
        node.link = tree->count;
    } else {
        node = NodeAt(leaves, first);
    }
}
