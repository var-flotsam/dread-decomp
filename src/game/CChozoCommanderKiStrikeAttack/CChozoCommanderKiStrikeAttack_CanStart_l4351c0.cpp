// CChozoCommanderKiStrikeAttack's unit: whether the Ki strike may start, from the base check, the cooldown,
// the commander lists and the AI component's distances.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSentenceSphereEntry;
struct UnkSentenceSphereList {
    UnkSentenceSphereEntry** data;
    u32 count;
};
UnkSentenceSphereList* fn_710045bc94();

struct UnkCommanderEntry_ovb0073;
struct UnkCommanderList_ovb0073 {
    UnkCommanderEntry_ovb0073** data;
    u32 count;
};
UnkCommanderList_ovb0073* fn_7100459f94();

struct UnkKiStrikeClass_l4351c0 {
    u8 pad_0x0[0x15b0];
    f32 cooldown;  // 0x15b0
};

struct UnkKiStrikeAI_l4351c0 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x15d08 - 0x18];
    f32 timer;  // 0x15d08
    u8 pad_0x15d0c[0x15ed0 - 0x15d0c];
    bool near;  // 0x15ed0
    bool side;  // 0x15ed1
};

struct UnkKiStrikeDef_l4351c0 {
    u8 pad_0x0[0x140];
    f32 range;  // 0x140
};

struct UnkKiStrike_l4351c0 {
    void* vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    UnkKiStrikeDef_l4351c0* def;  // 0x50
    u8 pad_0x58[0xc];
    f32 field_0x64;  // 0x64
    f32 field_0x68;  // 0x68
};

// Whether the attack is ready and the target far enough for it. Near a wall the attack's own range decides;
// elsewhere the room ahead does, or the room behind the target when the commander may strike from that side.
static inline int IsOutOfReach(UnkKiStrike_l4351c0* self, ReflectedObject* ai, UnkKiStrikeAI_l4351c0* commander,
                               UnkActor* target, bool ready) {
    f32 distance = 0.0f;
    fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &distance);
    int out = 0;
    if (!ready)
        return out;
    if (commander->near) {
        bool close = distance < self->def->range + self->field_0x64;
        out = !close;
        if (close)
            return out;
    } else {
        f32 reach = 0.0f;
        fn_71010fc778(ai, &reach);
        if (reach + 10.0f < self->field_0x68) {
            if (commander->side)
                out = distance - __builtin_fabsf(target->field_0x44 - self->owner->field_0x44) + 10.0f >=
                      self->field_0x68;
            return out;
        }
    }
    return 1;
}

bool fn_71004351c0(UnkKiStrike_l4351c0* self) {
    bool ok = fn_710042bb38(reinterpret_cast<UnkHypersparkAttack3_ovb0023*>(self));
    ReflectedObject* object = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (object && !fn_710009d50c(object->refl_GetDynamicClass(), fn_710044e708()))
        object = nullptr;
    UnkKiStrikeAI_l4351c0* ai = static_cast<UnkKiStrikeAI_l4351c0*>(object);
    UnkKiStrikeAI_l4351c0* commander = nullptr;
    UnkKiStrikeClass_l4351c0* cls = nullptr;
    if (ai) {
        ReflectedObject* tunables = ai->char_class;
        if (tunables && !fn_710009d50c(tunables->refl_GetDynamicClass(), fn_710044d0c0()))
            tunables = nullptr;
        cls = reinterpret_cast<UnkKiStrikeClass_l4351c0*>(tunables);
        commander = ai;
    }
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!cls || !target)
        return ok;
    bool ready = ok && !(cls->cooldown > 0.0f && commander->timer < cls->cooldown) && fn_710045bc94()->count == 0 &&
                 fn_7100459f94()->count == 0;
    return IsOutOfReach(self, ai, commander, target, ready) != 0;
}
