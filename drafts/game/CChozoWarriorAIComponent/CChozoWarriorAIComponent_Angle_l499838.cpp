// CChozoWarriorAIComponent's unit: when the owner is within 200 units of the stored target point and its
// animation is in a given state, sends it an action; then writes the stored angle (in degrees) to the
// animation's "Angle" property. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::global::CStrId;

struct UnkChozoWarriorOwner_l499838 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;
};

struct UnkPoint_l499838 {
    f32 x;
    f32 y;
    f32 z;
};

inline UnkPoint_l499838 operator-(const UnkPoint_l499838& a, const UnkPoint_l499838& b) {
    UnkPoint_l499838 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    return result;
}

inline UnkPoint_l499838 OwnerPos(const UnkChozoWarriorOwner_l499838* owner) {
    UnkPoint_l499838 pos;
    pos.x = owner->x;
    pos.y = owner->y;
    pos.z = owner->z;
    return pos;
}

struct UnkChozoWarriorAim_l499838 {
    f32 angle;
    u8 pad_0x4[4];
    UnkPoint_l499838 point;
};

struct UnkChozoWarriorAI_l499838 {
    u8 pad_0x0[0x30];
    UnkChozoWarriorOwner_l499838* owner;
    u8 pad_0x38[0x149a8 - 0x38];
    UnkChozoWarriorAim_l499838 aim;
};

inline f32 Square(f32 value) {
    return value * value;
}

void fn_7100499838(UnkChozoWarriorAI_l499838* self) {
    UnkChozoWarriorOwner_l499838* owner = self->owner;
    UnkAnimationComponent* animation = owner->animation;
    if (!animation)
        return;

    // The approach action: mode 2 with the all-bits mask.
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    UnkChozoWarriorAim_l499838& aim = self->aim;
    UnkPoint_l499838 delta = OwnerPos(owner) - aim.point;
    f32 dist2 = Square(delta.x) + Square(delta.y) + Square(delta.z);
    if (dist2 <= 40000.0f && fn_710117ae38(animation, 0x509577d016e982c2ull, false)) {
        mode.id = 2;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0x318c3cc91bcee66full, 0xf4061ff25a2163d6ull, &mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
    }

    PropertyBag* properties = reinterpret_cast<PropertyBag*>(animation->field_0x80);
    CStrId key("Angle", true);
    fn_710033187c(properties, key, (f32)(aim.angle * 180.0f / 3.141592653589793));
}
