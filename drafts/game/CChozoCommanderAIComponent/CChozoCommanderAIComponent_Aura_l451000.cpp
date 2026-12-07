// CChozoCommanderAIComponent (unit 665): updates the commander's aura, switching it on or off from
// the character class's tracks, blending its colour and pushing it to the parts, slots and material.
// Names and layouts are placeholders.

#include "base/color/CColor4F.h"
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

extern "C" float sinf(float);

const base::reflection::CClass* fn_7100c108b8();  // CCharClassCommanderAuraDisabledTrack::refl_GetClass

struct UnkAI_7100454a0c;
void fn_7100454a0c(UnkAI_7100454a0c* self, bool value);

extern const u64 g_unk_7101649710;

using base::color::CColor4F;
using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkAuraParamTarget {
    u8 pad_0x0[0x30];
    CVector4D* field_0x30;
};

struct UnkAuraMaterial {
    u8 pad_0x0[0x16c];
    CVector4D field_0x16c;
    u8 pad_0x17c[0x10];
    CVector4D field_0x18c;
    u8 pad_0x19c[0x64];
    UnkAuraParamTarget* field_0x200;
    u8 pad_0x208[0x8];
    UnkAuraParamTarget* field_0x210;
    u8 pad_0x218[0x28];
    CVector4D field_0x240;
    u8 pad_0x250[0x10];
    CVector4D field_0x260;
    u8 pad_0x270[0x70];
    UnkAuraParamTarget* field_0x2e0;
    u8 pad_0x2e8[0x8];
    UnkAuraParamTarget* field_0x2f0;
};
static_assert(__builtin_offsetof(UnkAuraMaterial, field_0x2f0) == 0x2f0, "layout");

struct UnkAuraMaterialList {
    u8 pad_0x0[0x48];
    UnkAuraMaterial** field_0x48;
};

struct UnkAuraHolder {
    u8 pad_0x0[0x78];
    UnkAuraMaterialList* field_0x78;
};

struct UnkAuraModel {
    u8 pad_0x0[0x138];
    UnkAuraHolder* field_0x138;
};

struct UnkAuraRender {
    u8 pad_0x0[0x50];
    UnkAuraModel* field_0x50;
};

struct UnkAuraOwner {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;
    UnkAuraRender* field_0x228;
    u8 pad_0x230[0x50];
    UnkWorld* field_0x280;
};

struct UnkGrabSlot {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkGrabState {
    u8 pad_0x0[0x680];
    UnkGrabSlot* field_0x680;
};

struct UnkAuraTiming {
    u8 pad_0x0[0x15a0];
    f32 field_0x15a0;
};

struct UnkCommanderAura {
    u8 pad_0x0[0x30];
    UnkAuraOwner* field_0x30;
    u8 pad_0x38[0x149a0 - 0x38];
    UnkAuraTiming* field_0x149a0;
    u8 pad_0x149a8[0x15cf8 - 0x149a8];
    f32 field_0x15cf8;
    bool field_0x15cfc;
    u8 pad_0x15cfd[3];
    f32 field_0x15d00;
    bool field_0x15d04;
    u8 pad_0x15d05[0x15ee8 - 0x15d05];
    f32 field_0x15ee8[3];
    f32 field_0x15ef4[3];
    u8 pad_0x15f00[0x48];
    CVector4D field_0x15f48;
};
static_assert(__builtin_offsetof(UnkCommanderAura, field_0x15cfc) == 0x15cfc, "layout");
static_assert(__builtin_offsetof(UnkCommanderAura, field_0x15ee8) == 0x15ee8, "layout");
static_assert(__builtin_offsetof(UnkCommanderAura, field_0x15f48) == 0x15f48, "layout");

// a at k <= 0, b at k >= 1, in between a * (1 - k) + b * k.
inline UnkVector4D LerpVector(const CVector4D& a, const CVector4D& b, f32 k) {
    if (k >= 1.0f)
        return UnkVector4D(b);
    if (k < 0.0f)
        return UnkVector4D(a);
    UnkVector4D from = fn_710007b5c0(&a, 1.0f - k);
    UnkVector4D to = fn_710007b5c0(&b, k);
    return fn_710007b5ec(&from, &to);
}

inline f32 LerpScalar(f32 a, f32 b, f32 k) {
    if (k >= 1.0f)
        return b;
    if (k < 0.0f)
        return a;
    return k * b + (1.0f - k) * a;
}

inline CColor4F NonNegative(const CVector4D& v) {
    CColor4F c;
    c.r = v.x > 0.0f ? v.x : 0.0f;
    c.g = v.y > 0.0f ? v.y : 0.0f;
    c.b = v.z > 0.0f ? v.z : 0.0f;
    c.a = v.w > 0.0f ? v.w : 0.0f;
    return c;
}

inline void SetPartColor(UnkWorld* world, u64 hash, const CVector4D& color) {
    UnkPart* part = fn_7101152b90(world, hash);
    if (part && fn_710114e668(reinterpret_cast<UnkObject*>(world), reinterpret_cast<u8*>(part)[0xb])) {
        CColor4F c = NonNegative(color);
        fn_7100146c50(reinterpret_cast<UnkMissilePart*>(part), 3, &c, 1);
    }
}

inline void SetParam(CVector4D* param, UnkAuraParamTarget* target, const CVector4D& value) {
    fn_710007b518(param, &value);
    if (target)
        *target->field_0x30 = value;
}

void fn_7100451000(UnkCommanderAura* self, f32 dt) {
    UnkAnimationComponent* anim = self->field_0x30->field_0x220;
    if (!fn_710117b348(anim, fn_7100c108b8())) {
        fn_7100454a0c(reinterpret_cast<UnkAI_7100454a0c*>(self), true);
    } else {
        UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->field_0x30));
        UnkGrabState* grab;
        if (target && (grab = static_cast<UnkGrabState*>(target->field_0x2b0)) && grab->field_0x680 &&
            grab->field_0x680->field_0x10)
            fn_7100454a0c(reinterpret_cast<UnkAI_7100454a0c*>(self), false);
        else if (fn_710117b348(anim, fn_7100cef3e8()))
            fn_7100454a0c(reinterpret_cast<UnkAI_7100454a0c*>(self), true);
    }

    if (!self->field_0x15cfc)
        return;

    f32 t = 1.0f;
    UnkAuraModel* model = self->field_0x30->field_0x228->field_0x50;
    UnkWorld* world = self->field_0x30->field_0x280;
    if (!self->field_0x15d04) {
        t = self->field_0x15cf8 / self->field_0x149a0->field_0x15a0;
        if (t <= 0.0f)
            t = 0.0f;
        else if (t >= 1.0f)
            t = 1.0f;
    }

    CVector4D* color = &self->field_0x15f48;
    UnkVector4D start(0.01f, 0.5f, 1.0f, 1.0f - t);
    UnkVector4D middle(0.5f, 0.01f, 1.0f, 1.0f - t);
    UnkVector4D end(1.0f, 0.01f, 0.05f, 1.0f - t);
    fn_710007b518(color, &start);
    {
        UnkVector4D blended = t < 0.5f ? LerpVector(start, middle, fn_7100076020(t * 2.0f, "q"))
                                       : LerpVector(middle, end, (t - 0.5f) * 2.0f);
        fn_710007b518(color, &blended);
    }

    if (self->field_0x15d04) {
        UnkVector4D disabled(1.0f, 0.3f, 0.01f, 1.0f);
        fn_710007b518(color, &disabled);
    }

    f32 phase = self->field_0x15d00;
    f32 flash = sinf(phase * phase * 3.1415927f) * 0.1f;
    UnkVector4D white(1.0f, 1.0f, 1.0f, 1.0f);
    {
        UnkVector4D flashed = LerpVector(*color, white, flash);
        fn_710007b518(color, &flashed);
    }
    color->w = 1.0f;

    SetPartColor(world, 0xcd8c088ca3509706, *color);
    SetPartColor(world, 0xc8e2db6e5ab2b341, *color);
    SetPartColor(world, 0xa15008ac71c04ab4, *color);
    SetPartColor(world, 0x4b52b657ec3ac52c, *color);
    SetPartColor(world, 0x9b19cd47873a1041, *color);
    SetPartColor(world, 0x19dc0caa1a75110a, *color);

    {
        CColor4F c = NonNegative(*color);
        fn_71001c28f8(reinterpret_cast<UnkSlots*>(self->field_0x30->field_0x228->field_0x50->field_0x138),
                      0x25195ad8ed59d312, 0, &c, 1);
    }
    {
        CColor4F c = NonNegative(*color);
        fn_71001c28f8(reinterpret_cast<UnkSlots*>(self->field_0x30->field_0x228->field_0x50->field_0x138),
                      0x3270e2846c74c5ce, 0, &c, 1);
    }
    {
        CColor4F c = NonNegative(*color);
        fn_71001c28f8(reinterpret_cast<UnkSlots*>(self->field_0x30->field_0x228->field_0x50->field_0x138),
                      0xe3ee289516c72315, 0, &c, 1);
    }

    u32 id = 0xffffffff;
    if (fn_7100199d88(model->field_0x138->field_0x78, &g_unk_7101649710, &id)) {
        UnkAuraMaterial* material = model->field_0x138->field_0x78->field_0x48[id];
        color->w = t;
        SetParam(&material->field_0x260, material->field_0x2f0, *color);
        color->w = 1.0f;
        SetParam(&material->field_0x16c, material->field_0x200, *color);
        {
            CVector4D v = {self->field_0x15ee8[0], self->field_0x15ee8[1], self->field_0x15ee8[2], 0.0f};
            SetParam(&material->field_0x18c, material->field_0x210, v);
        }
        {
            CVector4D v = {self->field_0x15ee8[0], self->field_0x15ee8[1], self->field_0x15ee8[2], 0.0f};
            SetParam(&material->field_0x260, material->field_0x2f0, v);
        }
        {
            CVector4D v = {self->field_0x15ef4[0], self->field_0x15ef4[1], self->field_0x15ef4[2], 0.0f};
            SetParam(&material->field_0x240, material->field_0x2e0, v);
        }
    }

    self->field_0x15d00 = LerpScalar(self->field_0x15d00, 0.0f, dt * 5.0f);
}
