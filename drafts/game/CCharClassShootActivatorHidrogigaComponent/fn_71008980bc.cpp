// CShootActivatorHidrogigaComponent unit: fn_71008980bc turns the progress (+0x4bc over +0x4b0) into a
// colour for the owner's light and into a 0..1 value passed to the virtual at 0x208 and to the parts; at the
// ends it switches the activator (+0x600, a flag in the scenario's blackboard section). Names and layouts
// are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CScenario.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

extern u64 g_unk_710164af10;
extern u64 g_unk_710164af08;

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

struct UnkHidrogigaPart_l8980bc;
struct UnkHidrogigaPartVtable_l8980bc {
    u8 pad_0x0[0x168];
    void (*vf_0x168)(UnkHidrogigaPart_l8980bc* self, f32 value);
};
struct UnkHidrogigaPart_l8980bc {
    UnkHidrogigaPartVtable_l8980bc* vtable;
};
struct UnkHidrogigaParts_l8980bc {
    UnkHidrogigaPart_l8980bc** data;
    u32 count;
};
UnkHidrogigaPart_l8980bc** fn_71008921a0(UnkHidrogigaParts_l8980bc* self, u32 index);

struct UnkHidrogigaLightSlot_l8980bc {
    u8 pad_0x0[0x30];
    base::math::CVector4D* color;
};
struct UnkHidrogigaLight_l8980bc {
    u8 pad_0x0[0x14c];
    base::math::CVector4D color;
    u8 pad_0x15c[0x1f0 - 0x15c];
    UnkHidrogigaLightSlot_l8980bc* slot;
};

struct UnkHidrogigaValue_l8980bc {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkHidrogigaActivator_l8980bc;
struct UnkHidrogigaActivatorVtable_l8980bc {
    u8 pad_0x0[0x1f8];
    void (*vf_0x1f8)(UnkHidrogigaActivator_l8980bc* self, bool flag);
    u8 pad_0x200[0x8];
    void (*vf_0x208)(UnkHidrogigaActivator_l8980bc* self, f32 progress);
    void (*vf_0x210)(UnkHidrogigaActivator_l8980bc* self);
};
struct UnkHidrogigaActivator_l8980bc {
    UnkHidrogigaActivatorVtable_l8980bc* vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;
    u8 pad_0x38[0x3d8 - 0x38];
    UnkHidrogigaParts_l8980bc parts;
    u8 pad_0x3e8[0x448 - 0x3e8];
    UnkHidrogigaLight_l8980bc* light;
    u8 pad_0x450[0x488 - 0x450];
    UnkHidrogigaValue_l8980bc* values;
    u64* keys;
    u32 count;
    u8 pad_0x49c[0x4b0 - 0x49c];
    f32 duration;
    u8 pad_0x4b4[0x4bc - 0x4b4];
    f32 elapsed;
    u8 pad_0x4c0[0x600 - 0x4c0];
    bool field_0x600;
    u8 pad_0x601;
    bool field_0x602;
    bool field_0x603;
    f32 scale;
};

static inline u64 FindIndex(UnkHidrogigaActivator_l8980bc* self) {
    u64 index = 0;
    u32 n = self->count;
    if (n) {
        u64* k = self->keys;
        u64 key = (u64)g_unk_717272c420.name.data;
        for (; index != n; ++index) {
            if (k[index] == key)
                break;
        }
    }
    return index;
}

static inline void Ramp(f32 t, f32& x, f32& y) {
    if (!(t > 0.0f)) {
        x = 0.0f;
        y = 1.0f;
        return;
    }
    f32 u = 1.0f;
    if (!(t >= 1.0f)) {
        if (t <= 0.5f) {
            x = t + t;
            y = 1.0f;
            return;
        }
        u = t;
    }
    x = 1.0f;
    y = 1.0f - ((u + -0.5f) + (u + -0.5f));
}

void fn_71008980bc(UnkHidrogigaActivator_l8980bc* self) {
    if (self->field_0x603) {
        f32 t = self->elapsed / self->duration;
        f32 x, y, z = 0.0f;
        Ramp(t, x, y);
        f32 s = self->scale;
        f32 s4 = s * (s * (s * s));
        UnkHidrogigaLight_l8980bc* light = self->light;
        base::math::CVector4D color = {x * s4, y * s4, s4 * z, 1.0f};
        fn_710007b518(&light->color, &color);
        if (light->slot)
            *light->slot->color = color;
    }
    f32 p = self->elapsed / self->duration;
    if (!(p > 0.0f))
        p = 0.0f;
    else if (!(p < 1.0f))
        p = 1.0f;
    self->vtable->vf_0x208(self, p);
    if (p >= 1.0f) {
        self->field_0x600 = true;
        fn_7100d7c828(self->owner, &g_unk_710164af08, false);
        UnkGameManager* manager = g_unk_7101d47310;
        CBlackboard* blackboard = &manager->field_0x968;
        CStrId section_id = fn_71011a2fbc(manager->field_0x608);
        u64 index = FindIndex(self);
        UnkHidrogigaValue_l8980bc* values = self->values;
        bool value = true;
        SetSectionBool(blackboard, section_id, &values[index].name, &value);
        self->vtable->vf_0x1f8(self, true);
    } else if (!(p > 0.0f)) {
        fn_7100d7c828(self->owner, &g_unk_710164af10, false);
        UnkGameManager* manager = g_unk_7101d47310;
        CBlackboard* blackboard = &manager->field_0x968;
        CStrId section_id = fn_71011a2fbc(manager->field_0x608);
        u64 index = FindIndex(self);
        UnkHidrogigaValue_l8980bc* values = self->values;
        bool value = !self->field_0x602;
        SetSectionBool(blackboard, section_id, &values[index].name, &value);
        self->vtable->vf_0x210(self);
        self->vtable->vf_0x1f8(self, false);
    }
    for (u32 i = 0; i < self->parts.count; ++i) {
        UnkHidrogigaPart_l8980bc* part = *fn_71008921a0(&self->parts, i);
        part->vtable->vf_0x168(part, p);
    }
}
