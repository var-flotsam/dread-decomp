// CChozoCommanderKiCounterAttack's unit: when the tunable flag is on, the cooldown has run out and the player
// is within range of a commander owner, restarts the cooldown, shakes the boss camera and sends the counter
// action. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassBlockableWarningRadius.h"
#include "game/UnkActor.h"
#include "game/UnkBossCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "base/math/CVectorOps.h"
#include "types.h"

extern base::reflection::UnkTunable g_unk_71726c91d0;

struct UnkKiTunableFlags_l42e8bc {
    u8 pad_0x0[0x29];
    bool field_0x29;
};

struct UnkKiRange_l42e8bc {
    u8 pad_0x0[0x28];
    f32 field_0x28;
};

struct UnkKiCommanderAI_l42e8bc : base::reflection::ReflectedObject {
    u8 pad_0x8[0x8];
    base::reflection::ReflectedObject* charClass;
    u8 pad_0x18[0x15f00 - 0x18];
    bool field_0x15f00;
};
static_assert(__builtin_offsetof(UnkKiCommanderAI_l42e8bc, field_0x15f00) == 0x15f00, "layout");

struct UnkKiSettings_l42e8bc {
    u8 pad_0x0[0x108];
    f32 cooldown;
};

struct UnkKiCounterAttack_l42e8bc {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x40];
    UnkKiSettings_l42e8bc* settings;
    u8 pad_0x58[0x2];
    bool field_0x5a;
    u8 pad_0x5b[0x1];
    f32 cooldown;
};

static inline UnkKiCommanderAI_l42e8bc* AsCommander(void* component) {
    auto* object = static_cast<UnkKiCommanderAI_l42e8bc*>(component);
    if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710044e708()))
        return object;
    return nullptr;
}

static inline bool HasCommanderClass(UnkKiCommanderAI_l42e8bc* ai) {
    base::reflection::ReflectedObject* charClass = ai ? ai->charClass : nullptr;
    return charClass ? fn_710009d50c(charClass->refl_GetDynamicClass(), fn_710044d0c0()) : false;
}

static inline base::math::CVector3D Position_l42e8bc(const UnkActor* actor) {
    return base::math::CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline f32 DistanceSq_l42e8bc(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    f32 dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

// Whether the player is within the counter range of the owner.
static inline bool IsInRange(const UnkActor* player, const UnkActor* owner) {
    const UnkKiRange_l42e8bc* limits = reinterpret_cast<const UnkKiRange_l42e8bc*>(&g_unk_71726c4890);
    return DistanceSq_l42e8bc(Position_l42e8bc(player), Position_l42e8bc(owner)) <= limits->field_0x28 * limits->field_0x28;
}

bool fn_710042e8bc(UnkKiCounterAttack_l42e8bc* self) {
    if (!reinterpret_cast<const UnkKiTunableFlags_l42e8bc*>(&g_unk_71726c91d0)->field_0x29 || !(self->cooldown < 0.0f))
        return false;
    UnkKiCommanderAI_l42e8bc* ai = AsCommander(self->owner->field_0x240);
    bool isCommander = HasCommanderClass(ai);
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    UnkActor* player = fn_7100d7c990(self->owner);
    bool triggered = false;
    if (isCommander && player && IsInRange(player, self->owner)) {
        self->cooldown = self->settings->cooldown;
        if (void* holder = fn_7100defcec(g_unk_7101d47310)) {
            UnkCameraCtrl* camera = fn_71010e2080(holder);
            if (camera && fn_710009d50c(camera->vf_0x0(), fn_710074eca8()))
                static_cast<UnkBossCameraCtrl*>(camera)->field_0x344 = 15.0f;
        }
        triggered = true;
        if (void* target = self->owner->field_0x220) {
            mode.id = 1;
            mask.id = base::global::timeline::AllLayers().bits;
            bool sent = CAnimationComponent_SendActionToTrack(target, 0xe2995227e4e9a126, 0xf4061ff25a2163d6, &mode,
                                                              &g_action_blend_time_default, &g_anim_time_ref_start,
                                                              &mask);
            self->field_0x5a = sent;
            if (sent)
                ai->field_0x15f00 = true;
        }
    }
    return triggered;
}
