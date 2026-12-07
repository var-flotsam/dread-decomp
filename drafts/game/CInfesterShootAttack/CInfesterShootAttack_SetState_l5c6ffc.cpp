// CInfesterShootAttack's unit: stores a new state (+0x30); on entering state 2, when the owner's AI
// component (+0x240) is a CInfesterAIComponent, sends the attack a copy of the string id g_unk_71726ebbf0.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkShootAttack_b56a3;

struct UnkInfesterComponents_l5c6ffc {
    u8 pad_0x0[0x240];
    ReflectedObject* field_0x240;
};

struct UnkInfesterAttack_l5c6ffc {
    u8 pad_0x0[8];
    UnkInfesterComponents_l5c6ffc* owner;
    u8 pad_0x10[0x30 - 0x10];
    s32 state;
};

extern CStrId g_unk_71726ebbf0 __attribute__((visibility("hidden")));

void fn_71005c70e0(UnkShootAttack_b56a3* self, const CStrId* id);

void fn_71005c6ffc(UnkInfesterAttack_l5c6ffc* self, s32 state) {
    if (self->state == state)
        return;
    self->state = state;
    if (state != 2)
        return;
    ReflectedObject* ai = self->owner->field_0x240;
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005ca678())) {
        const CStrId id(g_unk_71726ebbf0);
        fn_71005c70e0(reinterpret_cast<UnkShootAttack_b56a3*>(self), &id);
    }
}
