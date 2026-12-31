// Unit 270 (tools/tu_map.py), the pool of placed entries: the entries seen from a view, found by walking
// the tree of boxes for the first table (up to `capacity`) and taking all of the second table, then dropping
// those whose sphere is outside the view.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkBoundsItem.h"
#include "game/UnkBoundsList.h"
#include "game/UnkPoolBox.h"
#include "game/UnkSphere.h"
#include "game/UnkTU270.h"
#include "game/UnkTU307.h"
#include "game/UnkTU58.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

// The pool and what it holds, as src/game/UnkTU270/UnkTU270_Pool_ovb0254.cpp defines them.
struct UnkTreeNode_ovb0254 {
    alignas(8) u8 boxStorage[sizeof(UnkPoolBox)];
    s32 cellMin[3];  // 0x20
    s32 cellMax[3];  // 0x2c
    s32 link;        // 0x38: negative for a leaf (its low 27 bits index the first table), else the next node to visit
    u32 pad_0x3c;

    UnkPoolBox* Box() { return reinterpret_cast<UnkPoolBox*>(boxStorage); }

    UnkTreeNode_ovb0254(UnkTreeNode_ovb0254&& other) {
        UnkPoolBox* box = Box();
        {
            UnkPoolBox* source = other.Box();
            base::math::Vector3 min = source->GetMin();
            base::math::Vector3 max = source->GetMax();
            fn_7100215dcc(box, &min, &max);
        }
        *reinterpret_cast<const char**>(box) = g_unk_7101a20090 + 0x10;
        base::math::Vector3 min = box->GetMin();
        base::math::Vector3 max = box->GetMax();
        cellMin[0] = (s32)(min.x * 10.0f);
        cellMin[1] = (s32)(min.y * 10.0f);
        cellMin[2] = (s32)(min.z * 10.0f);
        cellMax[0] = (s32)(max.x * 10.0f);
        cellMax[1] = (s32)(max.y * 10.0f);
        cellMax[2] = (s32)(max.z * 10.0f);
        link = other.link;
    }
    ~UnkTreeNode_ovb0254() { fn_7100215e1c(Box()); }
};
static_assert(sizeof(UnkTreeNode_ovb0254) == 0x40, "node layout");

struct UnkPoolEntry_ovb0254 {
    u64 field_0x0;
    base::math::Matrix44 matrix;  // 0x8
    UnkSphere sphere;    // 0x48
    UnkPoolBox box;      // 0x98
    s32 cellMin[3];      // 0xb8
    s32 cellMax[3];      // 0xc4
    s32 slot;            // 0xd0: index in the slot table, or -1
    s32 kindSlot;        // 0xd4: index in its kind's table, or -1
    s32 kind;            // 0xd8
    u32 field_0xdc;
};
static_assert(sizeof(UnkPoolEntry_ovb0254) == 0xe0, "entry layout");

constexpr u32 kPoolSize = 25000;

struct UnkPool_ovb0254 {
    void* vtable;                                        // 0x0
    UnkPoolEntry_ovb0254* slots[kPoolSize];              // 0x8
    UnkPoolEntry_ovb0254 entries[kPoolSize];             // 0x30d48
    UnkPoolEntry_ovb0254* tableA[kPoolSize];             // 0x588048: the entries of kind 0
    UnkPoolEntry_ovb0254* tableB[kPoolSize];             // 0x5b8d88
    UnkPoolEntry_ovb0254** seen;                         // 0x5e9ac8: buffer of the entries seen
    void* seenObjects[20];                               // 0x5e9ad0
    u32 seenObjectCount;                                 // 0x5e9b70
    u32 slotCount;                                       // 0x5e9b74
    u32 seenCount;                                       // 0x5e9b78
    u32 countA;                                          // 0x5e9b7c
    u32 countB;                                          // 0x5e9b80
    bool disabled;                                       // 0x5e9b84
    bool field_0x5e9b85;
    bool field_0x5e9b86;
    u8 changed;                                          // 0x5e9b87
    base::global::CRntVector<UnkTreeNode_ovb0254> tree;           // 0x5e9b88
};
static_assert(__builtin_offsetof(UnkPool_ovb0254, tableA) == 0x588048, "pool layout");
static_assert(__builtin_offsetof(UnkPool_ovb0254, tableB) == 0x5b8d88, "pool layout");
static_assert(__builtin_offsetof(UnkPool_ovb0254, tree) == 0x5e9b88, "pool layout");

// An object an entry stands for: flagged when it wants to be told it was seen, and the frame it was last told.
struct UnkSeenObject_ovb0254 {
    u8 unk_0x0[0x354];
    u32 lastFrame;  // 0x354
    u8 unk_0x358[9];
    u8 wantsSeen;   // 0x361
};

struct UnkFrustum_ovb0254;
bool fn_71001ba188(UnkFrustum_ovb0254* view, UnkSphere* sphere);  // whether the sphere is inside the view
// Whether the node's box is in the view.
bool fn_71001b823c(UnkFrustum_ovb0254* view, UnkTreeNode_ovb0254* node, void* arg);

// The vector's checked index.
static inline UnkTreeNode_ovb0254& NodeAt(base::global::CRntVector<UnkTreeNode_ovb0254>& tree, u32 i) {
    if (tree.count <= i)
        __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
    return tree.data[i];
}

void fn_71001ebe80(UnkPool_ovb0254* self, UnkFrustum_ovb0254* view, UnkPoolEntry_ovb0254** out1, u32 capacity,
                   void** out2, UnkNoArg, u32* count1, u32* count2) {
    *count1 = 0;
    *count2 = 0;
    u32 frame = g_unk_7101d58e48;

    const u32 nodeCount = self->tree.count;
    u32 seen = 0;
    u32 i = 0;
    while (i < nodeCount) {
        UnkTreeNode_ovb0254* node = &NodeAt(self->tree, i);
        if (node->link < 0 || fn_71001b823c(view, node, nullptr)) {
            if (node->link >= 0) {
                ++i;
                continue;
            }
            if (seen + 1 < capacity) {
                out1[seen++] = self->tableA[node->link & 0x7ffffff];
                ++i;
                continue;
            }
            ++i;
        } else {
            // A node not in the view skips its subtree.
            i = node->link >= 0 ? node->link : i + 1;
        }
    }
    *count1 = seen;

    memcpy(&out1[seen], self->tableB, self->countB * sizeof(UnkPoolEntry_ovb0254*));
    *count1 += self->countB;

    for (u32 k = 0; k < *count1;) {
        UnkPoolEntry_ovb0254* entry = out1[k];
        if (fn_71001ba188(view, &entry->sphere)) {
            UnkSeenObject_ovb0254* object = reinterpret_cast<UnkSeenObject_ovb0254*>(entry->field_0x0);
            if (object->wantsSeen) {
                u32 old = object->lastFrame;
                object->lastFrame = frame;
                if (old != frame) {
                    u32 j = *count2;
                    *count2 = j + 1;
                    out2[j] = object;
                }
            }
            ++k;
        } else {
            if (*count1 > 1)
                out1[k] = out1[*count1 - 1];
            --*count1;
        }
    }
}
