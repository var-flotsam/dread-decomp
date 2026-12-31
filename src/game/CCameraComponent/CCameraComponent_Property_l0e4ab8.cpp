// CCameraComponent's unit (tools/tu_map.py unit 2691): the property handler. The current
// controller gets the first look at the property; then the component sets itself up from three floats and two
// objects (Init), has a named controller, if enabled, take its place by priority (ChangeCameraMode), stops the camera
// animation (StopCameraAnimation), gives or sets two floats (Depth, DefaultInterp) or sets a flag (IgnoreSlomo).
// Other keys go to the base handler (fn_71010c4250).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "base/global/CStrId.h"
#include "game/CCameraComponent.h"
#include "game/UnkComponent.h"
#include "reflected/CCameraComponent.h"
#include "reflected/CCameraCtrl.h"
#include "types.h"

using namespace unk_prop;

struct UnkCamera_l0e4ab8 {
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
    virtual s32 OnProperty(UnkProp* p);  // vf_0x98; -1 when not handled
};

u32 CCameraComponent_HandleProperty(CCameraComponent* self, UnkProp* p) {
    if (auto* front = self->ctrls_by_priority.first) {
        if (auto* camera = reinterpret_cast<UnkCamera_l0e4ab8*>(front->value)) {
            s32 result = camera->OnProperty(p);
            if (result != -1)
                return result;
        }
    }
    if (Is(p, GameManagerIdTable().field_0x1458) && p->set) {
        f32 x, y, z;
        UnkArg1_71010e2278* a1;
        UnkArg2_71010e2278* a2;
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "fffoo", &x, &y, &z, &a1, &a2);
        CCameraComponent_CreateSceneObjectAndControllers(self, a1, a2, x, y, z);
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0xa80) && p->set) {
        char buf[0x80];
        u8 flag;
        CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "sb", buf, &flag);
        CStrId id(buf, true);
        bool on = flag;
        CCameraCtrl** it = self->ctrls.Find(id);
        if (it != self->ctrls.End() && (*it)->bEnabled)
            fn_71010e41e0(self, *it, on);
        return true;
    }
    if (Is(p, GameManagerIdTable().field_0x2228) && p->set) {
        fn_71010e51e4(self);
        return true;
    }
    if (!p->set && Is(p, GameManagerIdTable().field_0xdc0))
        return CRntFile_WriteFormat(p->stream, "f", (f64)self->depth) != 0;
    if (p->set && Is(p, GameManagerIdTable().field_0xdc0))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "f", &self->depth) != 0;
    if (!p->set && Is(p, GameManagerIdTable().field_0xda0))
        return CRntFile_WriteFormat(p->stream, "f", (f64)self->fDefaultInterp) != 0;
    if (p->set && Is(p, GameManagerIdTable().field_0xda0))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "f", &self->fDefaultInterp) != 0;
    if (p->set && Is(p, GameManagerIdTable().field_0x13d0))
        return CRntFile_ReadFormat(reinterpret_cast<base::global::CRntFile*>(p->stream), "b", &self->bIgnoreSlomo) != 0;
    return fn_71010c4250(reinterpret_cast<UnkBaseComponent*>(self), reinterpret_cast<UnkComponentProp*>(p));
}
