// CCameraCtrl (tools/tu_map.py unit 2693; the name from reflection): the camera controller's destructor
// body (fn_71010ed260), its set-up from a target, a name and a pose (fn_71010ed5d4), the actor it follows
// (fn_71010ed7e8), the unpossess step that calls the script function named at +0xd0 (fn_71010edd64), the pose
// snapshot (fn_71010ee0f8) and a distance factor towards the player (fn_71010ee560). Names and layouts
// are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CCameraCtrl.h"
#include "game/CGameObject.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;

struct UnkPlayer;

using base::math::CVector3D;

struct UnkCameraVec4_ovb0049 {
    f32 x, y, z, w;
};

// A camera pose: position, target, orientation and two scalars.
struct UnkCameraPose_ovb0049 {
    CVector3D position;
    CVector3D target;
    UnkCameraVec4_ovb0049 rotation;  // w: the field of view (45 by default)
    f32 field_0x28;
    f32 field_0x2c;
};

struct UnkCameraTarget_ovb0049 {
    u8 pad_0x0[0x3c];
    f32 field_0x3c;
    u8 pad_0x40[0x21c];
    f32 scale;  // 0x25c
    f32 time;  // 0x260
    u8 pad_0x264[0x9dc];
    f32 field_0xc40;
};
static_assert(__builtin_offsetof(UnkCameraTarget_ovb0049, field_0xc40) == 0xc40, "layout");

// A string id's entry as its text is read: the text at +0x10 and a count at +0x44 that each read
// bumps (a union member: the original reloads the id's data after it).
struct UnkStringEntry_ovb0049 {
    u8 pad_0x0[0x10];
    const char* text;  // 0x10
    u8 pad_0x18[0x2c];
    union {
        s32 readers;  // 0x44
    };
};

// Three arrays (growth step 10, allocator flags 0xf) and a flag.
struct UnkCameraLists_ovb0049 {
    base::global::CRntVector<void*> field_0x0;
    base::global::CRntVector<void*> field_0x28;
    base::global::CRntVector<void*> field_0x50;
    bool field_0x78;
};
static_assert(sizeof(UnkCameraLists_ovb0049) == 0x80, "lists layout");

struct UnkCameraCtrl_ovb0049 {
    void** vtable;
    u8 pad_0x8[0x8];
    bool field_0x10;
    u8 pad_0x11[0x7];
    u64 camera;
    CStrId name;  // 0x20
    s32 priority;
    f32 field_0x2c;
    f32 setup_fov;
    bool field_0x34;
    bool remove_when_replaced;
    u8 pad_0x36[0x2];
    UnkCameraPose_ovb0049 previous;  // 0x38
    UnkCameraPose_ovb0049 current;   // 0x68
    bool field_0x98;
    u8 pad_0x99[0x3];
    s32 mode;  // 0x9c
    f32 blend;  // 0xa0
    f32 period;  // 0xa4
    f32 interp;
    bool possessed_ahead;
    u8 pad_0xad[0x3];
    WeakHandle* handle;  // 0xb0
    WeakHandle* follow;  // 0xb8
    f32 interp_speed;
    f32 target_interp_speed;
    CStrId sLuaCallbackOnPossess;
    CStrId sLuaCallbackOnUnPossess;  // 0xd0, the script function called with the controller
    UnkCameraLists_ovb0049 field_0xd8;
    UnkCameraLists_ovb0049 field_0x158;  // the controller is told to it (fn_71010eea84)

    void vf_0x90() { reinterpret_cast<void (*)(UnkCameraCtrl_ovb0049*)>(vtable[0x90 / 8])(this); }

    UnkCameraTarget_ovb0049* Target() {
        return reinterpret_cast<UnkCameraTarget_ovb0049*>(handle ? handle->target : nullptr);
    }

    void vf_0x48(f32 time, bool flag) {
        reinterpret_cast<void (*)(UnkCameraCtrl_ovb0049*, f32, bool)>(vtable[0x48 / 8])(this, time, flag);
    }
    void vf_0xf0(f32 time) {
        reinterpret_cast<void (*)(UnkCameraCtrl_ovb0049*, f32)>(vtable[0xf0 / 8])(this, time);
    }
};
static_assert(__builtin_offsetof(UnkCameraCtrl_ovb0049, handle) == 0xb0, "layout");
static_assert(__builtin_offsetof(UnkCameraCtrl_ovb0049, sLuaCallbackOnUnPossess) == 0xd0, "layout");
static_assert(__builtin_offsetof(UnkCameraCtrl_ovb0049, field_0x158) == 0x158, "layout");

void fn_71010eea84(void* list, UnkCameraCtrl_ovb0049* const* ctrl);
void fn_71010e6470(UnkCameraTarget_ovb0049* target, UnkCameraCtrl_ovb0049* ctrl, bool flag, f32 value, f32 fallback);

void fn_71010edd64(UnkCameraCtrl_ovb0049* self) {
    self->possessed_ahead = false;
    self->field_0x34 = false;
    self->field_0x2c = 0.0f;
    self->camera = 0;
    self->vf_0x90();
    UnkCameraCtrl_ovb0049* ctrl = self;
    fn_71010eea84(&self->field_0x158, &ctrl);
    if (self->sLuaCallbackOnUnPossess.data != &g_string_pool->empty) {
        reinterpret_cast<UnkStringEntry_ovb0049*>(self->sLuaCallbackOnUnPossess.data)->readers++;
        const char* name = reinterpret_cast<UnkStringEntry_ovb0049*>(self->sLuaCallbackOnUnPossess.data)->text;
        fn_7100000790(name ? name : g_empty_text, "o", self);
        self->sLuaCallbackOnUnPossess = base::global::CStrId::Empty();
    }
    if (reinterpret_cast<UnkCameraTarget_ovb0049*>(self->handle->target)->field_0xc40 > 0.0f)
        fn_71010e6470(self->Target(), self, true, self->interp_speed, -1.0f);
}

f32 CCameraComponent_GetTargetDepthDistance(UnkCameraTarget_ovb0049* target, UnkPlayer* player, UnkCameraPose_ovb0049* pose, f32 fallback);

f32 fn_71010ee560(UnkCameraCtrl_ovb0049* self) {
    if (!self->Target())
        return 0.0f;
    f32 value;
    if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310))
        value = CCameraComponent_GetTargetDepthDistance(self->Target(), player, &self->current, -1.0f);
    else
        value = -1.0f;
    return value < 1.0f ? 1.0f : value;
}

void fn_71010ee0f8(UnkCameraCtrl_ovb0049* self) {
    self->field_0x2c = 0.0f;
    self->vf_0x48(0.0f, true);
    self->vf_0xf0(0.0f);
    self->previous.position = self->current.position;
    self->previous.target = self->current.target;
    self->previous.rotation = self->current.rotation;
    self->previous.field_0x28 = self->current.field_0x28;
    self->previous.field_0x2c = self->current.field_0x2c;
}

void fn_71010ed7e8(UnkCameraCtrl_ovb0049* self, UnkWeakTarget* target) {
    WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
    AssignRef(&self->follow, handle);
    if (handle && handle->target)
        self->current.rotation.w = reinterpret_cast<UnkCameraTarget_ovb0049*>(handle->target)->field_0x3c;
    else
        self->current.rotation.w = 45.0f;
}

static inline void CopyVec(CVector3D* dst, const CVector3D* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_71010ed5d4(UnkCameraCtrl_ovb0049* self, UnkWeakTarget* target, const CStrId* name,
                   const CVector3D* position, const CVector3D* look, f32 fov, f32 a, f32 b) {
    AssignRef(&self->handle, target ? GetWeakHandle(target) : nullptr);
    self->name = *name;
    CopyVec(&self->current.position, position);
    CopyVec(&self->previous.position, &self->current.position);
    CopyVec(&self->current.target, look);
    CopyVec(&self->previous.target, &self->current.target);
    self->current.rotation.w = fov;
    self->previous.rotation.w = fov;
    self->current.field_0x28 = a;
    self->previous.field_0x28 = a;
    self->current.field_0x2c = b;
    self->previous.field_0x2c = b;
    self->setup_fov = fov;
}

// Releases a string id in two steps (the count is reloaded after the decrement) and leaves the
// pool's empty id.
static inline void ReleaseId(CStrId* id) {
    if (StringPool* pool = g_string_pool) {
        if (id->data && id->data != &pool->empty) {
            --id->data->ref_count;
            if (id->data->ref_count == 0) {
                StringPool_Release(pool, id->data);
                pool = g_string_pool;
            }
        }
        id->data = &pool->empty;
    }
}

static inline void ReleaseRef(WeakHandle* ref) {
    if (ref) {
        if (--ref->ref_count == 0)
            ref->vf_0x10();
    }
}

void fn_71010ed3b4(void* member);

void fn_71010ed260(UnkCameraCtrl_ovb0049* self) {
    self->vtable = reinterpret_cast<void**>(g_unk_7101cb1720 + 0x10);
    fn_71010ed3b4(&self->field_0xd8);
    ReleaseId(&self->sLuaCallbackOnUnPossess);
    ReleaseId(&self->sLuaCallbackOnPossess);
    ReleaseRef(self->follow);
    ReleaseRef(self->handle);
    ReleaseId(&self->name);
    fn_7101043934(self);
}
