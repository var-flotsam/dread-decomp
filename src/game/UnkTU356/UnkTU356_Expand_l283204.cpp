// From unit 356: expands a search node, offering every link of its cell (first the extra links of the
// state's table, then the mesh's own) to the open list when the link's test passes. Names and
// layouts are placeholders.
#include "types.h"

struct UnkNavMeshQueryState;
struct UnkNavPathNode;
struct UnkObject_0x100;
struct UnkUnit357Object;

struct UnkSize2f {
    f32 x, y;
    UnkSize2f(f32 x, f32 y) : x(x), y(y) {}
    UnkSize2f(const UnkSize2f& o) : x(o.x), y(o.y) {}
};

UnkSize2f fn_7100286a0c(UnkUnit357Object* self, u32 arg);
u32 fn_710028340c(UnkNavMeshQueryState* self, u16 cell, u8 side, UnkNavPathNode* parent,
                  const UnkObject_0x100* data);

// A link of a cell (0x100 bytes, the payload a search node carries).
struct UnkNavLink {
    u8 field_0x0;
    u8 side;
    u16 cell;
    u8 pad_0x4[0x1c - 0x4];
    u8 to_side;
    u8 pad_0x1d;
    u16 to_cell;
    u8 pad_0x20[0x100 - 0x20];
};
static_assert(sizeof(UnkNavLink) == 0x100, "UnkNavLink layout");

// A mesh link: a header before the link payload.
struct UnkNavMeshLink {
    u8 pad_0x0[8];
    UnkNavLink link;
};

template <class T>
struct UnkNavLinkList {
    T* data;
    u32 count;

    T* begin() const { return data; }
    T* end() const { return data + count; }
};

struct UnkNavMeshLinks {
    u8 pad_0x0[0x3b0];
    UnkNavLinkList<UnkNavMeshLink*>** lists;  // per cell

    UnkNavLinkList<UnkNavMeshLink*>* Links(u16 cell) const { return lists[cell]; }
};

struct UnkNavExtraLinks {
    UnkNavLinkList<UnkNavLink>** lists;  // per cell

    UnkNavLinkList<UnkNavLink>* Links(u16 cell) const { return lists[cell]; }
};

bool fn_71002b63a0(UnkNavLink* link, UnkNavMeshLinks* mesh, const UnkSize2f& size, u32 a, u32 kind, void* b,
                   void* c, bool d);
bool fn_71002b5708(UnkNavMeshLink* link, UnkNavMeshLinks* mesh, const UnkSize2f& size, u32 a, u32 kind, u32 e,
                   void* b, void* c);

struct UnkNavNodeHead {
    u8 pad_0x0[0x100];
    u16 cell;
    u8 side;
    u32 kind;
    u32 field_0x108;
};

struct UnkNavSearchState {
    UnkNavMeshLinks* mesh;
    u8 pad_0x8[0x5dc20 - 0x8];
    u8 size_source[0x60];  // +0x5dc20
    u32 field_0x5dc80;
    u8 pad_0x5dc84[0x5dd7c - 0x5dc84];
    u32 field_0x5dd7c;
    u8 pad_0x5dd80[0x5dd98 - 0x5dd80];
    UnkNavExtraLinks* extra;  // +0x5dd98
    u8 pad_0x5dda0[0x5ddb0 - 0x5dda0];
    void* field_0x5ddb0;
    void* field_0x5ddb8;
};
static_assert(__builtin_offsetof(UnkNavSearchState, field_0x5dc80) == 0x5dc80, "UnkNavSearchState layout");
static_assert(__builtin_offsetof(UnkNavSearchState, field_0x5dd7c) == 0x5dd7c, "UnkNavSearchState layout");
static_assert(__builtin_offsetof(UnkNavSearchState, extra) == 0x5dd98, "UnkNavSearchState layout");
static_assert(__builtin_offsetof(UnkNavSearchState, field_0x5ddb0) == 0x5ddb0, "UnkNavSearchState layout");

u32 fn_7100283204(UnkNavSearchState* self, UnkNavNodeHead* node) {
    UnkNavMeshLinks* mesh = self->mesh;
    if (mesh == nullptr)
        return 0;

    UnkUnit357Object* sizer = reinterpret_cast<UnkUnit357Object*>(self->size_source);
    UnkNavMeshQueryState* query = reinterpret_cast<UnkNavMeshQueryState*>(self);
    UnkNavPathNode* parent = reinterpret_cast<UnkNavPathNode*>(node);

    if (self->extra != nullptr) {
        UnkNavLinkList<UnkNavLink>* list = self->extra->Links(node->cell);
        if (list != nullptr) {
            for (UnkNavLink* link = list->begin(); link != list->end(); ++link) {
                if (node->kind == 1 || (link->cell == node->cell && link->side == node->side)) {
                    if (fn_71002b63a0(link, mesh, fn_7100286a0c(sizer, node->field_0x108), self->field_0x5dc80,
                                      node->kind, self->field_0x5ddb0, self->field_0x5ddb8, true)) {
                        fn_710028340c(query, link->to_cell, link->to_side, parent,
                                      reinterpret_cast<UnkObject_0x100*>(link));
                    }
                }
            }
        }
    }

    UnkNavLinkList<UnkNavMeshLink*>* list = self->mesh->Links(node->cell);
    if (list != nullptr) {
        for (UnkNavMeshLink** it = list->begin(); it != list->end(); ++it) {
            UnkNavMeshLink* link = *it;
            if (node->kind == 1 || (link->link.cell == node->cell && link->link.side == node->side)) {
                if (fn_71002b5708(link, mesh, fn_7100286a0c(sizer, node->field_0x108), self->field_0x5dc80,
                                  node->kind, self->field_0x5dd7c, self->field_0x5ddb0, self->field_0x5ddb8)) {
                    fn_710028340c(query, link->link.to_cell, link->link.to_side, parent,
                                  reinterpret_cast<UnkObject_0x100*>(&link->link));
                }
            }
        }
    }
    return 0;
}
