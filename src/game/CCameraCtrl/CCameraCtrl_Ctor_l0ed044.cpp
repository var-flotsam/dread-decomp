// CCameraCtrl (tools/tu_map.py unit 2693): the camera controller's constructor, on the game object
// base: its defaults (two camera views), copies of the default string id and two deferred sets.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "game/CCameraCtrl.h"
#include "game/CGameObject.h"
#include "game/CameraView.h"
#include "types.h"

using base::global::CStrId;

struct UnkState_l0ed044 {
    UnkState_l0ed044() : field_0x0(0), field_0x4(0.0f), field_0x8(0.0f), field_0xc(false), field_0xd(false) {}

    s32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    bool field_0xc;
    bool field_0xd;
};

struct UnkCameraCtrl_l0ed044 {
    void** vtable;
    u8 pad_0x8[0x8];
    bool field_0x10;
    u8 pad_0x11[0x7];
    u64 camera;
    CStrId name;              // 0x20
    UnkState_l0ed044 state;   // 0x28
    CameraView view;          // 0x38
    CameraView dest_view;     // 0x68
    bool field_0x98;
    u8 pad_0x99[0x3];
    s32 update_mode;     // 0x9c
    f32 stepped_interp;    // 0xa0
    f32 update_period;   // 0xa4
    f32 interp;
    bool possessed_ahead;
    u8 pad_0xad[0x3];
    void* camera_component;  // 0xb0
    void* logic_camera;  // 0xb8
    f32 interp_speed;
    f32 target_interp_speed;
    CStrId field_0xc8;
    CStrId sLuaCallbackOnUnPossess;  // 0xd0
    base::DeferredSet<void> field_0xd8;
    base::DeferredSet<void> field_0x158;
};
static_assert(__builtin_offsetof(UnkCameraCtrl_l0ed044, field_0x158) == 0x158, "layout");

static inline void ResetView(CameraView* view) {
    view->position.x = 0.0f;
    view->position.y = 0.0f;
    view->position.z = 0.0f;
    view->direction.x = 0.0f;
    view->direction.y = 0.0f;
    view->direction.z = 0.0f;
    view->up.x = 0.0f;
    view->up.y = 1.0f;
    view->up.z = 0.0f;
    view->fov = 45.0f;
    view->roll = 0.0f;
    view->target_distance = 0.0f;
}

static inline void InitSet(base::DeferredSet<void>* set) {
    new (&set->items) base::global::CRntVector<void*>(0xf);
    new (&set->pending_add) base::global::CRntVector<void*>(0xf);
    new (&set->pending_remove) base::global::CRntVector<void*>(0xf);
    set->locked = false;
}

void fn_71010ed044(UnkBase_7100763ed4* base) {
    fn_7101043904(base);
    UnkCameraCtrl_l0ed044* self = reinterpret_cast<UnkCameraCtrl_l0ed044*>(base);
    self->vtable = reinterpret_cast<void**>(g_unk_7101cb1720 + 0x10);
    self->field_0x10 = true;
    self->camera = 0;
    new (&self->name) CStrId();
    new (&self->state) UnkState_l0ed044();
    ResetView(&self->view);
    ResetView(&self->dest_view);
    self->field_0x98 = true;
    self->update_mode = 1;
    self->stepped_interp = 1.0f;
    self->update_period = 0.15f;
    self->interp = 0.0f;
    self->possessed_ahead = false;
    self->camera_component = nullptr;
    self->logic_camera = nullptr;
    self->interp_speed = -1.0f;
    self->target_interp_speed = -1.0f;
    new (&self->field_0xc8) CStrId(g_empty_str_id);
    new (&self->sLuaCallbackOnUnPossess) CStrId(g_empty_str_id);
    InitSet(&self->field_0xd8);
    InitSet(&self->field_0x158);
}
