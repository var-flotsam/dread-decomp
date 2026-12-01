// UnkTU816 (an E.M.M.I. behaviour): turns the glow effect on or off as the tracked value leaves or
// returns to zero; turning it on tints the effect's material (and, outside mode 2, queues a timed colour
// change on the material FX component). Names and layouts are placeholders.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/UnkDestructors.h"
#include "game/CFXComponent.h"
#include "game/CMaterialFXComponent.h"
#include "game/UnkEmmyScaledPoint.h"
#include "game/UnkTU2712.h"
#include "game/UnkV4_b47.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CStrId;
using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkEmmyAI_l54b93c;
struct UnkFXComponent_ovb51;
struct UnkMaterialFXEntry_b52;
struct UnkMaterialFXVec4_b52;

UnkVector4D fn_710054b4b0(UnkEmmyAI_l54b93c* self);
UnkEmmyPoint4 fn_7100551e4c(UnkEmmyScaledAI* self);
UnkV4_b47 fn_71000307d0(const UnkV4_b47* a, const UnkV4_b47* b);
void fn_71009271d4(UnkMaterialFXEntry_b52* self, const CStrId& id, u32 value, u32 kind,
                   const UnkMaterialFXVec4_b52& a, const UnkMaterialFXVec4_b52& b, f32 f);
void fn_7101156058(UnkFXComponent_ovb51* self, u64 hash, f32 x, f32 y, bool a, bool b, f32 z);
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e33f8;

struct UnkShaderConst_l572ba4 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

struct UnkMaterial_l572ba4 {
    u8 pad_0x0[0x14c];
    CVector4D color;  // 0x14c
    u8 pad_0x15c[0x1f0 - 0x15c];
    UnkShaderConst_l572ba4* colorConst;  // 0x1f0

    // Sets the colour and uploads it to its shader constant, if bound.
    void SetColor(const CVector4D& c) {
        fn_710007b518(&color, &c);
        if (colorConst)
            *colorConst->value = c;
    }
};

struct UnkMaterialList_l572ba4 {
    u8 pad_0x0[0x48];
    UnkMaterial_l572ba4** items;  // 0x48
};

struct UnkMaterialSet_l572ba4 {
    u8 pad_0x0[0x78];
    UnkMaterialList_l572ba4* list;  // 0x78
};

struct UnkFxPart_l572ba4 {
    u8 pad_0x0[0xb];
    u8 index;  // 0xb
    u8 pad_0xc[0x160 - 0xc];
    UnkMaterialSet_l572ba4* materials;  // 0x160
};

struct UnkGlowParams_l572ba4 {
    u8 pad_0x0[0x38];
    bool canStop;  // 0x38
    u8 pad_0x39[0x1b2 - 0x39];
    bool glowEnabled;  // 0x1b2
    u8 pad_0x1b3;
    f32 fadeTime;      // 0x1b4
    f32 stopTime;      // 0x1b8
    f32 holdTime;      // 0x1bc
    f32 changeTime;    // 0x1c0
};

struct UnkEmmyAIComp_l572ba4 {
    virtual const base::reflection::CClass* vf_0x0() const;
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
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual UnkGlowParams_l572ba4* vf_0xd8();
};

struct UnkEmmyActor_l572ba4 {
    u8 pad_0x0[0x280];
    UnkObject* fx;  // 0x280
    UnkMagnetFx_b0086* materialFx;  // 0x288
};

struct UnkEmmyOwner_l572ba4 {
    u8 pad_0x0[0x10];
    UnkEmmyAIComp_l572ba4* ai;  // 0x10
    u8 pad_0x18[0x18];
    UnkEmmyActor_l572ba4* actor;  // 0x30
    u8 pad_0x38[0x29f08 - 0x38];
    s32 mode;  // 0x29f08
};
static_assert(__builtin_offsetof(UnkEmmyOwner_l572ba4, mode) == 0x29f08, "UnkEmmyOwner_l572ba4 layout");

// A material colour change as fn_71009271d4 builds it.
struct UnkColorChange_l572ba4 {
    u8 pad_0x0[0x38];
    union {
        base::UnkStrIdMember id;  // 0x38
    };
    u8 pad_0x40[0x10];
    f32 duration;  // 0x50
    u8 pad_0x54[4];

    UnkColorChange_l572ba4() {}  // built by fn_71009271d4
    ~UnkColorChange_l572ba4() { id.~UnkStrIdMemberOf(); }
};

struct UnkEmmyGlow_l572ba4 {
    u8 pad_0x0[0x20];
    UnkEmmyOwner_l572ba4* owner;  // 0x20
    u8 pad_0x28;
    bool enabled;  // 0x29
    u8 pad_0x2a[0x48 - 0x2a];
    bool on;  // 0x48
    u8 pad_0x49[0x58 - 0x49];
    f32 value;  // 0x58
    u8 pad_0x5c[0x6c - 0x5c];
    bool glowing;  // 0x6c
};

static inline f32 NonNegative(f32 v) { return v <= 0.0f ? 0.0f : v; }

// The colour squared component by component (fn_71000307d0 clamps the product to be non-negative).
static inline UnkV4_b47 Squared(CColor4F c) {
    return fn_71000307d0(reinterpret_cast<const UnkV4_b47*>(&c), reinterpret_cast<const UnkV4_b47*>(&c));
}

static inline bool IsNearZero(f32 v) { return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f; }

// The four components, each clamped to be non-negative, as a colour.
template <class V>
static inline CColor4F NonNegativeColor(const V& v) {
    return CColor4F(NonNegative(v.x), NonNegative(v.y), NonNegative(v.z), NonNegative(v.w));
}

static inline const CColor4F& AsColor(const UnkV4_b47& v) { return reinterpret_cast<const CColor4F&>(v); }

// Turns the glow off, fading it out over the stop time.
static inline void StopGlow(UnkEmmyGlow_l572ba4* self, UnkEmmyAIComp_l572ba4* ai, UnkObject* fx) {
    self->glowing = false;
    if (!fx)
        return;
    fn_7101156058(reinterpret_cast<UnkFXComponent_ovb51*>(fx), 0xddd2c5ec4e0b8138ull, ai->vf_0xd8()->stopTime,
                  1.0f, false, true, 0.0f);
}

void fn_7100572ba4(UnkEmmyGlow_l572ba4* self) {
    UnkEmmyAIComp_l572ba4* ai = self->owner->ai;
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710051e010()))
        return;

    bool show = self->on && ai->vf_0xd8()->glowEnabled && self->enabled && !IsNearZero(self->value);
    UnkEmmyActor_l572ba4* actor = self->owner->actor;
    UnkObject* fx = actor->fx;
    bool glowing = self->glowing;
    if (show) {
        if (!glowing) {
            UnkMagnetFx_b0086* materialFx = actor->materialFx;
            self->glowing = true;
            if (!fx || !materialFx)
                return;
            f32 time = ai->vf_0xd8()->changeTime;
            UnkFxPart_l572ba4* part = reinterpret_cast<UnkFxPart_l572ba4*>(
                fn_7101152b90(reinterpret_cast<UnkWorld*>(fx), 0xddd2c5ec4e0b8138ull));
            if (!part || !fn_710114e680(fx, part->index))
                return;
            UnkMaterial_l572ba4* material = part->materials->list->items[0];

            CColor4F color = NonNegativeColor(fn_710054b4b0(reinterpret_cast<UnkEmmyAI_l54b93c*>(self->owner)));
            color = AsColor(Squared(color));

            if (self->owner->mode == 2) {
                material->SetColor(fn_7100030878(&color));
            } else {
                f32 duration = time - 1.0f / 30.0f;
                CColor4F target = NonNegativeColor(fn_7100551e4c(reinterpret_cast<UnkEmmyScaledAI*>(self->owner)));
                target = AsColor(Squared(target));

                UnkColorChange_l572ba4 change;
                {
                    CStrId name = g_unk_71726e33f8;
                    UnkVector4D from = fn_7100030878(&color);
                    UnkVector4D to = fn_7100030878(&color);
                    fn_71009271d4(reinterpret_cast<UnkMaterialFXEntry_b52*>(&change), name, 0, 0,
                                  reinterpret_cast<const UnkMaterialFXVec4_b52&>(from),
                                  reinterpret_cast<const UnkMaterialFXVec4_b52&>(to), duration);
                }
                change.duration = ai->vf_0xd8()->fadeTime + ai->vf_0xd8()->holdTime;
                material->SetColor(fn_7100030878(&target));
                CMaterialFXComponent_AddOrReplaceColorChange(
                    materialFx, reinterpret_cast<UnkMagnetColorChange_b0086*>(&change));
            }
            fn_7101152c0c(fx, part, self->on, 0);
            fn_7101156bd0(fx, reinterpret_cast<UnkPart*>(part), ai->vf_0xd8()->fadeTime, 0.0f, 1.0f, true, false);
            return;
        }
    } else if (glowing) {
        StopGlow(self, ai, fx);
        return;
    }
    if (ai->vf_0xd8()->canStop)
        StopGlow(self, ai, fx);
}
