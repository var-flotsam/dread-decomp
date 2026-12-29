// CCameraComponent's unit (tools/tu_map.py, the name from reflection). The controller whose
// interpolation speed (its +0xc4) is set for a time (+0xc48, through its weak handle) with the time left (+0xc40,
// counted down to -1) and the values at +0x25c/+0x264; the lookup of an entry by id in the parallel arrays at
// +0x80/+0x88/+0x90 (with fn_71010e41e0 when the entry's flag is set); the clean-up that
// takes off the playing effects (+0xa8), calls slot 0x68 of every controller and drops the reference to the camera
// collision (+0xc38, a weak handle); the depth distance to a target less a margin (the target's z counts as 0 while
// the player's character class tracks CCharClassForceCameraDetphEntityPositionZeroTrack);
// applying the logic camera a name gives (fn_7100df2404 of the game manager, then
// fn_71010e5da4), also as a reflected function; the CAnimatedCameraCtrl entry under the id table's
// id at +0x7c8 (fn_71010ea4fc); and the shutdown step that unregisters +0x280 and drops the entries
// and their ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkParallelFind.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAnimatedCameraCtrl.h"
#include "game/CCameraComponent.h"
#include "game/CComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2732.h"
#include "game/UnkTU39.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCameraComponent.h"
#include "reflected/CCameraCtrl.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::UnkReflValue;

struct UnkCamTarget_ovb5 {
    u8 pad_0x0[0xc4];
    f32 target_interp_speed;
};

static inline UnkCamTarget_ovb5* Current(CCameraComponent* self) {
    return self->timed_interp_ctrl ? reinterpret_cast<UnkCamTarget_ovb5*>(self->timed_interp_ctrl->target) : nullptr;
}

void fn_71010e6470(CCameraComponent* self, UnkCamTarget_ovb5* target, bool both, f32 a, f32 b) {
    if (Current(self) != target)
        return;
    self->timed_interp_time = -1.0f;
    target->target_interp_speed = a;
    if (both)
        self->fCurrentInterp = a;
    self->fCurrentInterpChangeSpeed = b;
}

bool fn_71010e63ec(CCameraComponent* self, UnkCamTarget_ovb5* target, f32 a, f32, f32 dt) {
    if (Current(self) != target)
        return false;
    f32 t = self->timed_interp_time - dt;
    self->timed_interp_time = !(t <= -1.0f) ? t : -1.0f;
    if (self->timed_interp_time > 0.0f)
        return false;
    if (Current(self) == target) {
        self->timed_interp_time = -1.0f;
        target->target_interp_speed = a;
        self->fCurrentInterpChangeSpeed = -1.0f;
    }
    return true;
}

struct UnkCamListener_ovb5 {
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
};

void fn_71010e4168(CCameraComponent* self, const CStrId* id, bool flag) {
    CCameraCtrl** slot = UnkParallelFindSlot(&self->ctrls, *id);
    if (slot != self->ctrls.End() && (*slot)->bEnabled)
        fn_71010e41e0(self, *slot, flag);
}

void fn_71010e20b0(CCameraComponent* self) {
    using List = base::LinkedList<CCameraFX*>;
    List& list = self->effects;
    for (List::Node* it = list.first; it; it = it->next)
        reinterpret_cast<UnkCamListener_ovb5*>(it->value)->vf_0x48();
    for (List::Node* it = list.first; it;) {
        List::Node* next = it->next;
        list.allocator->Free(it);
        it = next;
    }
    list.count = 0;
    list.first = list.last = nullptr;
    for (CCameraCtrl** it = self->ctrls.values; it != self->ctrls.values + self->ctrls.count; ++it)
        reinterpret_cast<UnkCamListener_ovb5*>(*it)->vf_0x68();
    ResetRef(&self->camera_collision);
}

struct UnkPlayer;
struct UnkDropCameraVec3;

using base::math::CVector3D;

struct UnkPlayerView_ovb5 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;
};

f32 CCameraComponent_GetTargetDepthDistance(CCameraComponent* self, UnkPlayer* target, const CVector3D* pos,
                                            f32 margin) {
    if (!(self->target_depth_override < 0.0f))
        return self->target_depth_override;
    if (!target)
        return 0.0f;
    if (!(margin >= 0.0f))
        margin = self->target_depth_margin;
    f32 z = reinterpret_cast<const CVector3D*>(fn_7100d7c9f4(target))->z;
    if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
        if (UnkAnimationComponent* cls = reinterpret_cast<UnkPlayerView_ovb5*>(player)->field_0x220) {
            if (fn_710117b348(cls, fn_7100cfa6b8()))
                z = 0.0f;
        }
    }
    f32 d = __builtin_fabsf(z - pos->z) - margin;
    return !(d <= 1.0f) ? d : 1.0f;
}

void fn_71010e51e4(CCameraComponent* self) {
    auto* ctrl = reinterpret_cast<UnkCameraCtrl*>(
        UnkParallelFind(&self->ctrls, GameManagerIdTable().field_0x7c8));
    if (ctrl && ctrl->vf_0x0() == fn_71010e7f90())
        fn_71010ea4fc(ctrl);
}

struct UnkCamBuiltId_ovb5 {
    union {
        CStrId id;
    };

    explicit UnkCamBuiltId_ovb5(const CRntString& str) { CStrId_ConstructFromRntString(&id, str, true); }
    ~UnkCamBuiltId_ovb5() { id.~CStrId(); }
};

void fn_71010e64a4(CCameraComponent* self, const CRntString& name, bool flag) {
    UnkCamCtrl_ovb5* ctrl = fn_7100df2404(g_unk_7101d47310, UnkCamBuiltId_ovb5(name).id);
    if (ctrl)
        fn_71010e5da4(self, ctrl, flag, true, true);
}

static inline void* ArgPtr_ovb5(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

void fn_71010e76f0(char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    auto* target = static_cast<CCameraComponent*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    const CRntString* name = static_cast<const CRntString*>(ArgPtr_ovb5(&a[0]));
    const u8* flag = static_cast<const u8*>(ArgPtr_ovb5(&a[1]));
    fn_71010e64a4(target, *name, *flag);
}

struct UnkCamTarget2_ovb5 : UnkWeakTarget {
    u8 pad_0x8[0xb8];
    f32 interp_speed;
    f32 target_interp_speed;
};

void fn_71010e6278(CCameraComponent* self, UnkCamTarget2_ovb5* target, f32 a, f32 b, f32 time) {
    UnkCamTarget2_ovb5* cur = self->timed_interp_ctrl ? static_cast<UnkCamTarget2_ovb5*>(self->timed_interp_ctrl->target) : nullptr;
    if (cur && cur != target)
        cur->target_interp_speed = cur->interp_speed;
    WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
    AssignRef(&self->timed_interp_ctrl, handle);
    self->timed_interp_time = time;
    target->target_interp_speed = a;
    if (b < 0.0f)
        self->fCurrentInterp = a;
    self->fCurrentInterpChangeSpeed = b;
}

struct UnkHandleOwner_71010c4230;

struct UnkCamObj_ovb5 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
};

void fn_71010e1ef4(CCameraComponent* self) {
    if (!g_unk_7172729910) {
        void* p = AllocateObject(0x2208, 0x3f);
        fn_710119aee8(p);
        g_unk_7172729910 = p;
    }
    fn_710119ae24(g_unk_7172729910, &self->input_listener, true);
    if (self->ctrls_by_priority.first) {
        if (auto* first = reinterpret_cast<UnkCamObj_ovb5*>(self->ctrls_by_priority.first->value))
            first->vf_0x38();
    }
    UnkRenderManager* render = g_unk_7101d47300;
    auto* object = static_cast<UnkSceneObject*>(self->camera);
    fn_71002199d8(render, reinterpret_cast<UnkItemBase_71011a91c4*>(object ? &object->field_0x8 : nullptr), 0);
    self->camera = nullptr;
    auto& ctrls = self->ctrls;
    for (CCameraCtrl** it = ctrls.values; it != ctrls.values + ctrls.count; ++it) {
        if (*it)
            reinterpret_cast<UnkCamObj_ovb5*>(*it)->vf_0x10();
    }
    if (ctrls.count && ctrls.keys) {
        for (u64 i = 0; i < ctrls.count; ++i)
            ctrls.keys[i].Reset();
    }
    ctrls.count = 0;
    fn_7100030ce0(&self->near_values);
    fn_7100030ce0(&self->far_values);
    fn_71010c4230(reinterpret_cast<UnkHandleOwner_71010c4230*>(self));
}
