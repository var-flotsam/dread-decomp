// Unit 356: initialises the navigation-mesh query state: no mesh, empty node lists, a search in
// status 1 with its query at +0x5dc20 set up and no current cell or point. Names and layouts are
// placeholders.
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU356.h"
#include "game/UnkTU357.h"
#include "types.h"

void fn_71002810b0(UnkNavMeshState_0x5ddf0* self) {
    self->mesh = nullptr;
    self->open_count = 0;
    self->closed_count = 0;
    self->others_count = 0;
    self->node_count = 0;
    self->status = 1;
    fn_710028659c(reinterpret_cast<UnkNavQuery*>(self->query));
    self->found_point[0] = 0.0f;
    self->found_point[1] = 0.0f;
    self->cell = 0xffff;
    self->side = 0xff;
    self->found_distance = 0.0f;
    self->found_direction[0] = 0.0f;
    self->found_direction[1] = 0.0f;
}
