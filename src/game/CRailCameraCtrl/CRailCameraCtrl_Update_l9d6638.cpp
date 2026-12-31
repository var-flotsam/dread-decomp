// CRailCameraCtrl unit (tools/tu_map.py unit 1497): the per-frame step. Finds where the player is on the rail, runs
// the controllers of the logic cameras of the two rail nodes around that point, and blends their views by the
// position between the nodes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCameraComponent.h"
#include "game/CCameraCtrl.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CLogicCamera.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct CSynchronizedBlockCameraCtrl;
void fn_71007642d4(CSynchronizedBlockCameraCtrl* self, f32 t, bool flag);

struct UnkBreakablePart;
struct UnkRefl_fn_71003aff78;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71003aff78>(void*);

// A camera's position and direction.
struct UnkRailPose_l9d77cc {
    base::math::Vector3 pos;
    base::math::Vector3 dir;
    UnkRailPose_l9d77cc() : pos(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 0.0f) {}
};

// The component that carries a rail node's logic camera.
struct UnkLogicCameraComponent_l9d6638 {
    u8 pad_0x0[0x30];
    CLogicCamera camera;  // 0x30
};

// A camera controller (CCameraCtrl) with the virtual slots called here.
struct UnkRailCam_l9d6638 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(f32 dt, bool flag);
    virtual void vf_0x50();
    virtual void vf_0x58(f32 dt);
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0(f32 value);
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100(CLogicCamera* logic_camera);
    u8 pad_0x8[0x10];
    void* camera;  // 0x18
    u8 pad_0x20[0x18];
    UnkRailPose_l9d77cc view;  // 0x38
};
static_assert(__builtin_offsetof(UnkRailCam_l9d6638, view) == 0x38, "layout");

// The controller named "METROID" (CMetroidCameraCtrl), whose vtable (0x7101a83ae0) has its own slots 0x48 and 0x58 and
// the base's slot 0xd0.
struct UnkMetroidCam_l9d6638 : UnkRailCam_l9d6638 {
    void vf_0x48(f32 dt, bool flag) override;
    void vf_0x58(f32 dt) override;
};

struct UnkRailNode_l9d6638 {
    u8 pad_0x0[0x18];
    u8 field_0x18[8];  // the link to the node's logic camera
};

struct UnkRail_l9d6638 {
    void** vtable;

    s32 vf_0x28() { return reinterpret_cast<s32 (*)(UnkRail_l9d6638*)>(vtable[0x28 / 8])(this); }
    UnkRailNode_l9d6638* vf_0x30(s32 index) {
        return reinterpret_cast<UnkRailNode_l9d6638* (*)(UnkRail_l9d6638*, s32)>(vtable[0x30 / 8])(this, index);
    }
};

struct UnkCameraRail;
void fn_7100c03dd0(UnkCameraRail* self, const CVector3D* point, s32* outIndex, f32* outFraction,
                   CVector3D* outClosest, f32* outDistance);

struct UnkRailPlayer_l9d6638 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkRailCameraCtrl_l9d6638 {
    u8 pad_0x0[0x18];
    void* camera;  // 0x18
    u8 pad_0x20[0x14];
    bool possessed;  // 0x34
    u8 pad_0x35[3];
    UnkRailPose_l9d77cc view;  // 0x38
    u8 pad_0x50[0x18];
    UnkRailPose_l9d77cc dest_view;  // 0x68
    u8 pad_0x80[0x30];
    WeakHandle* camera_component;  // 0xb0
    u8 pad_0xb8[0x1e8];
    WeakHandle* rail;  // 0x2a0
    s32 segment;       // 0x2a8
    f32 fraction;      // 0x2ac
    u8 pad_0x2b0[0x10];
    UnkRailCam_l9d6638* field_0x2c0;
    UnkRailPose_l9d77cc from;  // 0x2c8
    UnkRailPose_l9d77cc to;    // 0x2e0
};
static_assert(__builtin_offsetof(UnkRailCameraCtrl_l9d6638, rail) == 0x2a0, "layout");
static_assert(__builtin_offsetof(UnkRailCameraCtrl_l9d6638, to) == 0x2e0, "layout");

s32 fn_71009d6d2c(UnkRailCameraCtrl_l9d6638* self, CVector3D* closest, s32 index, f32 fraction, f32 dt);
UnkRailPose_l9d77cc fn_71009d77cc(f32 t, const UnkRailPose_l9d77cc* a, const UnkRailPose_l9d77cc* b);

static inline void FindSegment(UnkRail_l9d6638* rail, const UnkRailPlayer_l9d6638* player, s32* index, f32* fraction,
                               Vector3* closest) {
    const Vector3 position(player->x, player->y, player->z);
    fn_7100c03dd0(reinterpret_cast<UnkCameraRail*>(rail), reinterpret_cast<const CVector3D*>(&position), index,
                  fraction, reinterpret_cast<CVector3D*>(closest), nullptr);
}

static inline UnkLogicCameraComponent_l9d6638* LogicCameraOf(UnkRailNode_l9d6638* node) {
    UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(node->field_0x18));
    return reinterpret_cast<UnkLogicCameraComponent_l9d6638*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_71003aff78>(target ? target->field_0x10 : nullptr));
}

// The controller the logic camera names, from the camera component.
static inline UnkRailCam_l9d6638* ControllerOf(UnkRailCameraCtrl_l9d6638* self,
                                               UnkLogicCameraComponent_l9d6638* component) {
    UnkWeakTarget* cameras = self->camera_component ? self->camera_component->target : nullptr;
    return reinterpret_cast<UnkRailCam_l9d6638*>(
        fn_71010e389c(reinterpret_cast<CCameraComponent*>(cameras), &component->camera.sControllerID.data));
}

static inline void SetCamera(UnkRailCam_l9d6638* controller, UnkRailCameraCtrl_l9d6638* self) {
    if (!controller->camera)
        fn_71010ed948(reinterpret_cast<UnkCam_l450950*>(controller), self->camera, true);
}

// Whether the logic camera's controller is the one named "METROID".
static inline bool IsMetroid(const CLogicCamera* camera) {
    return camera->sControllerID == GameManagerIdTable().field_0x17e0;
}

// Steps the "METROID" controller by the frame's time.
static inline void Step(UnkMetroidCam_l9d6638* controller, f32 dt, bool reset) {
    if (reset) {
        controller->vf_0x48(0.0f, true);
        controller->vf_0xd0(-1.0f);
    } else if (dt > 0.0f) {
        controller->vf_0x58(dt);
    }
}

// Puts any other controller at the logic camera's position, and along its direction when it is the one named "FIXED".
static inline void Place(UnkRailCam_l9d6638* controller, const CLogicCamera* camera) {
    controller->view.pos = reinterpret_cast<const Vector3&>(camera->v3Position);
    if (camera->sControllerID == GameManagerIdTable().field_0x17e8)
        controller->view.dir = reinterpret_cast<const Vector3&>(camera->v3Dir);
    controller->vf_0x58(0.0f);
}

void fn_71009d6638(UnkRailCameraCtrl_l9d6638* self, f32 dt, bool reset) {
    fn_71007642d4(reinterpret_cast<CSynchronizedBlockCameraCtrl*>(self), dt, reset);
    auto* player = reinterpret_cast<UnkRailPlayer_l9d6638*>(fn_7100dec788(g_unk_7101d47310));
    if (player && self->possessed) {
        auto* rail = reinterpret_cast<UnkRail_l9d6638*>(self->rail->target);
        s32 index = 0;
        f32 fraction = 0.0f;
        Vector3 closest(0.0f, 0.0f, 0.0f);
        FindSegment(rail, player, &index, &fraction, &closest);
        s32 count = rail->vf_0x28();
        if (count > 3) {
            if (self->segment == 0 && index == count - 2) {
                self->segment = index;
                self->fraction = fraction;
            } else if (self->segment == count - 2 && index == 0) {
                self->segment = 0;
                self->fraction = fraction;
            }
        }
        index = fn_71009d6d2c(self, reinterpret_cast<CVector3D*>(&closest), index, fraction, dt);
        UnkRailNode_l9d6638* node_a = rail->vf_0x30(index);
        UnkRailNode_l9d6638* node_b = rail->vf_0x30(index + 1);
        self->field_0x2c0 = nullptr;
        if (node_a && node_b) {
            UnkLogicCameraComponent_l9d6638* component_a = LogicCameraOf(node_a);
            UnkLogicCameraComponent_l9d6638* component_b = LogicCameraOf(node_b);
            UnkRailCam_l9d6638* controller_a = ControllerOf(self, component_a);
            UnkRailCam_l9d6638* controller_b = ControllerOf(self, component_b);
            if (controller_a && controller_b) {
                CLogicCamera* camera_a = &component_a->camera;
                CLogicCamera* camera_b = &component_b->camera;
                const bool same_controller = controller_a == controller_b;
                const bool same_camera = component_a == component_b;
                if (self->segment != index) {
                    SetCamera(controller_a, self);
                    controller_a->vf_0x100(camera_a);
                    SetCamera(controller_b, self);
                    if (!same_camera)
                        controller_b->vf_0x100(camera_b);
                }
                self->segment = index;
                if (!same_camera && same_controller)
                    controller_a->vf_0x100(camera_a);

                if (!IsMetroid(camera_a))
                    Place(controller_a, camera_a);
                else
                    Step(static_cast<UnkMetroidCam_l9d6638*>(controller_a), dt, reset);
                self->from = controller_a->view;
                if (same_camera || self->fraction <= 0.0f) {
                    self->dest_view = self->from;
                    self->field_0x2c0 = controller_a;
                    if (reset)
                        self->view = self->dest_view;
                    return;
                }
                if (same_controller)
                    controller_a->vf_0x100(camera_b);
                if (!IsMetroid(camera_b))
                    Place(controller_b, camera_b);
                else
                    Step(static_cast<UnkMetroidCam_l9d6638*>(controller_b), dt, reset);
                self->to = controller_b->view;
                if (self->fraction >= 1.0f) {
                    self->dest_view = self->to;
                    self->field_0x2c0 = controller_b;
                    if (reset)
                        self->view = self->dest_view;
                    return;
                }
                if (same_controller)
                    self->field_0x2c0 = controller_a;
            }
        }
        self->dest_view = fn_71009d77cc(self->fraction, &self->from, &self->to);
    }
    if (reset)
        self->view = self->dest_view;
}
