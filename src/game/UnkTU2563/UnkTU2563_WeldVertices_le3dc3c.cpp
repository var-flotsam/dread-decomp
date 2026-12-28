// UnkTU2563 (CMinimapData's unit): welds a mesh's vertices. Vertices within 0.001 of one already kept
// are dropped, the indices are pointed at the kept vertices, and the vertex array is rebuilt from them
// in the order they were first seen.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/BlockFreeList.h"
#include "base/UnkCollectionIter.h"
#include "base/UnkHashStream.h"
#include "base/global/CRntVector.h"
#include "game/CGoliathXBurstProjectionBombMovement.h"
#include "game/UnkTU83.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::IAllocator;
using base::global::CRntVector;
using base::math::Vector3;

struct UnkWeldMap_le3dc3c;
void fn_7100e63120(void* map, u32 buckets, u32 nodes);
void fn_7100e3e0b0(UnkWeldMap_le3dc3c* self);

// The vertex and index arrays a geometry record starts with.
struct UnkGeometry_le3ec2c;
struct UnkWeldMesh_le3dc3c {
    CRntVector<Vector3> vertices;  // 0x0
    CRntVector<u16> indices;       // 0x28
};

// A kept vertex: its position and new index, linked in the order kept and in its bucket.
struct UnkWeldNode_le3dc3c {
    Vector3 pos;
    u16 index;                   // 0xc
    UnkWeldNode_le3dc3c* next;   // 0x10
    UnkWeldNode_le3dc3c* prev;   // 0x18
    UnkWeldNode_le3dc3c* chain;  // 0x20

    UnkWeldNode_le3dc3c(const Vector3& pos, u16 index)
        : pos(pos), index(index), next(nullptr), prev(nullptr), chain(nullptr) {}

    // Whether a vertex lies within 0.001 of this one on every axis.
    bool IsNear(f32 x, f32 y, f32 z) const {
        return pos.x - 0.001f <= x && pos.x + 0.001f >= x && pos.y - 0.001f <= y && pos.y + 0.001f >= y &&
               pos.z - 0.001f <= z && pos.z + 0.001f >= z;
    }
};

// A chained hash map of the kept vertices (base/UnkHashMap.h layout), its nodes from a block pool;
// fn_7100e63120 sets its storage up and fn_7100e3e0b0 destroys it.
struct UnkWeldMap_le3dc3c {
    IAllocator* allocator;
    u32 flags;
    u32 count;                      // 0xc
    UnkWeldNode_le3dc3c** buckets;  // 0x10
    u32 bucket_count;               // 0x18
    u32 bucket_capacity;            // 0x1c
    u32 bucket_step;                // 0x20
    bool field_0x24;
    u32 bucket_flags;              // 0x28
    IAllocator* bucket_allocator;  // 0x30
    UnkWeldNode_le3dc3c* tail;     // 0x38
    UnkWeldNode_le3dc3c* head;     // 0x40
    char* pool_vtable;             // 0x48
    IAllocator* pool_parent;       // 0x50
    BlockFreeList pool_blocks;     // 0x58
    u32 field_0x80;
    bool field_0x84;

    UnkWeldMap_le3dc3c()
        : allocator(GetDefaultAllocator()), flags(0xe), count(0), buckets(nullptr), bucket_count(0), bucket_capacity(0),
          bucket_step(10), field_0x24(true), bucket_flags(0xe), bucket_allocator(GetDefaultAllocator()), tail(nullptr),
          head(nullptr), pool_vtable(g_block_pool_vtable + 0x10), pool_parent(nullptr) {
        BlockFreeList_Construct(&pool_blocks);
        field_0x80 = 0;
        field_0x84 = false;
    }

    UnkWeldNode_le3dc3c** BucketAt(Vector3* pos) {
        u32 slot = fn_710007b750(pos, sizeof(Vector3), -1) % bucket_capacity;
        return &buckets[slot];
    }

    UnkWeldNode_le3dc3c** Bucket(Vector3* pos) { return bucket_count ? BucketAt(pos) : nullptr; }

    bool Contains(Vector3* pos) {
        UnkWeldNode_le3dc3c** bucket = Bucket(pos);
        if (!bucket)
            return false;
        f32 x = pos->x, y = pos->y, z = pos->z;
        for (UnkWeldNode_le3dc3c* node = *bucket; node; node = node->chain)
            if (node->IsNear(x, y, z))
                return true;
        return false;
    }

    void Insert(Vector3* pos, u16 index) { Prepend(Bucket(pos), pos, index); }

    UnkWeldNode_le3dc3c* NewNode(const Vector3& pos, u16 index) {
        void* mem = allocator->Allocate(sizeof(UnkWeldNode_le3dc3c), 8, flags);
        return mem ? new (mem) UnkWeldNode_le3dc3c(pos, index) : nullptr;
    }

    // Puts a new node first in its bucket and last in the order kept.
    void Prepend(UnkWeldNode_le3dc3c** bucket, Vector3* pos, u16 index) {
        UnkWeldNode_le3dc3c* first = *bucket;
        UnkWeldNode_le3dc3c* node = NewNode(*pos, index);
        node->chain = first;
        *bucket = node;
        if (!head) {
            head = node;
        } else if (tail) {
            node->prev = tail;
            tail->next = node;
        }
        tail = node;
        ++count;
    }

    // The kept vertex a position was welded to; there always is one.
    UnkWeldNode_le3dc3c* Get(Vector3* pos) {
        UnkWeldNode_le3dc3c** link = BucketAt(pos);
        f32 x = pos->x, y = pos->y, z = pos->z;
        while (!(*link)->IsNear(x, y, z))
            link = &(*link)->chain;
        return *link;
    }
};

// Walks the kept vertices in the order kept, each as its position and index.
struct UnkWeldIter_le3dc3c {
    UnkWeldNode_le3dc3c* node;
    base::UnkIterValue<u16, Vector3> current;

    explicit UnkWeldIter_le3dc3c(UnkWeldNode_le3dc3c* first) : node(first) { Sync(); }
    void Sync() {
        if (node)
            current.SetRef(&node->pos, &node->index);
        else
            current.Reset();
    }
    void Next() {
        node = node->next;
        Sync();
    }
};

void fn_7100e3dc3c(UnkGeometry_le3ec2c* geometry) {
    UnkWeldMesh_le3dc3c* self = reinterpret_cast<UnkWeldMesh_le3dc3c*>(geometry);
    u32 vertex_count = self->vertices.count;
    u32 bucket_count = vertex_count / 4;
    UnkWeldMap_le3dc3c map;
    fn_7100e63120(&map, bucket_count, vertex_count);

    u32 kept = 0;
    for (Vector3& v : self->vertices) {
        if (!map.Contains(&v))
            map.Insert(&v, kept++);
    }

    for (u16& index : self->indices)
        index = map.Get(reinterpret_cast<Vector3*>(fn_71000cc374(self, index)))->index;

    self->vertices.Clear();
    self->vertices.Reserve(map.count);
    for (UnkWeldIter_le3dc3c it(map.head); it.node; it.Next())
        fn_710058c768(reinterpret_cast<UnkPushedVector*>(self),
                      reinterpret_cast<const UnkValues3*>(&it.current.Index()));
    fn_7100e3e0b0(&map);
}
