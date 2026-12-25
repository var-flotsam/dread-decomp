// CCameraComponent's unit (tools/tu_map.py): applies a logic camera (CLogicCamera) to the controller
// its sControllerID names (its v3Position and v3Dir when bStatic), its fFovX to the component and, when asked, its
// fDefaultInterp too. When asked, it then has that controller, if enabled, take its place by priority
// (fn_71010e41e0), unless it is already the current one and enabled.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkParallelFind.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CCameraComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "reflected/CCameraComponent.h"
#include "reflected/CCameraCtrl.h"
#include "types.h"

using base::global::CStrId;

using base::math::CVector3D;

// The logic camera fn_7100df2404 of the game manager finds by name.
struct UnkCamCtrl_ovb5 {
    u8 pad_0x0[0x18];
    CStrId id;                      // 0x18
    bool bStatic;                   // 0x20
    CVector3D field_0x24;  // 0x24
    CVector3D field_0x30;  // 0x30
    f32 field_0x3c;
    u8 pad_0x40[0x8];
    f32 field_0x48;
};
static_assert(__builtin_offsetof(UnkCamCtrl_ovb5, field_0x48) == 0x48, "layout");

// A camera controller of the component.
struct UnkCamObject_l0e5da4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0(const CVector3D* value);
    virtual void vf_0xa8(const CVector3D* value);
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100(UnkCamCtrl_ovb5* ctrl);
};

// The component's current controller, or null without one.
static inline CCameraCtrl* Current(const CCameraComponent* self) {
    return self->ctrls_by_priority.first ? self->ctrls_by_priority.first->value : nullptr;
}

// The id of the current controller, the empty id without one.
static inline const CStrId& CurrentId(const CCameraComponent* self) {
    CCameraCtrl* object = Current(self);
    return object == nullptr ? base::global::CStrId::Empty() : object->name;
}

static inline bool SameId(const CStrId& a, const CStrId& b) {
    return a.data == b.data;
}

void fn_71010e5da4(CCameraComponent* self, UnkCamCtrl_ovb5* ctrl, bool flag, bool a, bool b) {
    CCameraCtrl* object = UnkParallelFind(&self->ctrls, ctrl->id);
    if (ctrl->bStatic && object) {
        reinterpret_cast<UnkCamObject_l0e5da4*>(object)->vf_0xa0(&ctrl->field_0x24);
        reinterpret_cast<UnkCamObject_l0e5da4*>(object)->vf_0xa8(&ctrl->field_0x30);
    }
    self->default_fov = ctrl->field_0x3c;
    if (a)
        self->fDefaultInterp = ctrl->field_0x48;
    if (object)
        reinterpret_cast<UnkCamObject_l0e5da4*>(object)->vf_0x100(ctrl);

    const CStrId& currentId = CurrentId(self);
    CCameraCtrl* current = Current(self);
    bool noCurrent = !self->ctrls_by_priority.first || !self->ctrls_by_priority.first->value;
    if (!b)
        return;
    // Already current: nothing to do while it is enabled, except for the "ANIMATED" one (the table's id at +0x7c8).
    if (!noCurrent && SameId(currentId, ctrl->id)) {
        if (!SameId(currentId, GameManagerIdTable().field_0x7c8) && current->bEnabled)
            return;
    }
    CCameraCtrl** slot = UnkParallelFindSlot(&self->ctrls, ctrl->id);
    if (slot != self->ctrls.End() && (*slot)->bEnabled)
        fn_71010e41e0(self, *slot, flag);
}
