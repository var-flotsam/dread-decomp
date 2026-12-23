// CScorpiusAIComponent unit: the step after the intro cutscenes. Moves the owner and Samus to their landmarks,
// restarts their animations, makes two husks breakable and picks the two ends of the track it patrols.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassScorpiusAIComponent.h"
#include "game/CMagnetSurfaceHuskComponent.h"
#include "game/CScorpiusAIComponent.h"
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
using base::reflection::UnkReflTypeIdArg;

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
    bool closed;  // 0x94
    u8 pad_0x95[0x10ab];
    s32 phase;  // 0x1140
    u8 pad_0x1144[0x13b8c];
    bool field_0x14cd0;
    u8 pad_0x14cd1[3];
    u32 field_0x14cd4;
    u8 pad_0x14cd8[0x18];
    f32 field_0x14cf0;
    f32 field_0x14cf4;
};
static_assert(__builtin_offsetof(UnkScorpiusAI_l6943c0, phase) == 0x1140, "phase");
static_assert(__builtin_offsetof(UnkScorpiusAI_l6943c0, field_0x14cd0) == 0x14cd0, "field_0x14cd0");
static_assert(__builtin_offsetof(UnkScorpiusAI_l6943c0, field_0x14cf0) == 0x14cf0, "field_0x14cf0");

struct UnkScorpiusTunables_l6943c0 {
    u8 pad_0x0[0x4c];
    f32 field_0x4c;
    f32 field_0x50;
};

struct UnkMagnetSurfaceHusk_b48;
struct UnkScorpiusKey_b59a4;

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172704208[2];  // the two husks' names
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172704200;

static inline UnkScorpiusActor_l6943c0* FindLandmark(const char* name) {
    UnkGameManager* manager = g_unk_7101d47310;
    u32 value = g_unk_71727bebb8;
    u64 id = StringCrc64(name, __builtin_strlen(name));
    u32 kind = value;
    return static_cast<UnkScorpiusActor_l6943c0*>(fn_7100deba8c(manager, &id, &kind));
}

static inline void MoveTo(UnkScorpiusActor_l6943c0* const& actor, UnkScorpiusActor_l6943c0* landmark) {
    actor->vf_0xd0(landmark->transform.GetTranslation(), true);
    actor->vf_0xd8(landmark->transform.GetAngle(), true);
}

static inline void Send(UnkAnimationComponent* animation, u64 hash, u64 kind, UnkReflTypeIdArg* mode,
                        UnkReflTypeIdArg* mask) {
    mode->id = 2;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, kind, mode, &g_action_blend_time_zero,
                                          &g_anim_time_ref_start, mask);
}

static inline void MakeBreakable(const CStrId& name) {
    u64 key = name.data->Key();
    UnkGameManager* manager = g_unk_7101d47310;
    u32 kind = g_unk_71727bebb8;
    UnkWeakTarget* target = fn_7100debbc8(manager, &key, &kind);
    fn_7100925348(reinterpret_cast<UnkMagnetSurfaceHusk_b48*>(fn_7100692bb0(target)), true);
}

void fn_71006943c0(UnkScorpiusAI_l6943c0* self) {
    switch (0) {
    // One request argument pair per send, each in a slot of its own.
    UnkReflTypeIdArg mode1, mask1, mode2, mask2, mode3, mask3, mode4, mask4;
    default:
    if (UnkScorpiusActor_l6943c0* landmark = FindLandmark("LM_ScorpiusAfterCutscene"))
        MoveTo(self->owner, landmark);
    if (self->owner->animation) {
        Send(self->owner->animation, GameManagerIdTable().field_0x1d78.data->Key(), 0xf4061ff25a2163d6, &mode1, &mask1);
        Send(self->owner->animation, GameManagerIdTable().field_0x1d78.data->Key(), 0x722b01c64fe0ffe0, &mode2, &mask2);
    }
    self->field_0x14cd4 = 0;

    UnkScorpiusActor_l6943c0* samus = reinterpret_cast<UnkScorpiusActor_l6943c0*>(fn_7100dec788(g_unk_7101d47310));
    UnkScorpiusActor_l6943c0* samus_landmark = FindLandmark("LM_ScorpiusAfterCutsceneSamus");
    if (samus && samus_landmark)
        MoveTo(samus, samus_landmark);
    if (samus && samus->animation)
        Send(samus->animation, GameManagerIdTable().field_0x1d78.data->Key(), 0xf4061ff25a2163d6, &mode3, &mask3);

    if (void* holder = fn_7100defcec(g_unk_7101d47310)) {
        UnkCameraCtrl* camera = fn_71010e2080(holder);
        reinterpret_cast<void (*)(UnkCameraCtrl*)>(camera->vtable[0x88 / 8])(camera);
    }

    if (self->phase == 2) {
        if (UnkScorpiusActor_l6943c0* landmark = FindLandmark("LM_ScorpiusAfterDeactivateOCCutscene"))
            MoveTo(self->owner, landmark);
        if (self->owner->animation)
            fn_710069409c(reinterpret_cast<UnkScorpiusAI_b59a4*>(self),
                          reinterpret_cast<const UnkScorpiusKey_b59a4*>(&g_unk_7172704200), true, 0.0f, -1.0f);
        UnkScorpiusActor_l6943c0* landmark = FindLandmark("LM_ScorpiusAfterDeactivateOCCutsceneSamus");
        if (samus && landmark)
            MoveTo(samus, landmark);
        if (samus && samus->animation)
            Send(samus->animation, GameManagerIdTable().field_0x1d78.data->Key(), 0xf4061ff25a2163d6, &mode4, &mask4);
        MakeBreakable(g_unk_7172704208[0]);
        MakeBreakable(g_unk_7172704208[1]);
        u32 segments = self->point_count - (!self->closed && self->point_count != 0);
        if (segments != 0) {
            Vector3 last = self->points[segments];
            Vector3 first = self->points[0];
            const base::math::Matrix44& matrix =
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&self->owner->transform));
            const UnkScorpiusTunables_l6943c0& tunables =
                reinterpret_cast<const UnkScorpiusTunables_l6943c0&>(g_tunable_char_class_scorpius_ai_component);
            if (matrix.m[2] > 0.0f) {
                self->field_0x14cf0 = tunables.field_0x50 + first.x;
                self->field_0x14cf4 = last.x - tunables.field_0x4c;
            } else {
                self->field_0x14cf0 = last.x - tunables.field_0x50;
                self->field_0x14cf4 = tunables.field_0x4c + first.x;
            }
        }
    }
    self->field_0x14cd0 = true;
    }
}
