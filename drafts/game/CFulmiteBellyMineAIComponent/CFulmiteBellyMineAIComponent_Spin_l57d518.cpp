// CFulmiteBellyMineAIComponent unit: spins the mine's bone-control entry about Z by an angle that grows
// with the travelled distance (its sign from the facing), then applies the rotated transform to the entry.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU399.h"
#include "game/UnkTU54.h"
#include "game/UnkWaterEntry_b57.h"
#include "game/UnkWaterLevel_b57.h"
#include "game/UnkWaterSub_b57.h"
#include "game/animtree/CBoneControl.h"
#include "types.h"

struct UnkEntity;
struct UnkLookAtPosControl_b69;

extern __attribute__((visibility("hidden"))) char g_unk_71726e4758[];

bool fn_71002d603c(UnkLookAtPosControl_b69* self);
base::math::Matrix44 fn_7100078e54(f32 a, f32 b, f32 c);
void fn_71002e28d0(UnkWaterEntry_b57* entry, const UnkWaterLevel_b57* level);

struct UnkBoneEntry_l57d518 {
    void** vtable;
    u8 pad_0x8[0x48];
    u8 field_0x50;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkBoneEntry_l57d518*)>(vtable[0])(this);
    }
    void vf_0x78() { reinterpret_cast<void (*)(UnkBoneEntry_l57d518*)>(vtable[0x78 / 8])(this); }
};

struct UnkMineOwner_l57d518 {
    u8 pad_0x0[0x220];
    UnkWaterSub_b57* field_0x220;
    UnkEntity* field_0x228;
    u8 pad_0x230[0x37c - 0x230];
    f32 radius;  // 0x37c
};

struct UnkMineSource_l57d518 {
    u8 pad_0x0[0x1d8];
    base::math::Vector3 pos;  // 0x1d8
};

struct UnkMineSpin_l57d518 {
    UnkMineSource_l57d518* source;
    u8 pad_0x8[0x30];
    base::math::Vector3 pos;  // 0x38
    u8 pad_0x44[0x4];
    f32 facing;  // 0x48
    u8 pad_0x4c[0x30];
    base::math::Vector3 angles;  // 0x7c
};
static_assert(__builtin_offsetof(UnkMineSpin_l57d518, angles) == 0x7c, "layout");

struct UnkFulmiteBellyMine_l57d518 {
    u8 pad_0x0[0x30];
    UnkMineOwner_l57d518* owner;
    u8 pad_0x38[0x146c8 - 0x38];
    UnkMineSpin_l57d518 spin;  // 0x146c8
};
static_assert(__builtin_offsetof(UnkFulmiteBellyMine_l57d518, spin) == 0x146c8, "layout");

static inline UnkBoneEntry_l57d518* FindBoneEntry_l57d518(UnkFulmiteBellyMine_l57d518* self) {
    if (!self->owner->field_0x220)
        return nullptr;
    UnkBoneEntry_l57d518* e =
        reinterpret_cast<UnkBoneEntry_l57d518*>(fn_71002d57ac(self->owner->field_0x220->field_0x40, g_unk_71726e4758));
    return e && fn_710009d50c(e->vf_0x0(), fn_71002e2544()) ? e : nullptr;
}

void fn_710057d518(UnkFulmiteBellyMine_l57d518* self, f32 distance) {
    UnkBoneEntry_l57d518* entry = FindBoneEntry_l57d518(self);
    if (!entry)
        return;

    UnkMineSpin_l57d518* spin = &self->spin;
    f32 circumference = self->owner->radius * 6.2831855f;
    spin->pos = spin->source->pos;
    spin->angles.x = 0.0f;
    spin->angles.y = 0.0f;
    spin->angles.z = __builtin_fabsf(spin->pos.x) * distance / circumference *
                     (spin->facing > 0.0f ? -3.1415927f : 3.1415927f);
    spin->angles = WrapAngles3ToPi(&spin->angles);

    UnkWaterLevel_b57 xform = fn_71002e2958(reinterpret_cast<UnkWaterEntry_b57*>(entry));
    if (!fn_71002d603c(reinterpret_cast<UnkLookAtPosControl_b69*>(entry)))
        fn_71011735e8(self->owner->field_0x228, &entry->field_0x50, reinterpret_cast<base::math::Matrix44*>(&xform), 0);

    base::math::Matrix44 rotation = fn_7100078e54(spin->angles.x, spin->angles.y, spin->angles.z);
    *reinterpret_cast<base::math::Matrix44*>(&xform) =
        fn_71000127c8(rotation, *reinterpret_cast<base::math::Matrix44*>(&xform));
    fn_71002e28d0(reinterpret_cast<UnkWaterEntry_b57*>(entry), &xform);
    entry->vf_0x78();
}
