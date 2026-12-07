// Limits the box [min xyz, max xyz] at `box` (six floats) so that it covers the region
// the Chozo Commander's component at +0x240 of the owner stores (at 0x15d1c: two floats and a third
// that replaces the first when the owner's direction is positive), when the global manager's
// camera controller is a boss camera: its fixed 3.0 is written to the controller's 0x344. The z extent
// is clamped to include 0.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::reflection::CClass;

struct UnkObject_7100430830 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkObject_7100430830*)>(vtable[0])(this); }
};

// The camera controller once it tests as a CBossCameraCtrl (fn_710074eca8): the field written here.
struct UnkBossCameraCtrl : UnkCameraCtrl {
    u8 pad_0x28[0x31c];
    f32 field_0x344;
};
static_assert(sizeof(UnkCameraCtrl) == 0x28, "UnkCameraCtrl placeholder layout");

struct UnkOwner_430830 {
    u8 pad_0x0[0x38];
    u8 field_0x38[1];
    u8 pad_0x39[0x207];
    UnkObject_7100430830* field_0x240;
};

struct UnkSelf_7100430830 {
    u8 pad_0x0[8];
    UnkOwner_430830* field_0x8;
};

struct UnkBox_430830 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
};

// NON_MATCHING(minor): the last z clamp (fmaxnm) and its store are scheduled before the paired store
// of the max x/y pair (scheduling only)
void fn_7100430830(UnkSelf_7100430830* self, UnkBox_430830* box) {
    void* holder = fn_7100defcec(g_unk_7101d47310);
    if (!holder)
        return;
    UnkCameraCtrl* camera = fn_71010e2080(holder);
    if (!camera)
        return;
    if (!fn_710009d50c(camera->vf_0x0(), fn_710074eca8()))
        return;
    UnkObject_7100430830* component = self->field_0x8->field_0x240;
    if (!component)
        return;
    if (!fn_710009d50c(component->vf_0x0(), fn_710044e708()))
        return;
    f32* region = reinterpret_cast<f32*>(reinterpret_cast<u64>(component) + 0x15d1c);
    static_cast<UnkBossCameraCtrl*>(camera)->field_0x344 = 3.0f;
    f32 low = region[0];
    f32 high = region[1];
    if (fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->field_0x8->field_0x38)).m[2] > 0.0f)
        low = region[2];
    f32 min_x = box->field_0x0 < low ? box->field_0x0 : low;
    f32 min_y = box->field_0x4 < high ? box->field_0x4 : high;
    box->field_0x0 = min_x;
    box->field_0x4 = min_y;
    box->field_0x8 = __builtin_fminf(box->field_0x8, 0.0f);
    f32 max_x = box->field_0xc > low ? box->field_0xc : low;
    f32 max_y = box->field_0x10 > high ? box->field_0x10 : high;
    box->field_0xc = max_x;
    box->field_0x10 = max_y;
    box->field_0x14 = __builtin_fmaxf(box->field_0x14, 0.0f);
}
