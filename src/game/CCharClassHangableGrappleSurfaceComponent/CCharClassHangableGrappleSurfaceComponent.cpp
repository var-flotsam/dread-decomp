// CCharClassHangableGrappleSurfaceComponent: its constructor (fn_7100823fe4). The base constructor
// fn_7100816b28, the class vtable, the float 0.5 at +0x68, an empty string id at +0x70 and the
// float 100 at +0x78, then the object's own vf_0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CCharClassGrapplePointComponent.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a758d8[];

struct UnkHangableGrappleSurface {
    void** vtable;
    u8 pad_0x8[0x60];
    f32 fMagnetSurfaceMaxIntensityOnGrappleNotAllowed;
    u8 pad_0x6c[4];
    CStrId sGrappleHelperColliderId;
    f32 fGrappleHelperMaxSegmentLengthToUseCenter;
};

void fn_7100823fe4(UnkHangableGrappleSurface* self) {
    fn_7100816b28(reinterpret_cast<char*>(self));
    self->vtable = g_unk_7101a758d8 + 2;
    self->fMagnetSurfaceMaxIntensityOnGrappleNotAllowed = 0.5f;
    new (&self->sGrappleHelperColliderId) CStrId(base::global::CStrId::Empty());
    self->fGrappleHelperMaxSegmentLengthToUseCenter = 100.0f;
    reinterpret_cast<void (*)(UnkHangableGrappleSurface*)>(self->vtable[3])(self);
}
