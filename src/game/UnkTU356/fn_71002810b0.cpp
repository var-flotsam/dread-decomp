// Unit 356: initialises the navigation-mesh query state: no mesh, empty node lists, a search in
// status 1 with its query at +0x5dc20 set up and no current cell or point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU356.h"
#include "game/UnkTU357.h"
#include "types.h"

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
