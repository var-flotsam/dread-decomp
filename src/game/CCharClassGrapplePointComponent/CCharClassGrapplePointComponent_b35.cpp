// A constructor in the CCharClassGrapplePointComponent unit: the same shape as fn_7100816cb8 (the base
// constructor fn_71011acd10, the vtable, the flag at +0x58 set, an empty string id at +0x60) without
// the post-construction virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CCharClassComponent.h"
#include "game/CCharClassGrapplePointComponent.h"
#include "game/UnkGrapplePointDef.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_71008bca30;

// Declared as src/game/CCharClassHangableGrappleSurfaceComponent/CCharClassHangableGrappleSurfaceComponent.cpp
// declares it.
void fn_7100816b28(char* raw) {
    UnkGrapplePointDef* self = reinterpret_cast<UnkGrapplePointDef*>(raw);
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->vtable = &g_unk_7101a751e0[2];
    self->field_0x58 = true;
    new (&self->field_0x60) CStrId("", true);
}
