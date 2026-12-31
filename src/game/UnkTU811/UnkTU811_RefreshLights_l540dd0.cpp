// UnkTU811 (CEmmyAIComponent's unit): sets the radii of the E.M.M.I.'s four perception circles (one per
// state; called lamps here) and its vision cone from the configuration, and shows or hides each.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "game_s2/UnkChargeComponent.h"
#include "types.h"

struct UnkStateHolder816;
struct UnkToggle_b62a3;
struct UnkCone_l540dd0;
struct UnkLamp_l540dd0;

void fn_7100572698(UnkStateHolder816* self, s32 state);
void fn_71005726c0(UnkToggle_b62a3* self, bool on);
void fn_7100572a48(UnkLamp_l540dd0* self, f32 range);
void fn_7100573ed0(UnkCone_l540dd0* self, f32 length);
void fn_7100573ef0(UnkCone_l540dd0* self, f32 angle);

extern f32 g_unk_7101a482c0;
extern f32 g_unk_7101a482c4;

struct UnkLightTunables_l540dd0 {
    u8 pad_0x0[0xc];
    f32 near_range;       // 0xc
    f32 side_range;       // 0x10
    f32 far_range;        // 0x14
    bool full_range;      // 0x18
    f32 alert_far_range;  // 0x1c
    f32 last_range;       // 0x20
    f32 cone_angle;       // 0x24, degrees
    f32 cone_length;      // 0x28
    f32 field_0x2c;
    bool field_0x30;
};
static_assert(__builtin_offsetof(UnkLightTunables_l540dd0, field_0x30) == 0x30, "layout");

struct UnkContext_l540dd0 {
    void** vtable;

    UnkLightTunables_l540dd0* Tunables() {
        return reinterpret_cast<UnkLightTunables_l540dd0* (*)(UnkContext_l540dd0*)>(vtable[0xd8 / 8])(this);
    }
};

// The tunable's flags read here.
struct UnkTunable_l540dd0 {
    u8 pad_0x0[0x80];
    bool field_0x80;
    u8 pad_0x81[0xc6 - 0x81];
    bool field_0xc6;
};

struct UnkCone_l540dd0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Show(bool shown);  // vf_0x20

    u8 pad_0x8[0x2c - 0x8];
    base::math::CVector4D colour;  // 0x2c
    u8 pad_0x3c[0x44 - 0x3c];
    f32 field_0x44;
    u8 pad_0x48[0x200 - 0x48];

    void Update(f32 value, bool shown) {
        field_0x44 = value;
        Show(shown);
    }
};
static_assert(sizeof(UnkCone_l540dd0) == 0x200, "layout");

struct UnkLamp_l540dd0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Show(bool shown);  // vf_0x20

    u8 pad_0x8[0x38 - 0x8];
    f32 field_0x38;
    u8 pad_0x3c[0x70 - 0x3c];

    void SetRange(f32 range) { fn_7100572a48(this, range); }
    void SetOn(bool on) { fn_71005726c0(reinterpret_cast<UnkToggle_b62a3*>(this), on); }
    void Reset() {
        field_0x38 = 0.0f;
        fn_7100572698(reinterpret_cast<UnkStateHolder816*>(this), 0);
    }
};
static_assert(sizeof(UnkLamp_l540dd0) == 0x70, "layout");

// CLEANUP(steering): empty asm barrier: without it the compiler copies the call that shows the lamp before `lamp`
// into the path where the lights are off; what kept the original's calls single is not known.
static inline UnkLamp_l540dd0* KeepSeparate(UnkLamp_l540dd0* lamp) {
    // Keeps the call that shows the lamp after it single.
    __asm__("" : "+r"(lamp));
    return lamp;
}

struct UnkOwner_l540dd0 {
    u8 pad_0x0[0x1b4];
    bool field_0x1b4;
};

struct UnkEmmyAI_l540dd0 {
    void** vtable;
    u8 pad_0x8[0x20 - 0x8];
    bool enabled;  // 0x20
    u8 pad_0x21[0x30 - 0x21];
    UnkOwner_l540dd0* owner;  // 0x30
    u8 pad_0x38[0x14778 - 0x38];
    bool lights_shown;        // 0x14778
    UnkCone_l540dd0 cone;     // 0x14780
    UnkLamp_l540dd0 lamps[4];  // 0x14980
    u8 pad_0x14b40[0x14c35 - 0x14b40];
    bool field_0x14c35;
    u8 pad_0x14c36[0x27720 - 0x14c36];
    bool field_0x27720;
    u8 pad_0x27721[0x29418 - 0x27721];
    u8 timer[0x29ee0 - 0x29418];  // 0x29418
    UnkContext_l540dd0* context;  // 0x29ee0
    u8 pad_0x29ee8[0x4];
    s32 mode;  // 0x29eec
    u8 pad_0x29ef0[0x29f04 - 0x29ef0];
    f32 field_0x29f04;
    s32 field_0x29f08;
    u8 pad_0x29f0c[0x29f24 - 0x29f0c];
    bool field_0x29f24;
    bool field_0x29f25;
    bool field_0x29f26;

    UnkLightTunables_l540dd0* Tunables() { return context->Tunables(); }
    bool vf_0x7d8() { return reinterpret_cast<bool (*)(UnkEmmyAI_l540dd0*)>(vtable[0x7d8 / 8])(this); }
    bool vf_0x7e0() { return reinterpret_cast<bool (*)(UnkEmmyAI_l540dd0*)>(vtable[0x7e0 / 8])(this); }

    // The unit's own questions.
    bool IsLampOn(u32 lamp) {
        switch (lamp) {
        case 0:
            return fn_710054ad2c(reinterpret_cast<UnkEmmyAIView*>(this));
        case 1:
            return fn_710054aecc(reinterpret_cast<UnkEmmyAI2_b62a3*>(this));
        case 2:
            return fn_7100543b30(reinterpret_cast<UnkEmmyAIView*>(this));
        default:
            return fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(this));
        }
    }
    bool IsConeShown() {
        if (!Tunables()->field_0x30 || fn_710002fb70(timer) || field_0x29f26 || vf_0x7d8())
            return false;
        if (!IsLampOn(3))
            return true;
        return field_0x27720 && field_0x29f04 <= g_unk_7101a482c0 + g_unk_7101a482c4;
    }
    bool AreLightsShown(bool active) { return active && lights_shown; }
    // The circles of patrol, patrol search and search.
    void SetSightRanges(f32 range) {
        lamps[0].SetRange(range);
        lamps[1].SetRange(range);
        lamps[2].SetRange(range);
    }
    void ResetLamps() {
        lamps[0].Reset();
        lamps[1].Reset();
        lamps[2].Reset();
        lamps[3].Reset();
    }
    void RefreshLights();
};
static_assert(__builtin_offsetof(UnkEmmyAI_l540dd0, lamps) == 0x14980, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l540dd0, context) == 0x29ee0, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l540dd0, field_0x29f26) == 0x29f26, "layout");

// CLEANUP(steering): empty asm barrier: KeepSeparate, which keeps the last two lamps' calls single
void UnkEmmyAI_l540dd0::RefreshLights() {
    const base::math::UnkVector4D colour = fn_710054b4b0(reinterpret_cast<UnkEmmyAI_l54b93c*>(this));

    const bool active = owner->field_0x1b4 && enabled;
    const bool cone_shown = active && IsConeShown();
    cone.Update(Tunables()->field_0x2c, cone_shown);

    if (field_0x27720) {
        switch (mode) {
        case 0:
            lamps[0].SetRange(Tunables()->near_range);
            lamps[1].SetRange(Tunables()->side_range);
            lamps[2].SetRange(Tunables()->far_range);
            break;
        case 1:
            if (Tunables()->full_range || field_0x29f24) {
                SetSightRanges(15000.0f);
            } else {
                lamps[0].SetRange(Tunables()->near_range);
                lamps[1].SetRange(Tunables()->side_range);
                lamps[2].SetRange(Tunables()->alert_far_range);
            }
            break;
        }
        const UnkTunable_l540dd0& tunable = reinterpret_cast<const UnkTunable_l540dd0&>(g_tunable_emmy_ai_component);
        if ((vf_0x7e0() && tunable.field_0x80) || (vf_0x7d8() && tunable.field_0xc6))
            SetSightRanges(15000.0f);
        if (IsLampOn(3) && field_0x29f24)
            lamps[3].SetRange(15000.0f);
        else
            lamps[3].SetRange(Tunables()->last_range);
        fn_7100573ef0(&cone, static_cast<f32>(Tunables()->cone_angle * 3.141592653589793 / 180.0));
        fn_7100573ed0(&cone, Tunables()->cone_length);
        fn_710007b518(&cone.colour, &colour);
        ResetLamps();
    } else {
        SetSightRanges(15000.0f);
        lamps[3].SetRange(15000.0f);
        fn_7100573ef0(&cone, 0.78539819f);
        fn_7100573ed0(&cone, 1500.0f);
        fn_710007b518(&cone.colour, &colour);
        ResetLamps();
    }

    lamps[0].SetOn(active && IsLampOn(0));
    lamps[1].SetOn(active && IsLampOn(1));
    lamps[2].SetOn(active && IsLampOn(2));
    lamps[3].SetOn(active && IsLampOn(3));
    lamps[0].Show(AreLightsShown(active));
    lamps[1].Show(AreLightsShown(active));
    KeepSeparate(&lamps[2])->Show(active && (lights_shown || (field_0x14c35 && field_0x29f08 != 0)));
    KeepSeparate(&lamps[3])->Show(AreLightsShown(active));
}

// The callers know the component by its address only.
// CLEANUP(steering): empty asm barrier: in UnkEmmyAI_l540dd0::RefreshLights
void fn_7100540dd0(char* self) __attribute__((alias("_ZN17UnkEmmyAI_l540dd013RefreshLightsEv")));
