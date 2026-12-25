// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): cuts each outline of a list at the edge pairs that
// see each other, keeps the parts the outline test accepts with a link for each edge, and says whether any part
// was left out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_EdgePairs.h"
#include "game/UnkTU365_Outlines.h"
#include "game/UnkTileOutline.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkCollider_l2a2304;
void fn_71002a2304(void* owner, UnkTileOutline* polygon, UnkCollider_l2a2304** out, const CStrId& name, f32 min_size);

struct UnkRecord_l289214;
void fn_7100289214(UnkRecord_l289214* self, const UnkRecord_l289214* other);

struct UnkPolygon2D;

struct UnkOutlineNode_l298590 {
    UnkOutlineEntry_l2a28f4* entry;  // 0x0
    UnkOutlineNode_l298590* next;    // 0x8
};

using UnkOutlineList_l298590 = base::UnkVtableList<UnkOutlineNode_l298590>;

struct UnkEdgePairList_l298590 : UnkEdgePairs_l2a3088 {
    UnkEdgePairList_l298590() {
        vtable = g_unk_7101a20f68 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkEdgePairList_l298590() {
        vtable = g_unk_7101a20f68 + 0x10;
        base::IAllocator* owner = allocator;
        for (UnkEdgePair_l2a3088* pair = head; pair;) {
            UnkEdgePair_l2a3088* next = pair->next;
            owner->Free(pair);
            pair = next;
        }
    }
};

// Outlines with the box around them.
struct UnkOutlineCollection_l298590 {
    UnkTileOutline* data;  // 0x0
    u32 count;             // 0x8
    u32 capacity;          // 0xc
    u32 step;              // 0x10
    u8 pad_0x14[0x24];
    bool box_dirty;  // 0x38

    UnkOutlineCollection_l298590() { fn_7100123eb4(reinterpret_cast<UnkTileOutlineList*>(this)); }
    ~UnkOutlineCollection_l298590() { fn_7100123fb0(reinterpret_cast<UnkTileOutlineList*>(this)); }

    UnkTileOutline* begin() { return data; }
    UnkTileOutline* end() { return data + count; }

    void Reserve(u32 n) asm("fn_710011f1ec");

    void Add(const UnkTileOutline& outline) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        Copy(&data[count], outline);
        ++count;
        box_dirty = true;
    }

private:
    static void Copy(UnkTileOutline* to, const UnkTileOutline& from) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(to), reinterpret_cast<const UnkPart0*>(&from));
        to->field_0x28 = from.field_0x28;
        to->field_0x2c = from.field_0x2c;
        to->field_0x2d = true;
        to->min = {3.4028235e38f, 3.4028235e38f};
        to->max = {-3.4028235e38f, -3.4028235e38f};
        to->field_0x40 = from.field_0x40;
    }
};
static_assert(sizeof(UnkOutlineCollection_l298590) == 0x40, "UnkOutlineCollection_l298590 layout");

// The collision manager, created on first use.
static inline UnkManager_7100863a8c* Manager_l298590() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

static inline void AddEntry_l298590(UnkOutlineList_l298590* list, UnkOutlineEntry_l2a28f4* entry) {
    auto* node = static_cast<UnkOutlineNode_l298590*>(
        list->allocator->Allocate(sizeof(UnkOutlineNode_l298590), 8, list->flags));
    if (node) {
        node->entry = entry;
        node->next = nullptr;
        list->PushBack(node);
    }
}

bool fn_7100298590(UnkNavGenerator_ovb0229* self, CRntVector<UnkTileOutline>* outlines, UnkOutlineList_l298590* out) {
    bool left_out = false;
    for (UnkTileOutline* outline = outlines->begin(); outline != outlines->end(); ++outline) {
        UnkCollider_l2a2304* collider = nullptr;
        fn_71002a2304(self, outline, &collider, CStrId("TriangulateMonotonePolys", true), -1.0f);
        UnkEdgePairList_l298590 pairs;
        UnkCollider_l2a2304* object = collider;
        fn_71002a3088(self, outline, reinterpret_cast<UnkOwner_l2a3088*>(object), &pairs);
        UnkOutlineCollection_l298590 parts;
        if (pairs.count != 0) {
            UnkOutlineCollection_l298590 rest;
            fn_710028e928(self, reinterpret_cast<u8*>(&rest), reinterpret_cast<u8*>(&pairs),
                          reinterpret_cast<u8*>(&parts));
        } else {
            parts.Add(*outline);
        }
        for (UnkTileOutline* part = parts.begin(); part != parts.end(); ++part) {
            if (fn_7100118d4c(reinterpret_cast<const UnkPolygon2D*>(part))) {
                UnkOutlineEntry_l2a28f4* entry =
                    new (AllocateObject(sizeof(UnkOutlineEntry_l2a28f4), 4)) UnkOutlineEntry_l2a28f4();
                fn_7100289214(reinterpret_cast<UnkRecord_l289214*>(entry),
                              reinterpret_cast<const UnkRecord_l289214*>(part));
                AddEntry_l298590(out, entry);
            } else {
                left_out = true;
            }
        }
        fn_7100d46c60(Manager_l298590(), reinterpret_cast<UnkCollisionObject*>(object));
        collider = nullptr;
    }
    return left_out;
}
