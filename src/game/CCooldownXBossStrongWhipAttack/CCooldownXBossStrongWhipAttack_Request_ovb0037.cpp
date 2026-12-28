// CCooldownXBossStrongWhipAttack's unit (tools/tu_map.py): fills in a request when the owner (+0x8) has an
// animation component (+0x220): flags +0x49 and +0xc8, a direction at +0x4c picked by the component's
// id-4 test (fn_7101178e6c) from two constants, and 1.0 at +0x50.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/CAnimationComponent.h"
#include "game/UnkCooldownAttack_ovb0037.h"
#include "game/UnkCooldownOwner_ovb0037.h"
#include "game/UnkCooldownRequest_ovb0037.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "types.h"

struct UnkTakumakuComponent;

// As src/game/CBatalloonAIComponent/fn_71003de7b4.cpp declares them.

extern const UnkVec3 g_unk_7101649b20 __attribute__((visibility("hidden")));
extern const UnkVec3 g_unk_7101649b2c __attribute__((visibility("hidden")));

static_assert(__builtin_offsetof(UnkCooldownRequest_ovb0037, field_0xc8) == 0xc8, "layout");

void fn_71004ca9e0(UnkCooldownAttack_ovb0037* self, void*, UnkCooldownRequest_ovb0037* request) {
    UnkTakumakuComponent* anim = self->owner->anim;
    if (!anim)
        return;
    request->field_0x49 = true;
    request->field_0xc8 = 1;
    bool high = fn_7101178e6c(anim, 4);
    fn_710007b444(request->field_0x4c, high ? &g_unk_7101649b20 : &g_unk_7101649b2c);
    request->field_0x50 = 1.0f;
}
