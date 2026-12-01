// Per-frame update of a boss fight timer: advances the timer at 0x138 by the frame time, lets the
// Chozo Warrior X AI component fn_710048fc80 run when the owner's attack is a let-boss-die track
// and its object at +0x240 answers true to vtable slot 0x2d8, then, for the player's ultimate
// grab energy recharge attack, retunes the player's object at +0x1c0: when its two floats at
// 0x50 leave a positive amount to cover, the vtable slot 0x168 is called with the rate.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoWarriorXAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::CClass;

struct UnkObject_710048a474 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkObject_710048a474*)>(vtable[0])(this); }
    bool vf_0x2d8() { return reinterpret_cast<bool (*)(UnkObject_710048a474*)>(vtable[0x5b])(this); }
};

struct UnkPlayerObject {
    void** vtable;
    u8 pad_0x8[0x48];
    f32 field_0x50;
    f32 field_0x54;
    void vf_0x180(u32 a, u32 b) { reinterpret_cast<void (*)(UnkPlayerObject*, u32, u32)>(vtable[0x30])(this, a, b); }
    void vf_0x168(u32 mode, f32 rate) {
        reinterpret_cast<void (*)(UnkPlayerObject*, u32, f32)>(vtable[0x2d])(this, mode, rate);
    }
};

using UnkAttack = UnkAnimationComponent;

struct UnkPlayer {
    u8 pad_0x0[0x1c0];
    UnkPlayerObject* field_0x1c0;
    u8 pad_0x1c8[0x58];
    UnkAttack* field_0x220;
};

struct UnkOwner_710048a474 {
    u8 pad_0x0[0x220];
    UnkAttack* field_0x220;
    u8 pad_0x228[0x18];
    UnkObject_710048a474* field_0x240;
};

struct UnkSelf_710048a474 {
    u8 pad_0x0[8];
    UnkOwner_710048a474* field_0x8;
    u8 pad_0x10[0x128];
    f32 field_0x138;
};

struct UnkAIComponent_7100489ea0;

void fn_710048a474(UnkSelf_710048a474* self, f32 delta) {
    f32 previous = self->field_0x138;
    f32 timer = previous + delta;
    UnkOwner_710048a474* owner = self->field_0x8;
    self->field_0x138 = timer;
    if (fn_710117b348(owner->field_0x220, fn_7100c3aaa8())) {
        if (self->field_0x8->field_0x240->vf_0x2d8()) {
            UnkObject_710048a474* object = self->field_0x8->field_0x240;
            UnkObject_710048a474* component = nullptr;
            if (object && fn_710009d50c(object->vf_0x0(), fn_710048db44()))
                component = object;
            fn_710048fc80(reinterpret_cast<UnkAIComponent_7100489ea0*>(component));
        }
    }
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (!player)
        return;
    UnkAttack* attack = player->field_0x220;
    if (!attack)
        return;
    if (!fn_710117b348(attack, fn_7100c63ac8()))
        return;
    UnkTrackQuery query = {fn_7100c63ac8(), nullptr, -1.0f};
    fn_710117b08c(attack, &query);
    if (!query.result)
        return;
    f32 limit = query.result->field_0x14;
    f32 elapsed = fn_7101177ea0(attack, 0xf4061ff25a2163d6ull);
    player = fn_7100dec788(g_unk_7101d47310);
    if (!player)
        return;
    UnkPlayerObject* object = player->field_0x1c0;
    if (!object)
        return;
    f32 scaled = 0.7f * object->field_0x50;
    f32 current = object->field_0x54;
    f32 remaining = scaled - current;
    if (remaining > 0.0f) {
        f32 span = limit - elapsed;
        f32 rate = scaled;
        if (span > 0.0f)
            rate = current + remaining / span;
        object->vf_0x168(1, rate);
    }
}
