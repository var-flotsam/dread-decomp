// CCameraCtrl (tools/tu_map.py unit 2693): the camera controller's constructor, on the game object
// base: its defaults (two camera views), copies of the default string id and two deferred sets.
// Names and layouts are placeholders.
#include <new>

#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "game/CCameraCtrl.h"
#include "game/CGameObject.h"
#include "game/CameraView.h"
#include "types.h"

using base::global::CStrId;

extern char g_unk_7101cb1720[];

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
    u64 field_0x18;
    CStrId name;              // 0x20
    UnkState_l0ed044 state;   // 0x28
    CameraView view;          // 0x38
    CameraView dest_view;     // 0x68
    bool field_0x98;
    u8 pad_0x99[0x3];
    s32 mode;     // 0x9c
    f32 blend;    // 0xa0
    f32 period;   // 0xa4
    f32 field_0xa8;
    bool field_0xac;
    u8 pad_0xad[0x3];
    void* handle;  // 0xb0
    void* follow;  // 0xb8
    f32 field_0xc0;
    f32 field_0xc4;
    CStrId field_0xc8;
    CStrId on_reset;  // 0xd0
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
    view->field_0x18.x = 0.0f;
    view->field_0x18.y = 1.0f;
    view->field_0x18.z = 0.0f;
    view->fov = 45.0f;
    view->field_0x28 = 0.0f;
    view->field_0x2c = 0.0f;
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
    self->field_0x18 = 0;
    new (&self->name) CStrId();
    new (&self->state) UnkState_l0ed044();
    ResetView(&self->view);
    ResetView(&self->dest_view);
    self->field_0x98 = true;
    self->mode = 1;
    self->blend = 1.0f;
    self->period = 0.15f;
    self->field_0xa8 = 0.0f;
    self->field_0xac = false;
    self->handle = nullptr;
    self->follow = nullptr;
    self->field_0xc0 = -1.0f;
    self->field_0xc4 = -1.0f;
    new (&self->field_0xc8) CStrId(g_empty_str_id);
    new (&self->on_reset) CStrId(g_empty_str_id);
    InitSet(&self->field_0xd8);
    InitSet(&self->field_0x158);
}
