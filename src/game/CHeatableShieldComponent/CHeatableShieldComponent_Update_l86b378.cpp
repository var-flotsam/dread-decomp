// CHeatableShieldComponent unit (tools/tu_map.py unit 1322): updates every enabled shield. It gives the shield's
// material its heat, breaks the shield (or asks the component's query) once it is hot through, cools it and follows
// the heat with its sound and its particles while it is warm, and resets it once it is cold.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/UnkCloneHelpers.h"
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkTunableRegistry.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/tunable/CTunableManager.h"
#include "game/CGrabComponent.h"
#include "game/HeatableShield.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "game/UnkTU53.h"
#include "game/UnkTimelineComponent.h"
#include "game/sound/UnkSoundDesc.h"
#include "reflected/CHeatableShieldComponent.h"
#include "reflected/CHeatableShieldComponent/CTunableHeatableShield.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::UnkVector4D;
using base::reflection::UnkTunableRegistry;

struct UnkClone_fn_710086d6b8;
using UnkShieldListeners_l86b378 = base::DeferredSet<base::DeferredCallback<u64>>;
extern template void base::refl_DeferredInvoke<UnkClone_fn_710086d6b8, u64>(UnkShieldListeners_l86b378*, const u64*);

extern CHeatableShieldComponent::CTunableHeatableShield g_tunable_heatable_shield;

static CFilePathStrId g_unk_7172729390;  // the breaking sound's file
static CFilePathStrId g_unk_7172729398;  // the heat sound's file
extern const u64 g_unk_710164ade0;  // the heat particles' stop action
extern const u64 g_unk_710164ade8;  // their start action

bool fn_71001a8ae4(void* target, const u64* name, const f32* value);
void fn_710013c78c(UnkTunableRegistry* registry, const char* group, const char* name, bool* value);
void fn_710013c7e0(UnkTunableRegistry* registry, const char* group, const char* name, f32* value);
void fn_710086bd4c(CHeatableShieldComponent* self, HeatableShield* shield);

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's other 8-byte statics
void refl_UnkStaticsUse_710086b378(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = &unk_statics_anchor;
}

struct UnkShieldMaterials_l86b378 {
    u8 pad_0x0[0x48];
    void** materials;  // 0x48
};

struct UnkShieldModelResource_l86b378 {
    u8 pad_0x0[0x78];
    UnkShieldMaterials_l86b378* list;  // 0x78
};

struct UnkShieldModelData_l86b378 {
    u8 pad_0x0[0x138];
    UnkShieldModelResource_l86b378* resource;  // 0x138
};

struct UnkShieldModel_l86b378 {
    u8 pad_0x0[0x50];
    UnkShieldModelData_l86b378* data;  // 0x50
};

// The component's owner as the update sees it.
struct UnkShieldOwner_l86b378 {
    u8 pad_0x0[0x228];
    UnkShieldModel_l86b378* model;  // 0x228
    u8 pad_0x230[0x30];
    void* grab;  // 0x260
};

// The owner's object told that a shield is hot through.
struct UnkShieldTarget_l86b378 {
    virtual void vf_0x0();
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
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
};

namespace {

UnkShieldOwner_l86b378* OwnerOf(CHeatableShieldComponent* self) {
    return reinterpret_cast<UnkShieldOwner_l86b378*>(self->entity);
}

f32 Positive(f32 v) { return v <= 0.0f ? 0.0f : v; }

CColor4F PositiveColor(f32 r, f32 g, f32 b, f32 a) {
    CColor4F color;
    color.r = Positive(r);
    color.g = Positive(g);
    color.b = Positive(b);
    color.a = Positive(a);
    return color;
}

f32 Clamp(f32 v, f32 min, f32 max) { return v <= min ? min : (v >= max ? max : v); }

f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 rest = 1.0f - t;
    return to * t + from * rest;
}

bool IsSame_l86b378(const void* a, const void* b) { return a == b; }
bool IsNone(const CStrId& id) { return IsSame_l86b378(id.data, &g_string_pool->empty); }

// How strongly the shield shows its heat (the tunable's function of it).
f32 HeatShown(const HeatableShield& shield) {
    return fn_7100076020(shield.heat, g_tunable_heatable_shield.sFunction.data);
}

// Reads the shield's own tunable of that name into value, which keeps the component's where the shield has none.
void ReadTunable(const HeatableShield& shield, const CStrId& name, f32* value) {
    if (!IsNone(shield.tunable_class) && !IsNone(name))
        fn_710013c7e0(base::tunable::TunableManager(), shield.tunable_class.Text(), name.Text(), value);
}

// As ReadTunable, returned.
f32 ShieldTunable(const HeatableShield& shield, const CStrId& name, const f32& fallback) {
    f32 value = fallback;
    if (!IsNone(shield.tunable_class) && !IsNone(name))
        fn_710013c7e0(base::tunable::TunableManager(), shield.tunable_class.Text(), name.Text(), &value);
    return value;
}

bool IsEnabled(const HeatableShield& shield) {
    if (IsNone(shield.enabled_tunable))
        return true;
    bool enabled = true;
    fn_710013c78c(base::tunable::TunableManager(), shield.tunable_class.Text(), shield.enabled_tunable.Text(),
                  &enabled);
    return enabled;
}

void Tell(base::DeferredSet<HeatableShieldCallback>& listeners, HeatableShield* shield) {
    u64 arg = reinterpret_cast<u64>(shield);
    base::refl_DeferredInvoke<UnkClone_fn_710086d6b8, u64>(reinterpret_cast<UnkShieldListeners_l86b378*>(&listeners),
                                                           &arg);
}

void StopParticles(CHeatableShieldComponent* self, HeatableShield& shield) {
    fn_7100d7c828(reinterpret_cast<UnkActor*>(self->entity), &g_unk_710164ade0, false);
    shield.field_0xa3 = false;
}

void StopHeatSound(CHeatableShieldComponent* self, HeatableShield& shield) {
    if (shield.heat_sound.Get()) {
        fn_7100d7c48c(self->entity, &g_unk_7172729398, 0.0f, 0.0f);
        shield.heat_sound = g_unk_7108b6c460;
    }
}

// Gives the shield's material its heat, where the owner has a model.
void ShowHeat(CHeatableShieldComponent* self, const HeatableShield& shield, const CColor4F& color) {
    if (UnkShieldModel_l86b378* model = OwnerOf(self)->model) {
        UnkShieldModelData_l86b378* data = model->data;
        u32 index = shield.material;
        UnkVector4D value = fn_7100030878(&color);
        if (void* material = data->resource->list->materials[index])
            fn_71001a8ae4(material, reinterpret_cast<const u64*>(&shield.heat_constant), &value.x);
    }
}

// Updates an enabled shield.
void UpdateShield(CHeatableShieldComponent* self, HeatableShield& shield, f32 dt) {
    f32 shown = HeatShown(shield);
    ShowHeat(self, shield,
             PositiveColor(g_tunable_heatable_shield.fMaxRGBColor, Lerp(1.0f, 0.2f, shown), 0.0f, shield.heat));

    f32 heat = shield.heat;
    if (!shield.broken) {
        base::DeferredSet<HeatableShieldCallback>& listeners = self->field_0xe8;
        if (heat > 0.0f) {
            shield.time_since_heated += dt;
            if (shield.field_0x5c == 1.0f) {
                fn_710086bd4c(self, &shield);
                heat = shield.heat;
            }
            if (heat < 1.0f) {
                f32 wait = g_tunable_heatable_shield.fTimeToStartHeatRecover;
                ReadTunable(shield, shield.time_to_start_recover_tunable, &wait);
                if (shield.time_since_heated >= wait) {
                    f32 speed = ShieldTunable(shield, shield.recover_speed_tunable,
                                              g_tunable_heatable_shield.fHeatRecoveredPerSecond);
                    shield.heat -= speed * dt;
                }
                if (shield.heat != 0.0f)
                    Tell(self->field_0x168, &shield);
                if (shield.heat < 0.0f || shield.field_0x5c < 1.0f) {
                    shield.heat = Clamp(shield.heat, 0.0f, shield.field_0x5c);
                    StopHeatSound(self, shield);
                } else if (shield.heat_sound.Get()) {
                    f32 loudness = HeatShown(shield);
                    f32 range = 0.6f;
                    f32 least = 0.0f;
                    if (shield.field_0xa0) {
                        least = 0.4f;
                        range = 1.4f;
                    }
                    f32 volume = least + loudness * range;
                    fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(shield.heat_sound.Get()), volume, false,
                                  0.2f);
                }
                bool rising = shield.heat > shield.field_0x58;
                shield.field_0xa0 = rising;
                if (shield.field_0xa3) {
                    if (!rising && shield.heat <= g_tunable_heatable_shield.fStopEmmitingParticlesOnCooldown)
                        StopParticles(self, shield);
                } else if (shield.heat >= g_tunable_heatable_shield.fStartEmmitingParticlesOnHeat && rising) {
                    fn_7100d7c828(reinterpret_cast<UnkActor*>(self->entity), &g_unk_710164ade8, false);
                    shield.field_0xa3 = true;
                }
            } else {
                if (auto* target = static_cast<UnkShieldTarget_l86b378*>(fn_710035379c(self->entity)))
                    target->vf_0x170();
                if (shield.field_0xa3)
                    StopParticles(self, shield);
                Tell(listeners, &shield);
                u32 action = self->field_0x268.fn ? self->field_0x268.fn(self->field_0x268.context, &shield) : 1;
                switch (action) {
                case 1:
                    if (!shield.broken && !shield.break_sound.Get()) {
                        static UnkSoundDesc s_desc;
                        s_desc.kind.field_0x0 = 0;
                        s_desc.path = g_unk_7172729390;
                        s_desc.field_0x6d = true;
                        s_desc.field_0x38 = 3.0f;
                        s_desc.field_0x3c = 500.0f;
                        s_desc.field_0x40 = 3000.0f;
                        s_desc.field_0x44 = 1.0f;
                        shield.break_sound = fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->entity),
                                                           &s_desc, &CStrId::Empty(), false, true, true);
                    }
                    shield.broken = true;
                    StopHeatSound(self, shield);
                    Tell(self->field_0x68, &shield);
                    break;
                case 2: {
                    f32 speed = ShieldTunable(shield, shield.recover_speed_tunable,
                                              g_tunable_heatable_shield.fHeatRecoveredPerSecond);
                    shield.heat -= speed * dt;
                    break;
                }
                }
            }
        }
    }

    if (void* grab = OwnerOf(self)->grab) {
        if (shield.heat <= 0.0f && !fn_710113d83c(grab)) {
            shield.heat = 0.0f;
            shield.field_0x58 = 0.0f;
            shield.field_0x5c = 0.0f;
            if (shield.field_0xa3)
                StopParticles(self, shield);
            shield.cold_time += dt;
            Tell(self->field_0x1e8, &shield);
        }
    }
}

}  // namespace

// CLEANUP(steering): padding: the unit's other 8-byte statics
void fn_710086b378(CHeatableShieldComponent* self, f32 dt) {
    for (HeatableShield *it = self->field_0x40.values, *end = it + self->field_0x40.count; it != end; ++it) {
        if (it->enabled && IsEnabled(*it))
            UpdateShield(self, *it, dt);
    }
}

static inline bool Playing_l86bd4c(const base::snd::SoundHandle& handle) {
    const base::snd::SoundSlot* ref = handle.ref;
    return ref && ref->serial == handle.serial && handle.serial != -1 && ref->object;
}

struct UnkHeatableShield_l86bd4c {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* owner;  // 0x30
};

struct UnkHeatableShieldEntry_l86bd4c {
    u8 pad_0x0[0xb8];
    base::snd::SoundHandle sound;  // 0xb8
};

// Unless the entry's sound still plays, plays the heat sound and keeps the handle.
static inline void PlayHeatSound_l86bd4c(UnkHeatableShield_l86bd4c* self, UnkHeatableShieldEntry_l86bd4c* entry) {
    if (Playing_l86bd4c(entry->sound))
        return;
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = g_unk_7172729398;
    s_desc.field_0x38 = 1.0f;
    s_desc.field_0x3c = 500.0f;
    s_desc.field_0x40 = 1500.0f;
    s_desc.field_0x44 = 1.4f;
    s_desc.field_0x6c = false;
    s_desc.field_0x6d = true;
    entry->sound = fn_7100d7c374(self->owner, &s_desc, &base::global::CStrId::Empty(), false, true, true);
}

// CLEANUP(steering): padding: the unit's other 8-byte statics
void fn_710086bd4c(CHeatableShieldComponent* self, HeatableShield* shield) {
    PlayHeatSound_l86bd4c(reinterpret_cast<UnkHeatableShield_l86bd4c*>(self),
                          reinterpret_cast<UnkHeatableShieldEntry_l86bd4c*>(shield));
}
