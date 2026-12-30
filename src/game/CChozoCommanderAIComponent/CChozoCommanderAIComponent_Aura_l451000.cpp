// CChozoCommanderAIComponent (unit 665): updates the commander's aura: switches it on or off by the animation's
// tracks, blends its colour by the time left and the flash, and gives the colour to the parts, the model's slots
// and the material.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/color/CColor4F.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CFXComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkSlots.h"
#include "game/UnkTU134.h"
#include "game/UnkTU218.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector3D;
using base::math::CVector4D;
using base::math::UnkVector4D;

// A three-component vector widened with its fourth.
struct UnkWidened_l451000 : CVector4D {
    UnkWidened_l451000(const CVector3D& v, f32 w_) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = w_;
    }
};

struct UnkAI_7100454a0c;
void fn_7100454a0c(UnkAI_7100454a0c* self, bool value);

extern const u64 g_unk_7101649710;

struct UnkAuraParamTarget_l451000 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

// The material's vector parameters, each with the place it is copied to when there is one.
struct UnkAuraMaterial_l451000 {
    u8 pad_0x0[0x16c];
    CVector4D field_0x16c[3];
    u8 pad_0x19c[0x200 - 0x19c];
    UnkAuraParamTarget_l451000* field_0x200[3];
    u8 pad_0x218[0x240 - 0x218];
    CVector4D field_0x240[3];
    u8 pad_0x270[0x2e0 - 0x270];
    UnkAuraParamTarget_l451000* field_0x2e0[3];

    void SetFirst(u32 index, const CVector4D& value) {
        fn_710007b518(&field_0x16c[index], &value);
        if (field_0x200[index])
            *field_0x200[index]->value = value;
    }
    void SetSecond(u32 index, const CVector4D& value) {
        fn_710007b518(&field_0x240[index], &value);
        if (field_0x2e0[index])
            *field_0x2e0[index]->value = value;
    }
};
static_assert(__builtin_offsetof(UnkAuraMaterial_l451000, field_0x2e0) == 0x2e0, "layout");

struct UnkAuraMaterialList_l451000 {
    u8 pad_0x0[0x48];
    UnkAuraMaterial_l451000** materials;  // 0x48
};

struct UnkAuraSlots_l451000 {
    u8 pad_0x0[0x78];
    UnkAuraMaterialList_l451000* list;  // 0x78
};

struct UnkAuraModel_l451000 {
    u8 pad_0x0[0x138];
    UnkAuraSlots_l451000* slots;  // 0x138

    UnkAuraMaterial_l451000* Material(u32 id) const { return slots->list->materials[id]; }
};

struct UnkAuraRender_l451000 {
    u8 pad_0x0[0x50];
    UnkAuraModel_l451000* model;  // 0x50
};

struct UnkGrabSlot_l451000 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkGrabState_l451000 {
    u8 pad_0x0[0x680];
    UnkGrabSlot_l451000* field_0x680;
};

struct UnkAuraTiming_l451000 {
    u8 pad_0x0[0x15a0];
    f32 duration;  // 0x15a0
};

struct UnkAuraState_l451000 {
    bool enabled;  // 0x0
    f32 flash;     // 0x4: from 1 to 0
    bool alerted;  // 0x8
};

struct UnkAuraTimer_l451000 {
    UnkAuraTiming_l451000* timing;  // 0x0
    u8 pad_0x8[0x1358 - 0x8];
    f32 time;                    // 0x1358
    UnkAuraState_l451000 state;  // 0x135c
};

struct UnkAuraColors_l451000 {
    CVector3D field_0x0;
    CVector3D field_0xc;
    u8 pad_0x18[0x48];
    CVector4D color;  // 0x60: the aura's
};

struct UnkCommanderAura_l451000 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x149a0 - 0x38];
    UnkAuraTimer_l451000 timer;  // 0x149a0
    u8 pad_0x15d08[0x15ee8 - 0x15d08];
    UnkAuraColors_l451000 colors;  // 0x15ee8
};
static_assert(__builtin_offsetof(UnkCommanderAura_l451000, timer.state) == 0x15cfc, "layout");
static_assert(__builtin_offsetof(UnkCommanderAura_l451000, colors.color) == 0x15f48, "layout");

// From a (k <= 0) to b (k >= 1).
inline UnkVector4D Lerp_l451000(const CVector4D& a, const CVector4D& b, f32 k) {
    if (k >= 1.0f)
        return UnkVector4D(b);
    if (k < 0.0f)
        return UnkVector4D(a);
    UnkVector4D from = fn_710007b5c0(&a, 1.0f - k);
    UnkVector4D to = fn_710007b5c0(&b, k);
    return fn_710007b5ec(&from, &to);
}

inline f32 Lerp_l451000(f32 a, f32 b, f32 k) {
    if (k >= 1.0f)
        return b;
    if (k < 0.0f)
        return a;
    f32 rest = 1.0f - k;
    return k * b + rest * a;
}

inline f32 UnkClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

inline CColor4F NonNegative_l451000(const CVector4D& v) {
    CColor4F out;
    out.r = UnkClampPositive(v.x);
    out.g = UnkClampPositive(v.y);
    out.b = UnkClampPositive(v.z);
    out.a = UnkClampPositive(v.w);
    return out;
}

// A part of the effect, as far as this file reads it.
struct UnkAuraPart_l451000 {
    u8 pad_0x0[0xb];
    u8 field_0xb;  // what fn_710114e668 checks
};

inline void SetPartColor_l451000(UnkWorld* world, u64 name, const CVector4D& color) {
    UnkPart* part = fn_7101152b90(world, name);
    if (part && fn_710114e668(reinterpret_cast<UnkObject*>(world), reinterpret_cast<const UnkAuraPart_l451000*>(part)->field_0xb)) {
        CColor4F c = NonNegative_l451000(color);
        fn_7100146c50(reinterpret_cast<UnkMissilePart*>(part), 3, &c, 1);
    }
}

inline void SetSlotColor_l451000(UnkAuraModel_l451000* model, u64 key, const CColor4F& color) {
    fn_71001c28f8(reinterpret_cast<UnkSlots*>(model->slots), key, 0, &color, 1);
}

void fn_7100451000(UnkCommanderAura_l451000* self, f32 dt) {
    UnkAuraState_l451000& state = self->timer.state;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!fn_710117b348(animation, fn_7100c108b8())) {
        fn_7100454a0c(reinterpret_cast<UnkAI_7100454a0c*>(self), true);
    } else {
        UnkActor* target = fn_7100d7c990(self->owner);
        UnkGrabState_l451000* grab;
        if (target && (grab = static_cast<UnkGrabState_l451000*>(target->field_0x2b0)) && grab->field_0x680 &&
            grab->field_0x680->field_0x10)
            fn_7100454a0c(reinterpret_cast<UnkAI_7100454a0c*>(self), false);
        else if (fn_710117b348(animation, fn_7100cef3e8()))
            fn_7100454a0c(reinterpret_cast<UnkAI_7100454a0c*>(self), true);
    }

    if (!state.enabled)
        return;

    UnkAuraColors_l451000& colors = self->colors;
    f32 t = 1.0f;
    UnkAuraModel_l451000* model = static_cast<UnkAuraRender_l451000*>(self->owner->field_0x228)->model;
    UnkWorld* world = static_cast<UnkWorld*>(self->owner->field_0x280);
    if (!state.alerted) {
        const UnkAuraTimer_l451000& timer = self->timer;
        t = timer.time / timer.timing->duration;
        if (t <= 0.0f)
            t = 0.0f;
        else if (t >= 1.0f)
            t = 1.0f;
    }

    UnkVector4D start(0.01f, 0.5f, 1.0f, 1.0f - t);
    UnkVector4D middle(0.5f, 0.01f, 1.0f, 1.0f - t);
    UnkVector4D end(1.0f, 0.01f, 0.05f, 1.0f - t);
    fn_710007b518(&colors.color, &start);
    if (t < 0.5f) {
        UnkVector4D blended = Lerp_l451000(start, middle, fn_7100076020(t * 2.0f, "q"));
        fn_710007b518(&colors.color, &blended);
    } else {
        UnkVector4D blended = Lerp_l451000(middle, end, (t - 0.5f) * 2.0f);
        fn_710007b518(&colors.color, &blended);
    }
    if (state.alerted) {
        UnkVector4D orange(1.0f, 0.3f, 0.01f, 1.0f);
        fn_710007b518(&colors.color, &orange);
    }

    f32 flash = sinf(state.flash * state.flash * 3.1415927f);
    UnkVector4D flashed = Lerp_l451000(colors.color, UnkVector4D(1.0f, 1.0f, 1.0f, 1.0f), flash * 0.1f);
    fn_710007b518(&colors.color, &flashed);
    colors.color.w = 1.0f;

    SetPartColor_l451000(world, 0xcd8c088ca3509706, colors.color);
    SetPartColor_l451000(world, 0xc8e2db6e5ab2b341, colors.color);
    SetPartColor_l451000(world, 0xa15008ac71c04ab4, colors.color);
    SetPartColor_l451000(world, 0x4b52b657ec3ac52c, colors.color);
    SetPartColor_l451000(world, 0x9b19cd47873a1041, colors.color);
    SetPartColor_l451000(world, 0x19dc0caa1a75110a, colors.color);

    SetSlotColor_l451000(static_cast<UnkAuraRender_l451000*>(self->owner->field_0x228)->model, 0x25195ad8ed59d312,
                         NonNegative_l451000(colors.color));
    SetSlotColor_l451000(static_cast<UnkAuraRender_l451000*>(self->owner->field_0x228)->model, 0x3270e2846c74c5ce,
                         NonNegative_l451000(colors.color));
    SetSlotColor_l451000(static_cast<UnkAuraRender_l451000*>(self->owner->field_0x228)->model, 0xe3ee289516c72315,
                         NonNegative_l451000(colors.color));

    u32 id = 0xffffffff;
    if (fn_7100199d88(model->slots->list, &g_unk_7101649710, &id)) {
        UnkAuraMaterial_l451000* material = model->Material(id);
        colors.color.w = t;
        material->SetSecond(2, colors.color);
        colors.color.w = 1.0f;
        material->SetFirst(0, colors.color);
        material->SetFirst(2, UnkWidened_l451000(colors.field_0x0, 0.0f));
        material->SetSecond(2, UnkWidened_l451000(colors.field_0x0, 0.0f));
        material->SetSecond(0, UnkWidened_l451000(colors.field_0xc, 0.0f));
    }

    state.flash = Lerp_l451000(state.flash, 0.0f, dt * 5.0f);
}
