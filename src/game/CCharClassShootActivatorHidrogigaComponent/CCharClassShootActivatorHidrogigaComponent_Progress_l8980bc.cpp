// CCharClassShootActivatorHidrogigaComponent unit: turns the elapsed time into a progress, tints the indicator
// by it (dimmed by a brightness), passes it to the parts and, at either end, finishes or resets the activator
// (storing its state under g_unk_717272c420 in the scenario's blackboard section).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

extern const u64 g_unk_710164af08;
extern const u64 g_unk_710164af10;

static inline void SetSectionBool(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

struct UnkHidrogigaPart_l8980bc {
    void** vtable;

    void vf_0x168(f32 value) {
        reinterpret_cast<void (*)(UnkHidrogigaPart_l8980bc*, f32)>(vtable[0x168 / 8])(this, value);
    }
};

struct UnkHidrogigaParts_l8980bc {
    UnkHidrogigaPart_l8980bc** data;
    u32 count;
};

static inline UnkHidrogigaPart_l8980bc* PartAt(UnkHidrogigaParts_l8980bc* parts, u32 index) {
    return reinterpret_cast<UnkHidrogigaPart_l8980bc*>(
        *fn_71008921a0(reinterpret_cast<UnkSteamJetParts_b49*>(parts), index));
}

struct UnkHidrogigaTint_l8980bc {
    u8 pad_0x0[0x30];
    base::math::CVector4D* color;  // 0x30
};

struct UnkHidrogigaIndicator_l8980bc {
    u8 pad_0x0[0x14c];
    base::math::CVector4D color;  // 0x14c
    u8 pad_0x15c[0x1f0 - 0x15c];
    UnkHidrogigaTint_l8980bc* tint;  // 0x1f0

    void SetColor(base::math::CVector4D value) {
        fn_710007b518(&color, &value);
        if (tint)
            *tint->color = value;
    }
};

struct UnkHidrogigaValue_l8980bc {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkHidrogigaActivator_l8980bc {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x3d8 - 0x38];
    UnkHidrogigaParts_l8980bc parts;  // 0x3d8
    u8 pad_0x3e8[0x448 - 0x3e8];
    UnkHidrogigaIndicator_l8980bc* indicator;  // 0x448
    u8 pad_0x450[0x488 - 0x450];
    UnkHidrogigaValue_l8980bc* values;  // 0x488
    u64* keys;                          // 0x490
    u32 count;                          // 0x498
    u8 pad_0x49c[0x4b0 - 0x49c];
    f32 duration;  // 0x4b0
    u8 pad_0x4b4[8];
    f32 time;  // 0x4bc
    u8 pad_0x4c0[0x600 - 0x4c0];
    bool done;  // 0x600
    u8 pad_0x601;
    bool locked;     // 0x602
    bool tinted;     // 0x603
    f32 brightness;  // 0x604

    void vf_0x1f8(bool finished) {
        reinterpret_cast<void (*)(UnkHidrogigaActivator_l8980bc*, bool)>(vtable[0x1f8 / 8])(this, finished);
    }
    void vf_0x208(f32 progress) {
        reinterpret_cast<void (*)(UnkHidrogigaActivator_l8980bc*, f32)>(vtable[0x208 / 8])(this, progress);
    }
    void vf_0x210() { reinterpret_cast<void (*)(UnkHidrogigaActivator_l8980bc*)>(vtable[0x210 / 8])(this); }

    // Where the property's value is kept (past the end when it has none).
    u64 PropertyIndex() const {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* k = keys;
            u64 key = (u64)g_unk_717272c420.name.data;
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return index;
    }
};
static_assert(__builtin_offsetof(UnkHidrogigaActivator_l8980bc, time) == 0x4bc, "layout");
static_assert(__builtin_offsetof(UnkHidrogigaActivator_l8980bc, brightness) == 0x604, "layout");

// Green to yellow over the first half of the progress, yellow to red over the second.
static inline base::math::CVector4D TintFor(f32 progress) {
    const f32 red = progress > 0.5f ? 1.0f : progress * 2.0f;
    const f32 green = progress > 0.5f ? 1.0f - (progress - 0.5f) * 2.0f : 1.0f;
    return {red, green, 0.0f, 1.0f};
}
static inline void Clamp01(f32& value) {
    if (value <= 0.0f)
        value = 0.0f;
    else if (value >= 1.0f)
        value = 1.0f;
}

static inline f32 Pow4(f32 x) {
    return x * (x * (x * x));
}

// Tints the indicator for the current progress.
static inline void UpdateTint(UnkHidrogigaActivator_l8980bc* self) {
    f32 progress = self->time / self->duration;
    Clamp01(progress);
    const base::math::CVector4D tint = TintFor(progress);
    const f32 brightness = Pow4(self->brightness);
    self->indicator->SetColor({tint.x * brightness, tint.y * brightness, tint.z * brightness, tint.w});
}

void fn_71008980bc(UnkHidrogigaActivator_l8980bc* self) {
    if (self->tinted)
        UpdateTint(self);

    f32 progress = self->time / self->duration;
    Clamp01(progress);
    self->vf_0x208(progress);

    if (progress >= 1.0f) {
        self->done = true;
        fn_7100d7c828(self->owner, &g_unk_710164af08, false);
        UnkGameManager* manager = g_unk_7101d47310;
        CBlackboard* blackboard = &manager->field_0x968;
        CStrId section_id = fn_71011a2fbc(manager->field_0x608);
        u64 index = self->PropertyIndex();
        UnkHidrogigaValue_l8980bc* values = self->values;
        bool active = true;
        SetSectionBool(blackboard, section_id, &values[index].name, &active);
        self->vf_0x1f8(true);
    } else if (progress <= 0.0f) {
        fn_7100d7c828(self->owner, &g_unk_710164af10, false);
        UnkGameManager* manager = g_unk_7101d47310;
        CBlackboard* blackboard = &manager->field_0x968;
        CStrId section_id = fn_71011a2fbc(manager->field_0x608);
        u64 index = self->PropertyIndex();
        UnkHidrogigaValue_l8980bc* values = self->values;
        bool active = !self->locked;
        SetSectionBool(blackboard, section_id, &values[index].name, &active);
        self->vf_0x210();
        self->vf_0x1f8(false);
    }

    for (u32 i = 0; i < self->parts.count; ++i)
        PartAt(&self->parts, i)->vf_0x168(progress);
}
