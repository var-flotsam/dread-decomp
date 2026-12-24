// CCameraComponent (unit 2691): the component's update. Drops the finished controllers at the front of its list,
// moves its interp towards the front controller's, updates that controller and gives its view, as the camera
// effects change it, to the scene camera. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "game/CActorComponent.h"
#include "game/CCameraComponent.h"
#include "game/CCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU131.h"
#include "game/UnkTU244.h"
#include "game/UnkTU39.h"
#include "reflected/CCameraComponent.h"
#include "reflected/CCameraCtrl.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkMinimapVec3;
void fn_7100205f98(void* xform, f32 fov, f32 near, f32 far, const UnkMinimapVec3* eye);

// The virtual functions of CCameraCtrl that its header does not declare.
struct UnkCamCtrlSlots_l0e3af0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();  // stops the controller
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58(f32 dt);  // updates it
    virtual bool vf_0x60();        // whether it has finished
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();  // removed from the list
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual f32 vf_0xb8();  // the interp it asks for, if above 0
};

struct UnkSceneCam_l0e3af0;

// The virtual functions of CCameraFX that its header does not declare.
struct UnkCamFXSlots_l0e3af0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(f32 dt, UnkSceneCam_l0e3af0* scene, Vector3* position, Vector3* direction, f32* fov,
                         f32* roll);  // changes the view
    virtual bool vf_0x38();           // whether it has finished
    virtual void vf_0x40();
    virtual void vf_0x48();  // removed from the list
};

struct UnkCamParams_l0e3af0 {
    u8 pad_0x0[0x90];
    f32 roll;  // 0x90
    u8 pad_0x94[0x88];
    Vector3 up;  // 0x11c
    u8 pad_0x128[0x156];
    bool field_0x27e;  // while set, the view is left alone
};
static_assert(__builtin_offsetof(UnkCamParams_l0e3af0, up) == 0x11c, "layout");
static_assert(__builtin_offsetof(UnkCamParams_l0e3af0, field_0x27e) == 0x27e, "layout");

struct UnkSceneCam_l0e3af0 {
    u8 pad_0x0[0x20];
    u8 xform[0xfb];  // 0x20
    bool changed;    // 0x11b
    u8 pad_0x11c[0x14];
    UnkCamParams_l0e3af0* params;  // 0x130

    void SetView(f32 fov, f32 near, f32 far, const Vector3& eye) {
        fn_7100205f98(xform, fov, near, far, reinterpret_cast<const UnkMinimapVec3*>(&eye));
    }
    void SetRoll(f32 roll) {
        params->roll = roll;
        changed = true;
    }
    void SetTargetDistance(f32 distance) {
        fn_71001bab1c(params, distance);
        changed = true;
    }
};
static_assert(__builtin_offsetof(UnkSceneCam_l0e3af0, params) == 0x130, "layout");

// The game manager's time scale, which its header does not have.
struct UnkTimeScaled_l0e3af0 {
    u8 pad_0x0[0x6a4];
    f32 time_scale;  // 0x6a4
};

using CtrlList = base::LinkedList<CCameraCtrl*>;
using FXList = base::LinkedList<CCameraFX*>;

static inline UnkCamCtrlSlots_l0e3af0* Slots(CCameraCtrl* ctrl) {
    return reinterpret_cast<UnkCamCtrlSlots_l0e3af0*>(ctrl);
}

static inline UnkSceneCam_l0e3af0* Scene(const CCameraComponent* self) {
    return static_cast<UnkSceneCam_l0e3af0*>(self->field_0x40);
}

static inline Vector3 Copy(const CVector3D& v) {
    Vector3 copy;
    copy.x = v.x;
    copy.y = v.y;
    copy.z = v.z;
    return copy;
}

static inline f32 StepTowards(f32 from, f32 to, f32 step) {
    f32 t = step <= 0.0f ? 0.0f : step >= 1.0f ? 1.0f : step;
    return from + t * (to - from);
}

// Unlinks `node` and frees it; the node after it, or null when it is not in the list.
template <class T>
static inline typename base::LinkedList<T>::Node* Erase(base::LinkedList<T>* list,
                                                        typename base::LinkedList<T>::Node* node) {
    typename base::LinkedList<T>::Node* prev = nullptr;
    typename base::LinkedList<T>::Node* cur = list->first;
    typename base::LinkedList<T>::Node* next;
    typename base::LinkedList<T>::Node* last = nullptr;
    for (;;) {
        if (!cur)
            return nullptr;
        prev = last;
        next = cur->next;
        if (cur == node)
            break;
        last = cur;
        cur = next;
    }
    if (prev) {
        prev->next = next;
        if (list->last == node)
            list->last = prev;
    } else {
        list->first = next;
    }
    if (--list->count == 0) {
        list->first = nullptr;
        list->last = nullptr;
    }
    list->allocator->Free(node);
    return next;
}

void fn_71010e3af0(CCameraComponent* self, f32 dt) {
    if (!fn_710024fbc8(self))
        return;
    if (self->field_0xc24 > 0.0f) {
        self->field_0xc24 -= dt;
        if (self->field_0xc24 <= 0.0f) {
            fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self), false);
            return;
        }
    }
    if (self->bIgnoreSlomo)
        dt /= reinterpret_cast<const UnkTimeScaled_l0e3af0*>(g_unk_7101d47310)->time_scale;
    if (!self->field_0x40)
        return;

    if (self->field_0x270) {
        CCameraCtrl** found = self->field_0x80.Find(GameManagerIdTable().field_0x1080);
        if (found != self->field_0x80.End() && (*found)->bEnabled)
            fn_71010e41e0(self, *found, false);
    }

    CtrlList& list = self->field_0x50;
    CCameraCtrl* ctrl = nullptr;
    bool removed = false;
    CtrlList::Node* node = list.first;
    while (node) {
        ctrl = node->value;
        if (ctrl) {
            if (!Slots(ctrl)->vf_0x60()) {
                if (removed)
                    fn_71010ed948(reinterpret_cast<UnkCam_l450950*>(ctrl), self->field_0x40, false);
                break;
            }
            if (ctrl->camera) {
                Vector3 position = Copy(ctrl->view.position);
                Vector3 direction = Copy(ctrl->view.direction);
                Vector3 up = Copy(ctrl->view.up);
                f32 roll = ctrl->view.roll;
                f32 target_distance = ctrl->view.target_distance;
                if (!Scene(self)->params->field_0x27e) {
                    fn_7100145388(Scene(self), &position);
                    fn_71001453c4(reinterpret_cast<UnkSceneObj_71010e2278*>(Scene(self)),
                                  reinterpret_cast<UnkArg2_71010e2278*>(&direction));
                    Scene(self)->params->up = up;
                    Scene(self)->SetRoll(roll);
                    Scene(self)->SetTargetDistance(target_distance > 1.0f ? target_distance : 1.0f);
                }
                Slots(ctrl)->vf_0x38();
            }
            Slots(node->value)->vf_0x78();
            node = Erase(&list, node);
            removed = true;
        } else {
            node = Erase(&list, node);
        }
    }
    if (!ctrl)
        return;

    self->field_0x26c -= dt;
    f32 interp;
    if (ctrl->target_interp_speed > 0.0f) {
        interp = ctrl->target_interp_speed;
    } else if (self->field_0x26c > 0.0f) {
        interp = self->field_0x268;
    } else if (Slots(ctrl)->vf_0xb8() > 0.0f) {
        interp = Slots(ctrl)->vf_0xb8();
    } else {
        interp = self->fDefaultInterp;
        self->field_0x26c = 0.0f;
    }
    if (self->fCurrentInterpChangeSpeed >= 0.0f) {
        interp = StepTowards(self->fCurrentInterp, interp, dt * self->fCurrentInterpChangeSpeed);
    }
    self->fCurrentInterp = interp;

    // An update may put another controller at the front: that one is updated too.
    for (;;) {
        Slots(ctrl)->vf_0x58(dt);
        CCameraCtrl* front = list.first ? list.first->value : nullptr;
        if (ctrl == front)
            break;
        ctrl = list.first->value;
    }

    Vector3 position = Copy(ctrl->view.position);
    Vector3 direction = Copy(ctrl->view.direction);
    Vector3 up = Copy(ctrl->view.up);
    f32 fov = ctrl->view.fov;
    f32 roll = ctrl->view.roll;
    f32 target_distance = ctrl->view.target_distance;

    FXList& effects = self->field_0xa8;
    if (effects.count != 0) {
        FXList::Node* fx_node = effects.first;
        while (fx_node) {
            UnkCamFXSlots_l0e3af0* fx = reinterpret_cast<UnkCamFXSlots_l0e3af0*>(fx_node->value);
            fx->vf_0x30(dt, Scene(self), &position, &direction, &fov, &roll);
            if (fx->vf_0x38()) {
                fx_node = Erase(&effects, fx_node);
                fx->vf_0x48();
            } else {
                fx_node = fx_node->next;
            }
        }
    }

    if (Scene(self)->params->field_0x27e)
        return;
    Scene(self)->SetView(fov, fn_7100030dec(reinterpret_cast<UnkFloatList_b46a1*>(&self->field_0xf0)),
                         fn_7100030dec(reinterpret_cast<UnkFloatList_b46a1*>(&self->field_0x1a8)), position);
    fn_71001453c4(reinterpret_cast<UnkSceneObj_71010e2278*>(Scene(self)),
                  reinterpret_cast<UnkArg2_71010e2278*>(&direction));
    Scene(self)->params->up = up;
    Scene(self)->SetRoll(roll);
    Scene(self)->SetTargetDistance(target_distance > 1.0f ? target_distance : 1.0f);
}
