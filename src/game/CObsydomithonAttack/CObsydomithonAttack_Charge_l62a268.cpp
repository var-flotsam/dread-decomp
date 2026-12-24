// CObsydomithonAttack's unit (tools/tu_map.py unit 945): with an Obsydomithon AI component and a character
// class on the owner, starts the charge animation when in a charge pose track and in reach (and marks +0x54),
// else runs the next step (fn_710062a3e8) unless the state rules it out. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CObsydomithonAttack.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkObsydomithonCheck_b0119;
struct UnkObsydomithonAttack_l62a3e8;

extern CStrId g_unk_71726f8e00 __attribute__((visibility("hidden")));

const base::reflection::CClass* fn_7100c41d18();  // CCharClassObsydomithonChargePoseTrack::refl_GetClass
bool fn_71006298d4(UnkObsydomithonCheck_b0119* self);
void fn_710062a3e8(UnkObsydomithonAttack_l62a3e8* self, bool flag);

struct UnkObsydomithonOwner_l62a268 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
};

struct UnkObsydomithonAttack_l62a268 {
    void** vtable;
    UnkObsydomithonOwner_l62a268* owner;  // 0x8
    u8 pad_0x10[0x40];
    s32 state;        // 0x50
    s32 field_0x54;
};

// The object when it is an Obsydomithon AI component, else null.
static inline ReflectedObject* AsObsydomithon(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710062c51c()) ? object : nullptr;
}

// Has the AI, if there is one, play `action` on the full body, in mode 2.
static inline bool Play_l62a268(UnkInPathPatrolAI_l38ce9c* ai, const CStrId* action) {
    if (!ai)
        return false;
    u64 track = GameManagerIdTable().field_0x10c0.data->Key();  // "FullBody"
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 2;
    return fn_7101110964(ai, action, reinterpret_cast<const UnkAnimKey_l38ce9c*>(&track),
                         reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&mode), -1.0f, 0.0f);
}

void fn_710062a268(void* attack, bool restart) {
    auto* self = static_cast<UnkObsydomithonAttack_l62a268*>(attack);
    ReflectedObject* obsydomithon = AsObsydomithon(self->owner ? self->owner->ai : nullptr);
    UnkAnimationComponent* charClass = self->owner ? self->owner->animation : nullptr;
    if (!charClass || !obsydomithon)
        return;
    bool inReach = fn_71006298d4(reinterpret_cast<UnkObsydomithonCheck_b0119*>(self));
    if (fn_710117b348(charClass, fn_7100c41d18())) {
        if (inReach && Play_l62a268(reinterpret_cast<UnkInPathPatrolAI_l38ce9c*>(obsydomithon), &g_unk_71726f8e00)) {
            self->field_0x54 = 1;
            return;
        }
    } else {
        if (self->state == 6)
            return;
        if (self->state == 1 && inReach)
            return;
    }
    fn_710062a3e8(reinterpret_cast<UnkObsydomithonAttack_l62a3e8*>(self), restart);
}
