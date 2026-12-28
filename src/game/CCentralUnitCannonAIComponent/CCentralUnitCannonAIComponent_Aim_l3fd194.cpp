// CCentralUnitCannonAIComponent unit: points the cannon's look-at control at a spot 100 units from the
// model's reference point, along the given angle in the xy plane.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU399.h"
#include "game/animtree/CAnimTreeControl.h"
#include "game/animtree/CBoneControl.h"
#include "game/animtree/CLookAtPosControl.h"
#include "types.h"

#include <math.h>

using base::reflection::CClass;

struct UnkLookAt_l3fd194 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkLookAt_l3fd194*)>(vtable[0])(this); }
    void vf_0x78() { reinterpret_cast<void (*)(UnkLookAt_l3fd194*)>(vtable[15])(this); }
    UnkLookAtPosControl_b69* PosControl() { return reinterpret_cast<UnkLookAtPosControl_b69*>(this); }
};

struct UnkCharClass_l3fd194 {
    u8 pad_0x0[0x40];
    void* field_0x40;  // the registry of the animation controls
};

struct UnkCannonAI_l3fd194 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
};

extern __attribute__((visibility("hidden"))) char g_unk_71726c3100[];
extern const u64 g_unk_71016493c8;

struct UnkSelf_71003fd0b0;
void fn_71003fd194(UnkSelf_71003fd0b0* ai, f32 angle) {
    UnkCannonAI_l3fd194* self = reinterpret_cast<UnkCannonAI_l3fd194*>(ai);
    UnkCharClass_l3fd194* charClass = static_cast<UnkCharClass_l3fd194*>(self->actor->field_0x220);
    if (!charClass)
        return;
    UnkLookAt_l3fd194* control =
        reinterpret_cast<UnkLookAt_l3fd194*>(fn_71002d57ac(charClass->field_0x40, g_unk_71726c3100));
    if (!control)
        return;
    if (!fn_710009d50c(control->vf_0x0(), fn_71002e6474()))
        return;
    if (!fn_71002d603c(control->PosControl()))
        control->vf_0x78();

    f32 dx = cosf(angle);
    f32 dy = sinf(angle);
    f32 dz = 0.0f;
    f32 inv = 1.0f / (__builtin_sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    dx *= inv;
    dy *= inv;
    dz *= inv;

    UnkActor* actor = self->actor;
    f32 x = actor->field_0x44, y = actor->field_0x54, z = actor->field_0x64;
    base::math::CVector3D origin = {x, y, z};
    fn_710117364c(actor->field_0x228, &g_unk_71016493c8, reinterpret_cast<UnkGrappleAnswer_b50*>(&origin));

    base::math::CVector3D target;
    target.x = dx * 100.0f + origin.x;
    target.y = dy * 100.0f + origin.y;
    target.z = dz * 100.0f + origin.z;
    CLookAtPosControl_SetTargetPos(control->PosControl(), target, -1.0f);
    fn_71002e288c(control, 0x76e11b22aad62dadULL);
}
