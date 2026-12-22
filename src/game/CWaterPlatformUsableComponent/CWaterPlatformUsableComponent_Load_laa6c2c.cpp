// CWaterPlatformUsableComponent's unit: reads "Completed" from the blackboard section; a completed platform
// is marked used, raised, runs "OnUseCompleted" and lights the guide, else the guide light is off.
// Names and layouts are placeholders.
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CBlackboard.h"
#include "game/CUsableComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU315.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector4D;

struct UnkMapAcquisition_la8593c;
struct UnkWaterPlatform2_b0105;
struct UnkScriptCaller;

void fn_7100a9eff4(UnkMapAcquisition_la8593c* self, CBlackboard* blackboard);  // the base method
void fn_7100aa6a2c(UnkWaterPlatform2_b0105* self, f32 t);

struct UnkWaterPlatformOwner_laa6c2c {
    u8 pad_0x0[0x1e0];
    UnkScriptCaller* script;  // 0x1e0
    u8 pad_0x1e8[0x220 - 0x1e8];
    void* animation;  // 0x220
};

struct UnkWaterPlatformValue_laa6c2c {
    CStrId id;
    u64 field_0x8;
};

// A table of values keyed by property name.
struct UnkWaterPlatformTable_laa6c2c {
    UnkWaterPlatformValue_laa6c2c* values;
    u64* keys;
    u32 count;

    // The value stored under `property`'s name (one past the end when there is none).
    UnkWaterPlatformValue_laa6c2c* Find(const UnkProperty& property) {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* k = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return &values[index];
    }
};

struct UnkWaterPlatform_laa6c2c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkWaterPlatformOwner_laa6c2c* owner;  // 0x30
    u8 pad_0x38[0x4d0 - 0x38];
    UnkWaterPlatformTable_laa6c2c properties;  // 0x4d0
    u8 pad_0x4e8[0x568 - 0x4e8];
    UnkTimedCurve curve;  // 0x568
    u8 pad_0x5b8[0x5c5 - 0x5b8];
    bool used;  // 0x5c5

    // The blackboard section the usable's flags are stored in.
    CStrId SectionId() {
        return reinterpret_cast<CStrId (*)(UnkWaterPlatform_laa6c2c*)>(vtable[0x2d8 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkWaterPlatform_laa6c2c, curve) == 0x568, "layout");
static_assert(__builtin_offsetof(UnkWaterPlatform_laa6c2c, used) == 0x5c5, "layout");

static inline void Ease(UnkTimedCurve* curve, f32 start, f32 target, f32 duration, const CRntString& modifiers) {
    fn_7100075f78(start, target, duration, curve, &modifiers);
}

static inline void SetGuideLight(f32 intensity) {
    u64 hash = StringCrc64("GUIDE_LGT_00", 12);
    UnkRenderManager* render = g_unk_7101d47300;
    CVector4D colour;
    colour.x = intensity;
    colour.y = intensity;
    colour.z = intensity;
    colour.w = 1.0f;
    fn_710021a0b4(render, &hash, &colour);
}

void fn_7100aa6c2c(UnkWaterPlatform_laa6c2c* self, CBlackboard* blackboard) {
    fn_7100a9eff4(reinterpret_cast<UnkMapAcquisition_la8593c*>(self), blackboard);
    CBlackboard::CSection* section = fn_71010472e0(blackboard, self->SectionId());
    if (!section)
        return;
    fn_7100aa6a2c(reinterpret_cast<UnkWaterPlatform2_b0105*>(self), 0.0f);
    Ease(&self->curve, 0.0f, 0.2f, 0.0f, CRntString(g_empty_text));
    bool completed = false;
    bool found = fn_710006d11c(
        section, &self->properties.Find(*reinterpret_cast<UnkProperty*>(g_unk_7172753170))->id, &completed);
    if (completed && found) {
        self->used = true;
        UnkSendAction(self->owner->animation, 0x9923746b468b51e5, 0x94b6e812cbf3fb75, 2, g_action_blend_time_zero,
                      g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
        Ease(&self->curve, 0.0f, 0.5f, 0.0f, CRntString(g_empty_text));
        fn_7100aa6a2c(reinterpret_cast<UnkWaterPlatform2_b0105*>(self), 1.0f);
        if (UnkScriptCaller* script = self->owner->script)
            fn_7100305088(script, "OnUseCompleted", g_empty_text);
        SetGuideLight(15.0f);
    } else {
        SetGuideLight(0.0f);
    }
}
