// CScorpiusAIComponent unit: the step after the intro cutscenes. Moves the owner and Samus to their landmarks,
// restarts their animations, makes two husks breakable and picks the two ends of the track it patrols.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassScorpiusAIComponent.h"
#include "game/CMagnetSurfaceHuskComponent.h"
#include "game/CScorpiusAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkScorpiusActor_l6943c0 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x18c];
    UnkAnimationComponent* animation;  // 0x220

    void vf_0xd0(const Vector3& position, bool flag) {
        reinterpret_cast<void (*)(UnkScorpiusActor_l6943c0*, const Vector3&, bool)>(vtable[0xd0 / 8])(this, position, flag);
    }
    void vf_0xd8(const Vector3& angle, bool flag) {
        reinterpret_cast<void (*)(UnkScorpiusActor_l6943c0*, const Vector3&, bool)>(vtable[0xd8 / 8])(this, angle, flag);
    }
};
static_assert(__builtin_offsetof(UnkScorpiusActor_l6943c0, animation) == 0x220, "layout");

struct UnkScorpiusAI_l6943c0 {
    u8 pad_0x0[0x30];
    UnkScorpiusActor_l6943c0* owner;  // 0x30
    u8 pad_0x38[0x30];
    Vector3* points;  // 0x68
    u32 point_count;  // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94
    u8 pad_0x95[0x10ab];
    s32 phase;  // 0x1140
    u8 pad_0x1144[0x13b8c];
    bool field_0x14cd0;
    u8 pad_0x14cd1[3];
    u32 field_0x14cd4;
    u8 pad_0x14cd8[0x18];
    f32 range[2];  // 0x14cf0

    u32 SegmentCount() const { return point_count - ((closed == 0) & (point_count != 0)); }
};
static_assert(__builtin_offsetof(UnkScorpiusAI_l6943c0, phase) == 0x1140, "phase");
static_assert(__builtin_offsetof(UnkScorpiusAI_l6943c0, field_0x14cd0) == 0x14cd0, "field_0x14cd0");
static_assert(__builtin_offsetof(UnkScorpiusAI_l6943c0, range) == 0x14cf0, "range");

struct UnkScorpiusTunables_l6943c0 {
    u8 pad_0x0[0x4c];
    f32 field_0x4c;
    f32 field_0x50;
};

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172704208[2];  // the two husks' names
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172704200;

inline const UnkScorpiusTunables_l6943c0* Tunables_l6943c0() {
    return reinterpret_cast<const UnkScorpiusTunables_l6943c0*>(&g_tunable_char_class_scorpius_ai_component);
}

// The manager's object of this name.
inline UnkScorpiusActor_l6943c0* FindLandmark_l6943c0(const char* name) {
    UnkGameManager* manager = g_unk_7101d47310;
    u32 value = g_unk_71727bebb8;
    u64 id = StringCrc64(name, __builtin_strlen(name));
    alignas(8) u32 kind = value;
    return static_cast<UnkScorpiusActor_l6943c0*>(fn_7100deba8c(manager, &id, &kind));
}

// The id of the action that follows a cutscene.
inline u64 AfterCutsceneAction_l6943c0() {
    return GameManagerIdTable().field_0x1d78.data->Key();
}

inline void MakeBreakable_l6943c0(const CStrId& name) {
    UnkGameManager* manager = g_unk_7101d47310;
    u64 hash = name.data->Key();
    u32 value = g_unk_71727bebb8;
    u64 key = hash;
    alignas(8) u32 kind = value;
    UnkWeakTarget* target = fn_7100debbc8(manager, &key, &kind);
    fn_7100925348(reinterpret_cast<UnkMagnetSurfaceHusk_b48*>(fn_7100692bb0(target)), true);
}

// The patrol's range, from the path's first and last points and the side the owner faces.
inline void UpdateRange_l6943c0(UnkScorpiusAI_l6943c0* self) {
    u32 last = self->SegmentCount();
    if (last != 0) {
        f32* out = self->range;
        Vector3 end = self->points[last];
        Vector3 start = self->points[0];
        if (self->owner->transform.GetMatrix().m[2] > 0.0f) {
            out[0] = start.x + Tunables_l6943c0()->field_0x50;
            out[1] = end.x - Tunables_l6943c0()->field_0x4c;
        } else {
            out[0] = end.x - Tunables_l6943c0()->field_0x50;
            out[1] = start.x + Tunables_l6943c0()->field_0x4c;
        }
    }
}

void fn_71006943c0(UnkScorpiusAI_l6943c0* self) {
    if (UnkScorpiusActor_l6943c0* landmark = FindLandmark_l6943c0("LM_ScorpiusAfterCutscene")) {
        self->owner->vf_0xd0(landmark->transform.GetTranslation(), true);
        self->owner->vf_0xd8(landmark->transform.GetAngle(), true);
    }
    if (self->owner->animation) {
        UnkSendAction(self->owner->animation, AfterCutsceneAction_l6943c0(), 0xf4061ff25a2163d6, 2,
                      g_action_blend_time_zero, g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
        UnkSendAction(self->owner->animation, AfterCutsceneAction_l6943c0(), 0x722b01c64fe0ffe0, 2,
                      g_action_blend_time_zero, g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
    }
    self->field_0x14cd4 = 0;

    UnkScorpiusActor_l6943c0* samus = reinterpret_cast<UnkScorpiusActor_l6943c0*>(fn_7100dec788(g_unk_7101d47310));
    UnkScorpiusActor_l6943c0* samus_landmark = FindLandmark_l6943c0("LM_ScorpiusAfterCutsceneSamus");
    if (samus && samus_landmark) {
        samus->vf_0xd0(samus_landmark->transform.GetTranslation(), true);
        samus->vf_0xd8(samus_landmark->transform.GetAngle(), true);
    }
    if (samus && samus->animation)
        UnkSendAction(samus->animation, AfterCutsceneAction_l6943c0(), 0xf4061ff25a2163d6, 2, g_action_blend_time_zero,
                      g_anim_time_ref_start, base::global::timeline::AllLayers().bits);

    if (void* holder = fn_7100defcec(g_unk_7101d47310)) {
        UnkCameraCtrl* camera = fn_71010e2080(holder);
        reinterpret_cast<void (*)(UnkCameraCtrl*)>(camera->vtable[0x88 / 8])(camera);
    }

    if (self->phase == 2) {
        if (UnkScorpiusActor_l6943c0* landmark = FindLandmark_l6943c0("LM_ScorpiusAfterDeactivateOCCutscene")) {
            self->owner->vf_0xd0(landmark->transform.GetTranslation(), true);
            self->owner->vf_0xd8(landmark->transform.GetAngle(), true);
        }
        if (self->owner->animation)
            fn_710069409c(reinterpret_cast<UnkScorpiusAI_b59a4*>(self),
                          reinterpret_cast<const UnkScorpiusKey_b59a4*>(&g_unk_7172704200), true, 0.0f, -1.0f);
        UnkScorpiusActor_l6943c0* landmark = FindLandmark_l6943c0("LM_ScorpiusAfterDeactivateOCCutsceneSamus");
        if (samus && landmark) {
            samus->vf_0xd0(landmark->transform.GetTranslation(), true);
            samus->vf_0xd8(landmark->transform.GetAngle(), true);
        }
        if (samus && samus->animation)
            UnkSendAction(samus->animation, AfterCutsceneAction_l6943c0(), 0xf4061ff25a2163d6, 2, g_action_blend_time_zero,
                          g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
        for (const CStrId& name : g_unk_7172704208)
            MakeBreakable_l6943c0(name);
        UpdateRange_l6943c0(self);
    }
    self->field_0x14cd0 = true;
}
