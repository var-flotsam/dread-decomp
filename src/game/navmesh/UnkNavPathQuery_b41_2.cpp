// A path query (tools/tu_map.py unit 1130, no class name). fn_7100706818: its constructor; keeps the
// owner (+0x10), builds the three paths (+0x30, +0x12ab8, +0x25540, fn_71002acfe4) and two embedded
// listeners at +0x37ff8 and +0x38020 that point back at the query.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1130.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game/navmesh/UnkSelf_nq41.h"
#include "types.h"

extern void* g_unk_7101a6bfd8[];
extern void* g_unk_7101a6bfa0[];
extern void* g_unk_7101a6bf68[];

void fn_7100706818(UnkSelf_nq41* self, void* owner) {
    self->field_0x8 = 0;
    self->owner = static_cast<UnkPathOwner_b67a4d*>(owner);
    self->vtable = &g_unk_7101a6bfd8[2];
    self->field_0x18 = 0;
    self->field_0x20 = 0;
    self->field_0x28 = 0;
    fn_71002acfe4(&self->path_0x30);
    fn_71002acfe4(&self->path_0x12ab8);
    fn_71002acfe4(&self->path_0x25540);
    self->field_0x37fc8 = -1;
    self->field_0x37fcc = 0;
    self->field_0x37fd0 = 0;
    self->field_0x37fd4 = 0;
    self->field_0x37fd8 = 0;
    self->field_0x37fdc = 1;
    self->field_0x37fe0 = 0;
    self->field_0x37fe8 = 0;
    self->field_0x37ff0 = 0;
    self->listener_a.field_0x8 = 0.5f;
    self->listener_a.vtable = &g_unk_7101a6bfa0[2];
    self->listener_a.field_0x20 = 0;
    self->listener_b.field_0x8 = 0.5f;
    self->listener_b.vtable = &g_unk_7101a6bf68[2];
    self->listener_a.owner = self;
    self->listener_b.owner = self;
}
