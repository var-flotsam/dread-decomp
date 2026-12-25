// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): generates the mesh of the current scenario:
// clears the last result, outlines the scenario's colliders, splits the outlines into regions, keeps their
// polygons and fills the mesh from them, then refreshes what depends on it. The free size the default
// allocator is asked for between the steps goes unused.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkGameManager.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkTileOutlineList.h"
#include "game/navmesh/CNavMesh.h"
#include "game_s2/WeakHandle.h"
#include "game/CNavMeshItemComponent.h"
#include "types.h"

struct UnkComponent_l771064;
struct UnkNavMesh_l274b48;
struct UnkNavPolygonList_l298968;
struct UnkNavRefreshList;
struct UnkNavRegions_ovb0229;

// A counted reference to a weak handle.
struct UnkWeakRef_l297cd8 {
    WeakHandle* ptr;

    ~UnkWeakRef_l297cd8() {
        WeakHandle* handle = ptr;
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// What fn_710028a764 collects on first use: whether it has, and the targets.
struct UnkSplitTargets_l297cd8 {
    bool collected;
    u8 pad_0x1[0x3f];
    base::global::CRntVector<UnkWeakRef_l297cd8> targets;  // 0x40
};
__attribute__((visibility("hidden"))) extern UnkSplitTargets_l297cd8 g_unk_71726a47e8;

struct UnkPolygonNode_l297cd8 {
    UnkPolygon2D* value;
    UnkPolygonNode_l297cd8* next;  // 0x8
};

struct UnkLinkNode_l297cd8 {
    u8 pad_0x0[0x10];
    UnkLinkNode_l297cd8* next;  // 0x10
};

struct UnkCornerNode_l297cd8 {
    u8 pad_0x0[0x18];
    UnkCornerNode_l297cd8* next;  // 0x18
};

// The generated polygon a node of the generator's list owns: its vertices and the links of its edges.
struct UnkNavPolygon_l297cd8 {
    base::global::CRntVector<UnkPolygonVertex> vertices;
    u8 pad_0x28[0x20];
    base::UnkVtableList<UnkLinkNode_l297cd8> links;  // 0x48

    ~UnkNavPolygon_l297cd8() {
        links.vtable = g_unk_7101a20f00 + 0x10;
        links.Clear();
        if (vertices.data) {
            vertices.count = 0;
            vertices.allocator->Free(vertices.data);
        }
    }
};
static_assert(__builtin_offsetof(UnkNavPolygon_l297cd8, links) == 0x48, "layout");

struct UnkPolygonList_l297cd8 : base::UnkVtableList<UnkPolygonNode_l297cd8> {
    void Add(UnkPolygon2D* const& polygon) {
        void* memory = allocator->Allocate(sizeof(UnkPolygonNode_l297cd8), 8, flags);
        if (memory)
            PushBack(new (memory) UnkPolygonNode_l297cd8{polygon, nullptr});
    }
};

struct UnkGenerator_l297cd8 {
    u8 pad_0x0[0x10];
    UnkPolygonList_l297cd8 polygons;  // 0x10
    u8 pad_0x40[0xc];
    bool busy;  // 0x4c

    // Destroys the last result's polygons.
    void Clear() {
        for (UnkPolygonNode_l297cd8* node = polygons.head; node; node = node->next) {
            auto* polygon = reinterpret_cast<UnkNavPolygon_l297cd8*>(node->value);
            if (polygon) {
                polygon->~UnkNavPolygon_l297cd8();
                fn_7100083c00(polygon);
            }
        }
        polygons.Clear();
    }
};
static_assert(__builtin_offsetof(UnkGenerator_l297cd8, busy) == 0x4c, "layout");

// The lists of a region: each destructor stores its list's vtable and frees the nodes.
struct UnkDiagonalList_l297cd8 : base::UnkVtableList<UnkNode30_l291390> {
    ~UnkDiagonalList_l297cd8() {
        vtable = g_unk_7101a20f68 + 0x10;
        Clear();
    }
};
struct UnkRegionPolygons_l297cd8 : base::UnkVtableList<UnkPolygonNode_l297cd8> {
    ~UnkRegionPolygons_l297cd8() {
        vtable = g_unk_7101a20f88 + 0x10;
        Clear();
    }
};

// An outline list as a member of a region.
struct UnkRegionOutlines_l297cd8 {
    UnkTileOutlineList list;

    ~UnkRegionOutlines_l297cd8() { fn_7100123fb0(&list); }
};
static_assert(sizeof(UnkRegionOutlines_l297cd8) == 0x40, "layout");

// The list of corners has its flags before its allocator.
struct UnkCornerList_l297cd8 {
    void* vtable;
    u32 count;
    UnkCornerNode_l297cd8* head;  // 0x10
    UnkCornerNode_l297cd8* tail;
    u32 flags;                      // 0x20
    base::IAllocator* allocator;  // 0x28

    ~UnkCornerList_l297cd8() {
        vtable = g_unk_7101a20f48 + 0x10;
        for (UnkCornerNode_l297cd8* node = head; node;) {
            UnkCornerNode_l297cd8* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};
static_assert(__builtin_offsetof(UnkCornerList_l297cd8, allocator) == 0x28, "layout");

// A region of the scenario: its outlines and what the passes make of them.
struct UnkRegion_l297cd8 {
    UnkRegionOutlines_l297cd8 outline;
    UnkCollisionObject* collider;        // 0x40
    UnkCornerList_l297cd8 corners;       // 0x48
    UnkDiagonalList_l297cd8 diagonals;   // 0x78
    UnkRegionOutlines_l297cd8 holes;     // 0xa8
    UnkRegionPolygons_l297cd8 polygons;  // 0xe8
    UnkRegionOutlines_l297cd8 merged;    // 0x118
};
static_assert(sizeof(UnkRegion_l297cd8) == 0x158, "layout");

struct UnkRegions_l297cd8 : base::global::CRntVector<UnkRegion_l297cd8> {
    UnkRegions_l297cd8() : base::global::CRntVector<UnkRegion_l297cd8>(0xf) {}
    ~UnkRegions_l297cd8() {
        if (data) {
            Clear();
            allocator->Free(data);
            capacity = 0;
        }
    }
};

// A list on the stack that no one frees.
struct UnkScratchList_l297cd8 : base::UnkVtableList<UnkNode30_l291390> {
    UnkScratchList_l297cd8() {
        vtable = g_unk_7101a20ff0 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
};

// A registered object and its slot; the lists of them have gaps.
struct UnkRegistered_l297cd8 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};
struct UnkRegistry_l297cd8 {
    UnkRegistered_l297cd8** data;
    u32 count;

    UnkRegistered_l297cd8** begin() const { return data; }
    UnkRegistered_l297cd8** end() const { return data + count; }
};

extern u32 g_unk_71726a4774;

void fn_71009c12d4(void* object);
u32 fn_710028f780(UnkNavGenerator_ovb0229* self, u8* arg, u8* out);
bool fn_7100294e9c(UnkNavGenerator_ovb0229* self, UnkPart_l291390* part, UnkPart_l291390* out);
u32 fn_710029668c(UnkNavGenerator_ovb0229* self, UnkPart_l291390* part, UnkPart_l291390* out);
u32 fn_7100297250(UnkNavGenerator_ovb0229* self, void* arg, UnkNavRegions_ovb0229* regions);
struct UnkTileOutline;
struct UnkOutlineList_l298590;
bool fn_7100298590(UnkNavGenerator_ovb0229* self, base::global::CRntVector<UnkTileOutline>* outlines,
                   UnkOutlineList_l298590* out);
void fn_7100298968(UnkNoArg, UnkNavPolygonList_l298968* polygons, bool);
void fn_7100298e08(UnkNavGenerator_ovb0229* self, base::UnkVtableList<UnkNode30_l291390>* scratch,
                   base::UnkVtableList<UnkPolygonNode_l297cd8>* polygons);
bool fn_7100289344(const UnkPolygon2D* self);
struct UnkMesh_l29958c;
void fn_710029958c(UnkNavGenerator_ovb0229* self, UnkMesh_l29958c& mesh);
void fn_7100ebfa64(UnkNavMeshManager* self);
void fn_7100ebf67c(UnkNavMeshManager* self, UnkNavMesh* mesh);
void fn_7100299ec4(UnkNoArg, UnkNavMesh* mesh);
void fn_710029a3c0(UnkNoArg, UnkNavMesh* mesh);
void fn_710027a314(UnkNavMesh* mesh);

// The free size of the default allocator, which no caller here reads.
static inline void Checkpoint_l297cd8() {
    GetDefaultAllocator()->GetFreeSize();
}

static inline UnkManager_7100863a8c* Manager_l297cd8() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

static inline UnkNavMeshManager* NavMeshManager_l297cd8() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkRegion_l297cd8& RegionAt_l297cd8(UnkRegions_l297cd8& regions, u32 index) {
    return *reinterpret_cast<UnkRegion_l297cd8*>(
        fn_71002970ec(reinterpret_cast<UnkNavRegions_ovb0229*>(&regions), index));
}

// Joins the shared edges of the polygons in `list`. fn_7100298968 takes a flag its body never reads.
static inline void LinkEdges_l297cd8(base::UnkVtableList<UnkPolygonNode_l297cd8>* list, bool all) {
    fn_7100298968(UnkNoArg(), reinterpret_cast<UnkNavPolygonList_l298968*>(list), all);
}

// Marks the generator busy while it is in scope.
struct UnkBusyScope_l297cd8 {
    UnkGenerator_l297cd8* generator;

    explicit UnkBusyScope_l297cd8(UnkGenerator_l297cd8* g) : generator(g) { g->busy = true; }
    ~UnkBusyScope_l297cd8() { generator->busy = false; }
};

void fn_7100297cd8(UnkNavGenerator_ovb0229* self, UnkNavMesh* mesh) {
    auto* generator = reinterpret_cast<UnkGenerator_l297cd8*>(self);
    UnkBusyScope_l297cd8 busy(generator);
    g_unk_71726a47e8.targets.Clear();
    g_unk_71726a47e8.collected = false;
    Checkpoint_l297cd8();
    fn_7100274df0(reinterpret_cast<UnkNavMesh_l274b48*>(mesh));
    generator->Clear();
    for (UnkRegistered_l297cd8* entry : *reinterpret_cast<UnkRegistry_l297cd8*>(fn_71009c0ba4()))
        fn_71009c12d4(entry ? entry->object : nullptr);

    UnkGameManager* game = g_unk_7101d47310;
    UnkGameManagerSub_0x608* scenario = game->field_0x608;
    if (!scenario)
        return;
    g_unk_71726a4774 = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(fn_7100dec788(game)) + 0x64);
    if (fn_71010c0bb0(g_unk_7172a01d18, "CurrentScenario.OnGenerateNavMesh")) {
        char error[0x100];
        fn_71010c0d80(g_unk_7172a01d18, 0, error, sizeof(error), nullptr, nullptr);
    }
    Checkpoint_l297cd8();

    // Outline the scenario and add its polygons to the generator's; a failed step ends the pass.
    {
        UnkPart_l291390 outlines;
        fn_710028f780(self, reinterpret_cast<u8*>(scenario), reinterpret_cast<u8*>(&outlines));
        Checkpoint_l297cd8();
        UnkPart_l291390 merged;
        if (fn_7100294e9c(self, &outlines, &merged))
            return;
        Checkpoint_l297cd8();
        UnkPart_l291390 clean;
        fn_710029668c(self, &merged, &clean);
        Checkpoint_l297cd8();
        UnkRegions_l297cd8 regions;
        fn_7100297250(self, &clean, reinterpret_cast<UnkNavRegions_ovb0229*>(&regions));
        Checkpoint_l297cd8();
        bool failed = false;
        for (u32 i = 0; i < regions.count && !failed; ++i)
            failed = fn_7100298590(
                self, reinterpret_cast<base::global::CRntVector<UnkTileOutline>*>(&RegionAt_l297cd8(regions, i).holes),
                reinterpret_cast<UnkOutlineList_l298590*>(&RegionAt_l297cd8(regions, i).polygons));
        Checkpoint_l297cd8();
        for (u32 i = 0; i < regions.count; ++i) {
            fn_7100d46c60(Manager_l297cd8(), RegionAt_l297cd8(regions, i).collider);
            RegionAt_l297cd8(regions, i).collider = nullptr;
        }
        if (failed)
            return;
        for (u32 i = 0; i < regions.count; ++i)
            LinkEdges_l297cd8(&RegionAt_l297cd8(regions, i).polygons, false);
        Checkpoint_l297cd8();
        for (u32 i = 0; i < regions.count; ++i) {
            UnkScratchList_l297cd8 scratch;
            fn_7100298e08(self, &scratch, &RegionAt_l297cd8(regions, i).polygons);
        }
        Checkpoint_l297cd8();
        u32 checked = 0;
        bool concave = false;
        for (; checked < regions.count; ++checked) {
            bool convex = true;
            for (UnkPolygonNode_l297cd8* node = RegionAt_l297cd8(regions, checked).polygons.head; node;
                 node = node->next)
                convex &= fn_7100289344(node->value);
            concave |= !convex;
        }
        Checkpoint_l297cd8();
        if (concave)
            return;
        for (u32 i = 0; i < regions.count; ++i) {
            for (UnkPolygonNode_l297cd8* node = RegionAt_l297cd8(regions, i).polygons.head;
                 RegionAt_l297cd8(regions, i), node; node = node->next)
                generator->polygons.Add(node->value);
        }
        LinkEdges_l297cd8(&generator->polygons, true);
        Checkpoint_l297cd8();
    }

    fn_710029958c(self, *reinterpret_cast<UnkMesh_l29958c*>(mesh));
    Checkpoint_l297cd8();
    fn_7100ebfa64(NavMeshManager_l297cd8());
    fn_710027a24c(mesh);
    fn_7100ebf67c(NavMeshManager_l297cd8(), mesh);
    Checkpoint_l297cd8();
    for (UnkRegistered_l297cd8* entry : *reinterpret_cast<UnkRegistry_l297cd8*>(fn_7100772c98())) {
        if (void* unit = entry ? entry->object : nullptr)
            fn_7100771064(static_cast<UnkComponent_l771064*>(unit));
    }
    Checkpoint_l297cd8();
    fn_7100299ec4(UnkNoArg(), mesh);
    Checkpoint_l297cd8();
    fn_710029a3c0(UnkNoArg(), mesh);
    Checkpoint_l297cd8();
    fn_710027a314(mesh);
}
