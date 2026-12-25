// UnkTU1376 (CDoorLifeComponent's unit): adds a navigation link to the door between the ends of two
// paths. Each end is the cell side at one end of its path, snapped round the corner towards the other
// end; the link is named after the door's entity and a label.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdio>

#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "game/UnkXformNode.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;

struct UnkNode;
struct UnkSelf_2b6280;
struct UnkWeakTarget;
struct UnkPoint2_l2b5aa8;
struct UnkLinkKeys_l2b5aa8;
struct UnkLinkRecord_l2b5aa8;

void fn_71002b6280(UnkSelf_2b6280* self, UnkWeakTarget* other);
void fn_71002b563c(UnkNode* self, const CStrId* name, bool flag, const UnkLinkRecord_l2b5aa8* desc);

extern const CVector2D g_unk_710164b0f0 __attribute__((visibility("hidden")));
extern const base::math::Vector3 g_unk_710164b0f8 __attribute__((visibility("hidden")));

struct UnkEntityName_l8d9648 {
    u8 pad_0x0[0x10];
    const char* text;  // 0x10
    u8 pad_0x18[0x44 - 0x18];
    u32 uses;  // 0x44
};

struct UnkDoorEntity_l8d9648 {
    u8 pad_0x0[0x30];
    UnkEntityName_l8d9648* name;  // 0x30
};

struct UnkDoorLinks_l8d9648 {
    u8 pad_0x0[0x30];
    UnkDoorEntity_l8d9648* entity;  // 0x30
    u8 pad_0x38[0x750 - 0x38];
    base::UnkCountedArray<UnkNode*, 32> links;  // 0x750
};

struct UnkPathStep_l8d9648 {
    u16 cell;
    u8 side;
};

struct UnkNavPath_l8d9648 {
    u8 pad_0x0[0x8];
    UnkPathStep_l8d9648* steps;  // 0x8
    u32 count;                   // 0x10
};

struct UnkLinkBuilder_l8d9648 {
    UnkDoorLinks_l8d9648* door;
    UnkNavMesh* mesh;
    const CRntVector<u16>* entries;
    const UnkLinkKeys_l2b5aa8* keys_a;
    const UnkLinkKeys_l2b5aa8* keys_b;
    const UnkLinkKeys_l2b5aa8* keys_c;
};

// A 2D point that copies itself word by word.
struct UnkEdgePoint_l8d9648 {
    f32 x, y;
    UnkEdgePoint_l8d9648() : x(0), y(0) {}
    UnkEdgePoint_l8d9648(const UnkEdgePoint_l8d9648& o) {
        reinterpret_cast<u32*>(this)[0] = reinterpret_cast<const u32*>(&o)[0];
        reinterpret_cast<u32*>(this)[1] = reinterpret_cast<const u32*>(&o)[1];
    }
    UnkEdgePoint_l8d9648& operator=(const UnkEdgePoint_l8d9648& o) {
        reinterpret_cast<u32*>(this)[0] = reinterpret_cast<const u32*>(&o)[0];
        reinterpret_cast<u32*>(this)[1] = reinterpret_cast<const u32*>(&o)[1];
        return *this;
    }
};

struct UnkEdgeWords_l8d9648 {
    u64 words[4];
};

struct UnkEdgeRest_l8d9648 {
    UnkEdgeWords_l8d9648 value;
    UnkEdgeRest_l8d9648() {
        value.words[0] = 0;
        value.words[1] = 0;
        value.words[2] = 0;
        value.words[3] = 0;
    }
    UnkEdgeRest_l8d9648& operator=(const UnkEdgeRest_l8d9648& o) {
        value = o.value;
        return *this;
    }
};

// A cell's edge record (0x38 bytes), as fn_71002afbe4 returns it.
struct UnkPathEdge_l8d9648 {
    u8 index;
    u8 field_0x1;
    u16 cell;  // 0x2
    u8 side;   // 0x4
    u8 field_0x5;
    u16 field_0x6;
    f32 field_0x8;
    UnkEdgePoint_l8d9648 point;  // 0xc
    UnkEdgeRest_l8d9648 field_0x18;

    UnkPathEdge_l8d9648() : index(0xff), cell(0xffff), side(0xff), field_0x8(0) {}
};

// The link description fn_71002b5aa8 builds (0x100 bytes); fn_71002b6094 destroys it.
struct alignas(8) UnkLinkDesc_l8d9648 {
    u8 pad_0x0[0x41];
    bool field_0x41;
    u8 pad_0x42[0x100 - 0x42];

    ~UnkLinkDesc_l8d9648() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }
};

// No side yet: both points at the origin and no length.
static inline void Clear_l8d9648(UnkNavMeshSideSegment* segment) {
    segment->start.x = 0;
    segment->start.y = 0;
    segment->end.x = 0;
    segment->end.y = 0;
    segment->field_0x10 = -1.0f;
}

struct UnkLinker_l8d8a8c;
struct UnkLink_l8d8a8c;
void fn_71008d9648(UnkLinker_l8d8a8c* linker, const UnkLink_l8d8a8c* from, bool from_forward,
                   const UnkLink_l8d8a8c* to, bool to_forward, const char* label) {
    auto* self = reinterpret_cast<UnkLinkBuilder_l8d9648*>(linker);
    auto* from_path = reinterpret_cast<const UnkNavPath_l8d9648*>(from);
    auto* to_path = reinterpret_cast<const UnkNavPath_l8d9648*>(to);
    UnkDoorLinks_l8d9648* door = self->door;

    // Each end of the link is its path's first or last side, whichever lies higher (forward) or lower.
    const UnkPathStep_l8d9648* from_first = &from_path->steps[0];
    UnkNavMeshCell* from_first_cell = fn_710027a33c(self->mesh, from_first->cell);
    UnkNavMeshSideSegment from_first_side;
    Clear_l8d9648(&from_first_side);
    fn_71002afea8(from_first_cell, &from_first->side, &from_first_side);
    const UnkEdgePoint_l8d9648 from_start = reinterpret_cast<const UnkEdgePoint_l8d9648&>(from_first_side.start);
    const u32 from_last_index = from_path->count - 1;
    const UnkPathStep_l8d9648* from_last = &from_path->steps[from_last_index];
    UnkNavMeshCell* from_last_cell = fn_710027a33c(self->mesh, from_last->cell);
    UnkNavMeshSideSegment from_last_side;
    Clear_l8d9648(&from_last_side);
    fn_71002afea8(from_last_cell, &from_last->side, &from_last_side);
    const UnkEdgePoint_l8d9648 from_end = reinterpret_cast<const UnkEdgePoint_l8d9648&>(from_last_side.end);
    UnkEdgePoint_l8d9648 from_point;
    UnkPathEdge_l8d9648 from_edge;
    if ((from_forward && from_start.y > from_end.y) || (!from_forward && from_start.y < from_end.y)) {
        from_point = from_start;
        from_edge = *reinterpret_cast<const UnkPathEdge_l8d9648*>(fn_71002afbe4(from_first_cell, &from_first->side));
    } else {
        from_point = from_end;
        from_edge = *reinterpret_cast<const UnkPathEdge_l8d9648*>(fn_71002afbe4(from_last_cell, &from_last->side));
    }

    const UnkPathStep_l8d9648* to_first = &to_path->steps[0];
    UnkNavMeshCell* to_first_cell = fn_710027a33c(self->mesh, to_first->cell);
    UnkNavMeshSideSegment to_first_side;
    Clear_l8d9648(&to_first_side);
    fn_71002afea8(to_first_cell, &to_first->side, &to_first_side);
    const UnkEdgePoint_l8d9648 to_start = reinterpret_cast<const UnkEdgePoint_l8d9648&>(to_first_side.start);
    const u32 to_last_index = to_path->count - 1;
    const UnkPathStep_l8d9648* to_last = &to_path->steps[to_last_index];
    UnkNavMeshCell* to_last_cell = fn_710027a33c(self->mesh, to_last->cell);
    UnkNavMeshSideSegment to_last_side;
    Clear_l8d9648(&to_last_side);
    fn_71002afea8(to_last_cell, &to_last->side, &to_last_side);
    const UnkEdgePoint_l8d9648 to_end = reinterpret_cast<const UnkEdgePoint_l8d9648&>(to_last_side.end);
    UnkEdgePoint_l8d9648 to_point;
    UnkPathEdge_l8d9648 to_edge;
    if ((to_forward && to_start.y > to_end.y) || (!to_forward && to_start.y < to_end.y)) {
        to_point = to_start;
        to_edge = *reinterpret_cast<const UnkPathEdge_l8d9648*>(fn_71002afbe4(to_first_cell, &to_first->side));
    } else {
        to_point = to_end;
        to_edge = *reinterpret_cast<const UnkPathEdge_l8d9648*>(fn_71002afbe4(to_last_cell, &to_last->side));
    }

    // Each end moves round the corner of its cell towards the other.
    u32 from_towards = 0;
    if ((from_forward && from_point.x < to_point.x) || (!from_forward && from_point.x > to_point.x))
        from_towards = 1;
    u16 from_cell = 0xffff;
    u8 from_side = 0xff;
    const bool from_moved = fn_710027c460(self->mesh, from_edge.cell, from_edge.side, from_towards != 0,
                                          &g_unk_710164b0f0, 0, &from_cell, &from_side);
    if (from_moved) {
        from_edge.cell = from_cell;
        from_edge.side = from_side;
    }
    u32 to_towards = 0;
    if ((to_forward && from_point.x > to_point.x) || (!to_forward && from_point.x < to_point.x))
        to_towards = 1;
    u16 to_cell = 0xffff;
    u8 to_side = 0xff;
    const bool to_moved = fn_710027c460(self->mesh, to_edge.cell, to_edge.side, to_towards != 0,
                                        &g_unk_710164b0f0, 0, &to_cell, &to_side);
    if (to_moved) {
        to_edge.cell = to_cell;
        to_edge.side = to_side;
    }
    UnkLinkDesc_l8d9648 desc;
    fn_71002b5aa8(reinterpret_cast<UnkLinkRecord_l2b5aa8*>(&desc), &from_edge.cell, &from_edge.side,
                  reinterpret_cast<const UnkPoint2_l2b5aa8*>(&from_point), &g_unk_710164b0f8, 0, &to_edge.cell,
                  &to_edge.side, reinterpret_cast<const UnkPoint2_l2b5aa8*>(&to_point), &g_unk_710164b0f8, 0,
                  &g_empty_str_id, false, 0, 0, false, false, 0, self->entries, self->keys_a, self->keys_b,
                  self->keys_c);
    fn_71002b6280(reinterpret_cast<UnkSelf_2b6280*>(&desc), reinterpret_cast<UnkWeakTarget*>(door->entity));
    desc.field_0x41 = true;

    UnkDoorEntity_l8d9648* entity = door->entity;
    entity->name->uses++;
    const char* text = entity->name->text;
    char name[0x100];
    sprintf(name, "%s [%s]", text ? text : g_empty_text, label);
    UnkNode* link = static_cast<UnkNode*>(AllocateObject(0x110, 4));
    CStrId id(name, true);
    fn_71002b563c(link, &id, true, reinterpret_cast<const UnkLinkRecord_l2b5aa8*>(&desc));
    door->links.begin()[door->links.count] = link;
    ++door->links.count;
}
