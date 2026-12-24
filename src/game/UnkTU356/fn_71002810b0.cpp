// Unit 356: initialises the navigation-mesh query state: no mesh, empty node lists, a search in
// status 1 with its query at +0x5dc20 set up and no current cell or point. Names and layouts are
// placeholders.
#include "game/UnkTU356.h"
#include "game/UnkTU357.h"
#include "types.h"

// The query state (0x5ddf0 bytes; UnkNavMeshManager.h has it as storage).
struct UnkNavMeshState_0x5ddf0 {
    void* mesh;
    u32 open_count;  // +0x8
    u8 pad_0xc[0x258c - 0xc];
    u32 closed_count;  // +0x258c
    u8 pad_0x2590[0x4b10 - 0x2590];
    // The node pool: free node pointers, then the node records.
    u32 free_count;  // +0x4b10
    u8 pad_0x4b14[0x7094 - 0x4b14];
    u32 node_count;  // +0x7094
    u8 pad_0x7098[0x5dc18 - 0x7098];
    // The search.
    u32 status;  // +0x5dc18
    u8 pad_0x5dc1c[4];
    u8 query[0x1b8];  // +0x5dc20
    void* field_0x5ddd8;
    u16 cell;  // +0x5dde0
    u8 side;   // +0x5dde2
    u8 pad_0x5dde3;
    f32 point[2];  // +0x5dde4
    f32 field_0x5ddec;
};
static_assert(__builtin_offsetof(UnkNavMeshState_0x5ddf0, closed_count) == 0x258c, "layout");
static_assert(__builtin_offsetof(UnkNavMeshState_0x5ddf0, node_count) == 0x7094, "layout");
static_assert(__builtin_offsetof(UnkNavMeshState_0x5ddf0, status) == 0x5dc18, "layout");
static_assert(sizeof(UnkNavMeshState_0x5ddf0) == 0x5ddf0, "layout");

void fn_71002810b0(UnkNavMeshState_0x5ddf0* self) {
    self->mesh = nullptr;
    self->open_count = 0;
    self->closed_count = 0;
    self->free_count = 0;
    self->node_count = 0;
    self->status = 1;
    fn_710028659c(reinterpret_cast<UnkNavQuery*>(self->query));
    self->field_0x5ddd8 = nullptr;
    self->cell = 0xffff;
    self->side = 0xff;
    self->point[0] = 0.0f;
    self->point[1] = 0.0f;
    self->field_0x5ddec = 0.0f;
}
