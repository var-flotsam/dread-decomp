// CObsydomithonAttack's unit (tools/tu_map.py unit 945): with an Obsydomithon AI component and a character
// class on the owner, starts the charge animation when in a charge pose track and in reach (and marks +0x54),
// else runs the next step (fn_710062a3e8) unless the state rules it out. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkObsydomithonCheck_b0119;

extern CStrId g_unk_71726f8e00 __attribute__((visibility("hidden")));

const base::reflection::CClass* fn_7100c41d18();  // CCharClassObsydomithonChargePoseTrack::refl_GetClass
bool fn_71006298d4(UnkObsydomithonCheck_b0119* self);

struct UnkObsydomithonAttack_l62a268 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    s32 state;        // 0x50
    s32 field_0x54;

    UnkAnimationComponent* CharClass() const {
        return owner ? static_cast<UnkAnimationComponent*>(owner->field_0x220) : nullptr;
    }
};

void fn_710062a3e8(UnkObsydomithonAttack_l62a268* self, bool restart);

// The id table's slot at +0x10c0, the charge animation's key.
struct UnkObsydomithonIds_l62a268 {
    u8 pad_0x0[0x10c0];
    CStrId field_0x10c0;
};

void fn_710062a268(UnkObsydomithonAttack_l62a268* self, bool restart) {
    if (!self->owner)
        return;
    auto* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (!ai)
        return;
    ReflectedObject* obsydomithon = fn_710009d50c(ai->refl_GetDynamicClass(), fn_710062c51c()) ? ai : nullptr;
    UnkAnimationComponent* charClass = self->CharClass();
    if (!charClass || !obsydomithon)
        return;
    bool inReach = fn_71006298d4(reinterpret_cast<UnkObsydomithonCheck_b0119*>(self));
    if (fn_710117b348(charClass, fn_7100c41d18())) {
        if (inReach) {
            u64 key = reinterpret_cast<UnkObsydomithonIds_l62a268&>(GameManagerIdTable()).field_0x10c0.data->Key();
            u32 flags = 2;
            if (fn_7101110964(reinterpret_cast<UnkInPathPatrolAI_l38ce9c*>(obsydomithon), &g_unk_71726f8e00,
                              reinterpret_cast<const UnkAnimKey_l38ce9c*>(&key),
                              reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f)) {
                self->field_0x54 = 1;
                return;
            }
        }
    } else {
        if (self->state == 6)
            return;
        if (self->state == 1 && inReach)
            return;
    }
    fn_710062a3e8(self, restart);
}
