// CCameraComponent's unit (tools/tu_map.py unit 2691): the component's constructor. Builds the base
// component, the lists of controllers in play and of playing effects, the controllers by id, the near and far
// distances set by name and the input listener, then sets the two distances' defaults (100 and 60000).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCameraComponent.h"
#include "game/CComponent.h"
#include "game/CPhotoModeCameraCtrl.h"
#include "game/UnkTU39.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

// An empty list: its virtual table, no nodes, the default allocator and the flags its nodes are allocated with.
template <class T>
static inline void InitList(base::LinkedList<T>* list, char* vtable) {
    *reinterpret_cast<char**>(list) = vtable + 0x10;
    list->count = 0;
    list->first = nullptr;
    list->last = nullptr;
    list->allocator = GetDefaultAllocator();
    list->allocation_flags = 0x13;
}

void fn_71010e19ac(CCameraComponent* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    *reinterpret_cast<char**>(self) = g_unk_7101cb1390 + 0x10;
    self->camera = nullptr;
    self->depth = -1.0f;
    self->target_depth_override = -1.0f;

    InitList(&self->ctrls_by_priority, g_unk_7101cb1510);

    self->ctrls.values = nullptr;
    self->ctrls.keys = nullptr;
    self->ctrls.count = 0;
    self->ctrls.capacity = 0;
    self->ctrls.step = 10;
    self->ctrls.flags = 5;
    self->ctrls.allocator = GetDefaultAllocator();
    fn_71010e7a04(&self->ctrls, 10);

    InitList(&self->effects, g_unk_7101cb1530);

    self->setup_fov = 45.0f;
    self->setup_near = 100.0f;
    self->setup_far = 60000.0f;
    self->default_fov = 45.0f;
    self->default_roll = 0.0f;
    self->fDefaultNear = 100.0f;
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(&self->near_values));
    self->fDefaultFar = 60000.0f;
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(&self->far_values));

    self->fDefaultInterp = 1.0f;
    self->fCurrentInterp = 1.0f;
    self->ctrl_update_timer = 1.0f;
    self->fCurrentInterpChangeSpeed = -1.0f;
    self->override_interp = 0.0f;
    self->override_interp_time = 0.0f;
    self->use_free_camera = false;
    self->target_depth_margin = 500.0f;
    fn_71009ca9fc(&self->input_listener, "CameraComponent", 0xc003f0);
    self->bIgnoreSlomo = false;
    self->disable_timer = -1.0f;
    self->sound_listener_overridden = false;
    self->sound_listener_override = 0;
    self->previous_camera_collision = nullptr;
    self->camera_collision = nullptr;
    self->timed_interp_time = 0.0f;
    self->timed_interp_ctrl = nullptr;
    self->input_listener.heard_while_paused = true;

    fn_7100030ce0(&self->near_values);
    fn_7100030fc0(&self->near_values, g_unk_7172a045f0, 100.0f);
    fn_7100030ce0(&self->far_values);
    fn_7100030fc0(&self->far_values, g_unk_7172a045f0 + 8, 60000.0f);
}
