// Switches the owner's attack between two modes by the sign of the owner's facing (the x of the
// third column of its transform's matrix, fn_710002614c): calls fn_7101178e08 with mode 5 for a
// negative value (4 otherwise) and fn_710117662c with the opposite mode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/UnkSelf.h"
#include "types.h"

struct UnkAttack;

struct UnkOwner {
    u8 pad_0x0[0x38];
    u8 field_0x38[1];
    u8 pad_0x39[0x1e7];
    UnkAttack* field_0x220;
};

struct UnkActorTarget;
struct UnkActorTarget;

void fn_7100498db8(UnkSelf* self) {
    UnkOwner* owner = self->field_0x30;
    UnkAttack* attack = owner->field_0x220;
    if (attack) {
        bool negative = !(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38)).m[2] >= 0.0f);
        u32 first = negative ? 5 : 4;
        u32 second = negative ? 4 : 5;
        fn_7101178e08(reinterpret_cast<UnkActorTarget*>(attack), first, 0, 0, -1.0f);
        fn_710117662c(reinterpret_cast<UnkActorTarget*>(attack), second, 1, false, false, -1.0f);
    }
}
