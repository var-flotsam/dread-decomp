// CCharClassSteamJetComponent's unit (tools/tu_map.py): a constructor: the base, four empty lists,
// two list holders, two listeners bound to this object, a string-id list and a zero vector.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActivatableByProjectileComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/UnkSteamJetComponent_l898fbc.h"
#include "game/UnkTU341.h"
#include "types.h"

void fn_710089b03c(void* self, void* arg);
void fn_710089b040(void* self, void* arg);

void fn_7100898fbc(UnkSteamJetComponent_l898fbc* self) {
    fn_7100877960(self);
    self->vtable = g_unk_7101a7cad8 + 2;
    for (base::global::CRntVector<void*>& list : self->lists)
        new (&list) base::global::CRntVector<void*>(0xf);
    self->field_0xe0 = 0;
    self->field_0xe8 = 0;
    self->field_0xf0 = 0;
    self->field_0xf4 = false;
    new (&self->holder_a) UnkSteamJetListHolder_l898fbc();
    new (&self->holder_b) UnkSteamJetListHolder_l898fbc();
    self->listener_a.vtable = g_unk_7101a22d48 + 2;
    self->listener_a.owner = nullptr;
    self->listener_a.callback = nullptr;
    self->listener_a.field_0x18 = 0;
    self->listener_b.vtable = g_unk_7101a77000 + 2;
    self->listener_b.owner = nullptr;
    self->listener_b.callback = nullptr;
    self->listener_b.field_0x18 = 0;
    fn_7100893a1c(reinterpret_cast<char*>(self->ids));
    self->field_0x1f0.x = g_unk_710164779c.x;
    self->field_0x1f0.y = g_unk_710164779c.y;
    self->field_0x1f0.z = g_unk_710164779c.z;
    self->field_0x1fc = false;
    self->field_0x200 = 0;
    self->field_0x208 = false;
    self->listener_a.owner = self;
    self->listener_a.callback = fn_710089b03c;
    self->listener_b.owner = self;
    self->listener_b.callback = fn_710089b040;
}
