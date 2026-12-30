// Unit 365 (navmesh::CNavMeshGenerator): lists the mesh cells that things in the scene can change: a region per
// breakable tile, a region per stage of each navmesh item (the cells its colliders cover), and a region of its
// own for every cell two of those share.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdio>
#include <new>

#include "base/FixedVector.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavMesh;
struct UnkQueryObj;
struct UnkNavMesh_l27b384;
struct UnkPolygon_l27b384;
struct UnkNavRecord_ovb0229;
struct UnkNamedRecord_b0228;
struct UnkNamedRecordArray_b0228;

extern const f32 g_unk_7101648c88;  // the grid cell coordinates snap to

void fn_71002a6248(base::global::CRntVector<UnkNavRecord_ovb0229>* self, u32 index);
void fn_71002a9aa0(UnkNamedRecordArray_b0228* self, const UnkNamedRecord_b0228* value);
bool fn_710027b384(UnkNavMesh_l27b384* mesh, UnkPolygon_l27b384* polygon, u32 flags, bool all,
                   base::global::CRntVector<u16>* result);

template <u32 N>
struct UnkNavMeshIdList;

// A list of cell ids (UnkNavMeshIdList's layout).
struct UnkCellIds_l29ccec : base::FixedVector<u16, 1024> {
    u16* begin() { return items(); }
    u16* end() { return items() + count; }
};

inline const CVector2D& XY(const UnkVec2Result& v) { return reinterpret_cast<const CVector2D&>(v); }
inline CVector2D Add(CVector2D a, CVector2D b) { return CVector2D{a.x + b.x, a.y + b.y}; }

struct UnkNavMeshBox {
    CVector2D min;
    CVector2D max;

    void Move(const UnkVec2Result& offset) {
        min.x = offset.x + min.x;
        min.y = offset.y + min.y;
        max.x = offset.x + max.x;
        max.y = offset.y + max.y;
    }
    CVector2D Size() const { return {max.x - min.x, max.y - min.y}; }
    void Include(const CVector2D& p) {
        min.x = min.x < p.x ? min.x : p.x;
        min.y = min.y < p.y ? min.y : p.y;
        max.x = max.x > p.x ? max.x : p.x;
        max.y = max.y > p.y ? max.y : p.y;
    }
    void Expand(f32 margin) {
        CVector2D low = {min.x - margin, min.y - margin};
        Include(low);
        CVector2D high = {max.x + margin, max.y + margin};
        Include(high);
    }
};
void fn_710027a92c(UnkNavMesh* self, const UnkNavMeshBox* box, u32 flags, u32, u32, UnkNavMeshIdList<1024>* out);

// An edge of a tile: two points and a word set to -1.
struct UnkTileEdge {
    f32 x0, y0, x1, y1;
    f32 field_0x10;

    UnkTileEdge() : x0(0.0f), y0(0.0f), x1(0.0f), y1(0.0f), field_0x10(-1.0f) {}
};

struct UnkTileEdges;
void fn_7100ca2ec4(UnkQueryObj* self, UnkTileEdges* out);

static inline CVector2D EndOf(const UnkTileEdge& edge) { return {edge.x1, edge.y1}; }

struct UnkTileGroup_l29ccec {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
    u8 pad_0x14[0x2c];
    u32 tile_count;  // 0x40
};

struct UnkTileGroupNode_l29ccec {
    UnkTileGroup_l29ccec* group;
    UnkTileGroupNode_l29ccec* next;
};

struct UnkTileGroupList_l29ccec {
    u8 pad_0x0[0x10];
    UnkTileGroupNode_l29ccec* head;  // 0x10
};

// A shape of a collider.
struct UnkShape_l29ccec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();  // its kind
    u8 pad_0x8[0xa0];
    UnkPolygon2D* polygons;  // 0xa8
    u32 polygon_count;       // 0xb0
};

struct UnkCollider_l29ccec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();  // brings the bounds up to date
    u8 pad_0x8[0x38];
    UnkNavMeshBox bounds;  // 0x40
    u8 pad_0x50[0x10];
    bool bounds_stale;  // 0x60
    u8 pad_0x61[0xf7];
    UnkShape_l29ccec* shape;  // 0x158

    const UnkNavMeshBox& Bounds() {
        if (bounds_stale)
            vf_0x98();
        return bounds;
    }
    // The shape when it is of the kind, else none.
    UnkShape_l29ccec* ShapeOfKind(s32 kind) const {
        UnkShape_l29ccec* s = shape;
        return s && s->vf_0x18() == kind ? s : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkCollider_l29ccec, shape) == 0x158, "UnkCollider_l29ccec layout");

// A stage of a navmesh item: its colliders, and how far they reach.
struct UnkStage_l29ccec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual UnkCollider_l29ccec* vf_0x18(u32 index);
    virtual void vf_0x20();
    virtual UnkVec2Result vf_0x28();  // offset
    virtual f32 vf_0x30();            // height
    u8 pad_0x8[0x44];
    u32 collider_count;  // 0x4c
};

struct UnkEntity_l29ccec {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkItem_l29ccec {
    u8 pad_0x0[0x30];
    UnkEntity_l29ccec* entity;  // 0x30
    u8 pad_0x38[0x118];
    u32 stage_count;  // 0x150
};
UnkStage_l29ccec* fn_71009c0bbc(UnkItem_l29ccec* self, u32 index);
bool fn_71009c5c5c(UnkStage_l29ccec* self, u32 index);

// The registry fn_71009c0ba4 returns: an array of entries, each holding the object to refresh at +0x10.
struct UnkNavRefreshEntry {
    u8 pad_0x0[0x10];
    void* object;
};
struct UnkNavRefreshList {
    UnkNavRefreshEntry** data;
    u32 count;
    UnkNavRefreshEntry** begin() const { return data; }
    UnkNavRefreshEntry** end() const { return data + count; }
};
UnkNavRefreshList* fn_71009c0ba4();

// A stage of an item, by number.
struct UnkStageRef_l29ccec {
    UnkItem_l29ccec* item;
    u32 stage;

    ~UnkStageRef_l29ccec() {}
    bool operator==(const UnkStageRef_l29ccec& other) const { return item == other.item && stage == other.stage; }
};

// The cells something can change: a breakable tile (its group and number) or stages of items.
struct UnkRegion_l29ccec {
    CStrId name;                             // 0x0
    u16 group;                               // 0x8
    u8 tile;                                 // 0xa
    CRntVector<UnkStageRef_l29ccec> stages;  // 0x10
    CRntVector<u16> cells;                   // 0x38

    UnkRegion_l29ccec() : name(g_empty_str_id), group(0), tile(0xff), stages(0xf), cells(0xf) {}
    ~UnkRegion_l29ccec() {
        cells.Free();
        stages.Free();
    }

    UnkStageRef_l29ccec* FindStage(const UnkStageRef_l29ccec& value) {
        for (u32 i = 0; i < stages.count; ++i)
            if (stages.data[i] == value)
                return &stages.data[i];
        return stages.end();
    }
    // Takes a cell out and returns the place of the one after it.
    u16* EraseCell(u16* cell) {
        u32 index = cell - cells.data;
        if (index < cells.count) {
            u16* at = &cells.data[index];
            __builtin_memcpy(at, at + 1, (u64)(cells.count - 1 - index) * sizeof(u16));
            --cells.count;
        }
        return &cells.data[index];
    }
};
static_assert(sizeof(UnkRegion_l29ccec) == 0x60, "UnkRegion_l29ccec layout");

struct UnkRegionList_l29ccec : CRntVector<UnkRegion_l29ccec> {
    void Add(const UnkRegion_l29ccec& region) {
        fn_71002a9aa0(reinterpret_cast<UnkNamedRecordArray_b0228*>(this),
                      reinterpret_cast<const UnkNamedRecord_b0228*>(&region));
    }
    UnkRegion_l29ccec* Erase(UnkRegion_l29ccec* region) {
        u32 index = region - data;
        fn_71002a6248(reinterpret_cast<CRntVector<UnkNavRecord_ovb0229>*>(this), index);
        return &data[index];
    }
    // The region after this one, which goes if it has no cells.
    UnkRegion_l29ccec* NextAfterCull(UnkRegion_l29ccec* region) {
        return region->cells.count != 0 ? region + 1 : Erase(region);
    }
};

// Whether more than one region has the cell.
static inline bool IsShared(const UnkRegionList_l29ccec* regions, u16 id) {
    s32 n = 0;
    for (const UnkRegion_l29ccec& region : *regions)
        for (u16 cell : region.cells)
            if (cell == id) {
                if (n > 0)
                    return true;
                ++n;
            }
    return false;
}

static inline bool IsNear(f32 a, f32 b) { return a - 0.001f <= b && a + 0.001f >= b; }

// A coordinate rounded to the nearest multiple of the grid cell, away from zero on a tie.
static inline f32 Snap(f32 v) {
    f32 a = __builtin_fabsf(v);
    f32 s = g_unk_7101648c88 * (f32)(s32)(a / g_unk_7101648c88);
    f32 r = a - s > g_unk_7101648c88 * 0.5f ? g_unk_7101648c88 + s : s;
    return r * (f32)((v > 0.0f) - (v < 0.0f));
}

static inline bool IsNear(const UnkVec2Result& v, f32 x, f32 y) { return IsNear(v.x, x) && IsNear(v.y, y); }

// An open polygon has one edge fewer than vertices.
static inline u32 EdgeCount(const UnkPolygon2D* polygon) {
    bool open = !polygon->closed;
    u32 count = polygon->count;
    return count - (open & (count != 0));
}

// The edge before edge i, going round.
static inline UnkSegment2D EdgeBefore(const UnkPolygon2D* polygon, u32 i) {
    return polygon_edges::EdgeAt(polygon, (i != 0 ? i : EdgeCount(polygon)) - 1);
}

inline CVector2D Snap(const CVector2D& p) { return CVector2D{Snap(p.x), Snap(p.y)}; }

static inline void AddCorner(UnkTileOutline* outline, const CVector2D& p) {
    CVector2D snapped = Snap(p);
    UnkTilePoint point = {snapped.x, snapped.y, 0.0f};
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

static inline CVector3D Translation(const base::math::Matrix44& m) { return {m.m[3], m.m[7], m.m[11]}; }

void fn_710029ccec(UnkNavGenerator_ovb0229* self, UnkNavMesh* mesh, UnkRegionList_l29ccec* regions,
                   const UnkTileGroupList_l29ccec* groups) {
    const f32 margin = g_unk_7101648c88 * 0.4f;

    u32 group_index = 0;
    for (UnkTileGroupNode_l29ccec* node = groups->head; node; node = node->next, ++group_index) {
        UnkTileGroup_l29ccec* group = node->group;
        if (!group)
            continue;
        u32 tile_count = group->tile_count;
        for (u32 tile = 0; tile < tile_count; ++tile) {
            UnkEntryInfo* info = fn_7100ca1ea8(group, tile);
            base::FixedVector<UnkTileEdge, 4> edges;
            fn_7100ca2ec4(reinterpret_cast<UnkQueryObj*>(info), reinterpret_cast<UnkTileEdges*>(&edges));
            const CVector2D& corner = reinterpret_cast<const CVector2D&>(edges.At(0).x1);
            UnkNavMeshBox box = {corner, corner};
            box.Include(EndOf(edges.At(1)));
            box.Include(EndOf(edges.At(2)));
            box.Include(EndOf(edges.At(3)));
            box.Expand(margin);

            UnkCellIds_l29ccec cells;
            fn_710027a92c(mesh, &box, 1, 1, 1, reinterpret_cast<UnkNavMeshIdList<1024>*>(&cells));
            if (cells.count == 0)
                continue;
            char name[0x80];
            sprintf(name, "Tile_%03d_%03d", group_index, tile);
            UnkRegion_l29ccec region;
            region.name.ReleaseAndTake(CStrId(name, true));
            region.group = group->id;
            region.tile = tile;
            for (u16 id : cells)
                region.cells.PushBack(id);
            regions->Add(region);
        }
    }

    for (UnkNavRefreshEntry* entry : *fn_71009c0ba4()) {
        UnkItem_l29ccec* item = static_cast<UnkItem_l29ccec*>(entry ? entry->object : nullptr);
        for (u32 stage_index = 0; stage_index < item->stage_count; ++stage_index) {
            UnkStage_l29ccec* stage = fn_71009c0bbc(item, stage_index);
            if (!stage || stage->collider_count == 0)
                continue;
            char name[0x80];
            sprintf(name, "%s_st%02d", item->entity->name.Text(), stage_index);
            UnkRegion_l29ccec region;
            region.name.ReleaseAndTake(CStrId(name, true));
            region.stages.PushBackCopy(UnkStageRef_l29ccec{item, stage_index});

            for (u32 i = 0; i < stage->collider_count; ++i) {
                UnkCollider_l29ccec* collider = stage->vf_0x18(i);
                if (!collider)
                    continue;
                CVector2D size = collider->Bounds().Size();
                if (IsNear(size.x, 0.0f) || IsNear(size.y, 0.0f))
                    continue;
                UnkShape_l29ccec* shape = collider->ShapeOfKind(0x10);
                if (shape && shape->polygon_count == 1) {
                    UnkVec2Result offset = stage->vf_0x28();
                    f32 height = stage->vf_0x30();
                    UnkTileOutline outline;
                    fn_7100119f98(&outline, true);
                    CVector2D position;
                    {
                        CVector3D origin = Translation(fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider)));
                        fn_710007b430(&position, &origin);
                    }
                    const UnkPolygon2D* polygon = shape->polygons;
                    if (fn_71009c5c5c(stage, i)) {
                        for (u32 e = 0; e < EdgeCount(polygon); ++e) {
                            CVector2D point = Add(Add(polygon->vertices[e].pos, position), XY(offset));
                            if (height != 0.0f) {
                                UnkSegment2D edge = polygon_edges::EdgeAt(polygon, e);
                                UnkSegment2D before = EdgeBefore(polygon, e);
                                if (IsNear(fn_7100125e78(&edge), 0.0f, -1.0f) || IsNear(fn_7100125e78(&before), 0.0f, -1.0f))
                                    point.y += height;
                            }
                            AddCorner(&outline, point);
                        }
                    } else {
                        for (u32 e = EdgeCount(polygon) - 1; e < EdgeCount(polygon); --e) {
                            CVector2D point = Add(Add(polygon->vertices[e].pos, position), XY(offset));
                            if (height != 0.0f) {
                                UnkSegment2D edge = polygon_edges::EdgeAt(polygon, e);
                                UnkSegment2D before = EdgeBefore(polygon, e);
                                if (IsNear(fn_7100125e78(&edge), 0.0f, 1.0f) || IsNear(fn_7100125e78(&before), 0.0f, 1.0f))
                                    point.y += height;
                            }
                            AddCorner(&outline, point);
                        }
                    }
                    CRntVector<u16> cells(0xf);
                    fn_710027b384(reinterpret_cast<UnkNavMesh_l27b384*>(mesh),
                                  reinterpret_cast<UnkPolygon_l27b384*>(&outline), 1, true, &cells);
                    for (u16 id : cells)
                        region.cells.PushBack(id);
                    cells.Free();
                } else if (collider->ShapeOfKind(4)) {
                    f32 height = stage->vf_0x30();
                    const UnkNavMeshBox& current = collider->Bounds();
                    UnkNavMeshBox box = {{current.min.x, current.min.y}, {current.max.x, current.max.y}};
                    box.Move(stage->vf_0x28());
                    box.max.x += 0.0f;
                    box.max.y += height;
                    box.max.x = Snap(box.max.x);
                    box.max.y = Snap(box.max.y);
                    box.min.x = Snap(box.min.x);
                    box.min.y = Snap(box.min.y);
                    box.Expand(margin);
                    UnkCellIds_l29ccec cells;
                    fn_710027a92c(mesh, &box, 1, 1, 0, reinterpret_cast<UnkNavMeshIdList<1024>*>(&cells));
                    for (u16 id : cells)
                        region.cells.PushBack(id);
                }
            }
            regions->Add(region);
        }
    }

    CRntVector<u16> shared(0xf);
    for (const UnkRegion_l29ccec& region : *regions)
        for (u16 id : region.cells)
            if (IsShared(regions, id))
                shared.PushBack(id);

    for (u32 i = 0; i < shared.count; ++i) {
        char name[0x80];
        sprintf(name, "Shared_%03d", i);
        UnkRegion_l29ccec region;
        region.name.ReleaseAndTake(CStrId(name, true));
        u16 id = shared.data[i];
        // The cell moves out of the regions that have it; the new one stands for all of them.
        for (UnkRegion_l29ccec& other : *regions) {
            for (u16* cell = other.cells.begin(); other.cells.end() != cell;) {
                if (*cell != id) {
                    ++cell;
                    continue;
                }
                for (const UnkStageRef_l29ccec& stage : other.stages)
                    if (region.FindStage(stage) == region.stages.end())
                        region.stages.PushBackCopy(stage);
                if (other.tile != 0xff)
                    region.tile = other.tile;
                if (other.group != 0)
                    region.group = other.group;
                cell = other.EraseCell(cell);
            }
        }
        UnkRegion_l29ccec* other = regions->begin();
        if (regions->end() != other) {
            other = regions->NextAfterCull(other);
            while (regions->end() != other)
                other = regions->NextAfterCull(other);
        }
        region.cells.PushBack(id);
        regions->Add(region);
    }
    shared.Free();
}
