// CKraidAIComponent's unit (tools/tu_map.py unit 921): the damage handler. Unless the base handler answers, a hit on the
// head depends on the side it came from and on whether the mouth is open (it may open or close it, and plays the
// impact voice); a hit on the belly takes from the belly's health and darkens it. Answers 0 for a hit that counts, 1 for
// one that is taken elsewhere, 2 for one that is ignored.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPathIdsFromText.h"
#include "base/core/CAsset.h"
#include "base/core/CAssetLink.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CDamageSourceFactor.h"
#include "game/CGrabComponent.h"
#include "game/CKraidAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttackComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSlots.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU218.h"
#include "game/UnkTU2523.h"
#include "game/UnkTimelineCalls.h"
#include "reflected/CCharClassKraidIgnoreHeadDamageTrack.h"
#include "reflected/CCharClassKraidIgnoreMouthAdditiveActionsTrack.h"
#include "reflected/CCharClassKraidMouthOpenedTrack.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkKraidAI_l5feca4;
bool fn_71005feca4(UnkKraidAI_l5feca4* self, const CVector3D* pos);
struct UnkKraidAI3_b57a4;
void fn_71005fd9cc(UnkKraidAI3_b57a4* self);
struct UnkKraidAI_b56a3;
void CKraidAIComponent_CloseMouth(UnkKraidAI_b56a3* self);
struct UnkKraidAITimer_b56a3;
void fn_71005fe88c(UnkKraidAITimer_b56a3* self);

extern CStrId g_unk_71726f37a8 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164a230;  // the head's two bones
extern const u64 g_unk_710164a238;
extern const u64 g_unk_710164a240;  // the belly's timeline events: hit, and gone
extern const u64 g_unk_710164a248;

struct UnkKraidHit_l5fee40 {
    u8 pad_0x0[0x60];
    void* collider;  // 0x60
    u8 pad_0x68[0x4];
    CVector3D position;  // 0x6c
    u8 pad_0x78[0xb4 - 0x78];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0xf8 - 0xb8];
    f32 damage;  // 0xf8
};

struct UnkKraidData_l5fee40 {
    u8 pad_0x0[0x438];
    f32 warning_volume;  // 0x438
    u8 pad_0x43c[0x52c - 0x43c];
    f32 mouth_damage;  // 0x52c: what closes the mouth
    f32 belly_health;  // 0x530
    u8 pad_0x534[0x548 - 0x534];
    f32 field_0x548;
    u8 pad_0x54c[0x4];
    u8 grab_factors[0x70];   // 0x550: damage factors while the player is held
    u8 mouth_factors[0x70];  // 0x5c0: damage factors while the mouth's action plays
};
static_assert(__builtin_offsetof(UnkKraidData_l5fee40, grab_factors) == 0x550, "layout");
static_assert(__builtin_offsetof(UnkKraidData_l5fee40, mouth_factors) == 0x5c0, "layout");

struct UnkKraidModel_l5fee40 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;  // 0x138
};

struct UnkKraidModelUpdater_l5fee40 {
    u8 pad_0x0[0x50];
    UnkKraidModel_l5fee40* model;  // 0x50
};

// The target's movement, as the handler reads it.
struct UnkKraidTargetMove_l5fee40 {
    u8 pad_0x0[0x5398];
    bool field_0x5398;
};

struct UnkKraidAI_l5fee40 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1499c - 0x38];
    f32 field_0x1499c;
    u8 pad_0x149a0[0x8];
    f32 field_0x149a8;
    f32 mouth_damage;  // 0x149ac
    f32 belly_health;  // 0x149b0
    u8 pad_0x149b4[0x149c4 - 0x149b4];
    u32 field_0x149c4;
    u8 pad_0x149c8[0x149e1 - 0x149c8];
    bool belly_gone;  // 0x149e1
    u8 pad_0x149e2[0x14a30 - 0x149e2];
    UnkKraidData_l5fee40* data;  // 0x14a30
    u8 pad_0x14a38[0x14aa0 - 0x14a38];
    u8 mouth_attack[0x8];  // 0x14aa0
};
static_assert(__builtin_offsetof(UnkKraidAI_l5fee40, belly_health) == 0x149b0, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l5fee40, data) == 0x14a30, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l5fee40, mouth_attack) == 0x14aa0, "layout");

// The entry's text, counting the read.
static inline const char* TextOf(StringPoolEntry* entry) {
    ++entry->reads;
    return entry->string.data ? entry->string.data : g_empty_text;
}

// The action a track plays, by name.
struct UnkKraidTrackValue_l5fee40 {
    u8 pad_0x0[0x38];
    CStrId name;  // 0x38

    bool Contains(const CStrId& text) {
        ++name.data->reads;
        const StringPoolEntry* entry = name.data;
        if (entry == &g_string_pool->empty)
            return false;
        return CRntString_Contains(&entry->string, TextOf(text.data));
    }
};

// The impact voice's preset: its ids and the asset they resolve to.
struct UnkKraidSound_l5fee40 {
    base::core::AssetID ids;
    base::core::CAsset* resource;

    UnkKraidSound_l5fee40() : resource(nullptr) {}
    ~UnkKraidSound_l5fee40() {
        fn_7100027044(Link());
        if (resource && --resource->ref_count == 0)
            fn_710001737c(resource);
    }

    base::core::CAssetLink* Link() { return reinterpret_cast<base::core::CAssetLink*>(this); }
    bool IsSet() const { return ids.id.data != &g_string_pool->empty && ids.path.data != &g_file_path_pool->empty; }
};

// Scales the hit's damage by the factor `table` gives for its flags.
static inline void ScaleDamage(UnkKraidHit_l5fee40* hit, u8* table) {
    f32 factor =
        CDamageSourceFactor_GetFactorForDamageFlags(reinterpret_cast<UnkRobotSoldierTable_A2_b69*>(table), hit->flags);
    fn_71008c1538(reinterpret_cast<UnkRequest*>(hit), factor * hit->damage);
}

// Plays the timeline event `id` on every layer.
static inline void PlayEvent(UnkTimelineComponent* timeline, const u64* id) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &mask.id, false, -1.0f);
}

static inline void SetIdentity(Matrix44* m) {
    for (int i = 0; i < 16; i++)
        m->m[i] = 0.0f;
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

static inline CVector3D Translation(const Matrix44& m) {
    return CVector3D{m.m[3], m.m[7], m.m[11]};
}

// The direction a bone faces, in the plane.
static inline CVector3D PlaneAxisZ(const Matrix44& m) {
    return CVector3D{m.m[2], m.m[6], 0.0f};
}

static inline f32 EaseInOut(f32 t) {
    f32 in = t * t;
    if (t >= 1.0f)
        return in;
    f32 inv = 1.0f - t;
    f32 out = 1.0f - inv * inv;
    if (t < 0.0f)
        return out;
    f32 b = inv * out;
    f32 a = t * in;
    return a + b;
}

// Sets the model's colour to the eased grey level for the belly's health.
static inline void UpdateBellyColor(UnkKraidAI_l5fee40* self) {
    f32 health = self->belly_health;
    UnkKraidModel_l5fee40* model = static_cast<UnkKraidModelUpdater_l5fee40*>(self->owner->field_0x228)->model;
    u64 key = 0x6b084cde3ed5995e;
    u32 id = 0xffffffff;
    if (model && fn_7100199d88(model->slots->info, &key, &id)) {
        f32 r = EaseInOut(1.0f - health / self->data->belly_health);
        if (r <= 0.0f)
            r = 0.0f;
        base::math::CVector4D color;
        color.x = r;
        color.y = r;
        color.z = r;
        color.w = 1.0f;
        fn_71001c2764(model->slots, id, 0, &color, 1, true);
    }
}

// The impact voice's audio preset.
static inline CRntString& ImpactVoicePreset() {
    static CRntString s_preset("audiopreset:system/snd/presets/bosses/kraid_impactvoice");
    return s_preset;
}

// The volume the impact voice was first asked for at.
static inline f32& ImpactVoiceVolume(UnkKraidAI_l5fee40* self) {
    static f32 s_volume = self->data->warning_volume;
    return s_volume;
}

// Statics of this TU that aren't reconstructed: padding that puts the impact voice's volume and preset at their
// original offsets in the TU's merged globals: the 17 8-byte ones (its string ids, 0x71726f3750 to 0x71726f37d0) and
// one 16-byte one (0x71726f37e8).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x8];
alignas(8) char unk_statics_8[0x8];
alignas(8) char unk_statics_9[0x8];
alignas(8) char unk_statics_10[0x8];
alignas(8) char unk_statics_11[0x8];
alignas(8) char unk_statics_12[0x8];
alignas(8) char unk_statics_13[0x8];
alignas(8) char unk_statics_14[0x8];
alignas(8) char unk_statics_15[0x8];
alignas(8) char unk_statics_16[0x8];
alignas(8) char unk_statics_17[0x10];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten statics between the voice's volume, the two guards and the preset
void refl_UnkStaticsUse_71005fee40(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = unk_statics_11;
    out[12] = unk_statics_12;
    out[13] = unk_statics_13;
    out[14] = unk_statics_14;
    out[15] = unk_statics_15;
    out[16] = unk_statics_16;
    out[17] = unk_statics_17;
    out[18] = &unk_statics_anchor;
    // The unit reads the voice's volume in a function no one has written yet: without a reader its store goes. The
    // preset is named first, as its guard comes first in the original.
    out[19] = &ImpactVoicePreset();
    out[20] = &ImpactVoiceVolume(static_cast<UnkKraidAI_l5fee40*>(out[20]));
}

static inline void PlayImpactVoice(UnkKraidAI_l5fee40* self) {
    const CRntString& path = ImpactVoicePreset();
    ImpactVoiceVolume(self);
    UnkPathIdsFromText preset(path);
    UnkKraidSound_l5fee40 sound;
    fn_71000267f8(sound.Link(), preset.ids);
    if (sound.IsSet()) {
        fn_7100d7c548(self->owner, &sound.ids, 0.0f, 0.0f);
        fn_7100d7c45c(reinterpret_cast<UnkEntityWithSound*>(self->owner), &sound.ids, nullptr, 0);
    }
}

// CLEANUP(steering): padding: the unit's unwritten statics between the voice's volume, the two guards and the preset
u32 fn_71005fee40(UnkKraidAI_l5fee40* self, UnkKraidHit_l5fee40* hit) {
    u32 result = fn_71003adaf8(reinterpret_cast<UnkQuetzoaXAI_b58*>(self), reinterpret_cast<UnkQuetzoaXMessage_b58*>(hit));
    bool grabbed = false;
    if (void* grab = self->owner->field_0x260) {
        if (fn_710113d83c(grab)) {
            ScaleDamage(hit, self->data->grab_factors);
            grabbed = true;
        }
    }
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (static_cast<UnkKraidTrackValue_l5fee40*>(fn_7101177d2c(animation, 0xf4061ff25a2163d6))->Contains(g_unk_71726f37a8))
        ScaleDamage(hit, self->data->mouth_factors);
    if (result)
        return result;
    if (!hit->collider)
        return 0;

    u32 flags = hit->flags;
    CStrId name = *fn_7100864018(self->owner->field_0x2a0, hit->collider);
    u32 play_voice = 0;
    if (name == GameManagerIdTable().field_0x18c0 || name.data->Key() == 0x3fdc7cb0960d917d) {
        bool in_front = true;
        f32 depth = 0.0f;
        if (!grabbed) {
            Matrix44 back;
            SetIdentity(&back);
            fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_710164a230, &back, 0);
            Matrix44 front;
            SetIdentity(&front);
            fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_710164a238, &front, 0);
            f32 height = Dot(hit->position - Translation(back), -PlaneAxisZ(back));
            depth = Dot(hit->position - Translation(front), PlaneAxisZ(front));
            in_front = height > 0.0f && depth > 0.0f;
        }
        const u32 strong = flags & 0x2800041c;
        if (strong && fn_710117b348(animation, CCharClassKraidIgnoreHeadDamageTrack::refl_GetClass()))
            return 2;
        UnkActor* target = fn_7100d7c990(self->owner);
        auto* move = target ? static_cast<UnkKraidTargetMove_l5fee40*>(target->field_0x208) : nullptr;
        if (!(target->field_0x54 > -6480.0f) && !(move && move->field_0x5398))
            return 2;

        if (self->field_0x1499c == 0.0f) {
            if (strong && depth > 0.0f &&
                (self->field_0x149a8 < 0.0f || self->field_0x149a8 >= self->data->field_0x548)) {
                if (!fn_710117b348(animation, CCharClassKraidIgnoreMouthAdditiveActionsTrack::refl_GetClass()))
                    fn_71005fe88c(reinterpret_cast<UnkKraidAITimer_b56a3*>(self));
                if (self->owner->field_0x278->field_0x1a0 == self->mouth_attack)
                    self->field_0x149c4 = 0;
                if (in_front) {
                    play_voice = fn_710117b348(animation, CCharClassKraidMouthOpenedTrack::refl_GetClass());
                    result = play_voice ? 0 : 1;
                } else {
                    result = 1;
                }
            } else {
                play_voice = grabbed && strong;
                if (strong && in_front &&
                    fn_710117b348(animation, CCharClassKraidMouthOpenedTrack::refl_GetClass()))
                    result = 0;
                else
                    result = 2;
            }
        } else if (in_front) {
            if (!strong)
                return 2;
            self->mouth_damage = hit->damage + self->mouth_damage;
            if (self->mouth_damage >= self->data->mouth_damage)
                CKraidAIComponent_CloseMouth(reinterpret_cast<UnkKraidAI_b56a3*>(self));
            result = 0;
            play_voice = true;
        } else {
            result = depth > 0.0f && strong ? 1 : 2;
        }
    } else if (name.data->Key() == 0x3270e2846c74c5ce) {
        if (!fn_71005feca4(reinterpret_cast<UnkKraidAI_l5feca4*>(self), &hit->position))
            return 2;
        self->belly_health -= hit->damage;
        if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8))
            PlayEvent(timeline, &g_unk_710164a240);
        if (self->belly_health <= 0.0f) {
            if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8))
                PlayEvent(timeline, &g_unk_710164a248);
            self->belly_health = 0.0f;
            self->belly_gone = true;
            fn_71005fd9cc(reinterpret_cast<UnkKraidAI3_b57a4*>(self));
        }
        UpdateBellyColor(self);
        result = 1;
    } else {
        return 2;
    }
    if (play_voice)
        PlayImpactVoice(self);
    return result;
}
