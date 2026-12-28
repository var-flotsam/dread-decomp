// UnkTU2656: starts a fade on the node at +0x18 of the effects' owner, clamping both colours to be
// non-negative and scaling their alpha.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkFadeColor.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU286.h"
#include "types.h"

struct UnkFadeOwner_l053968 {
    u8 pad_0x0[0x18];
    u8 node;
};

struct UnkFadeUser_l053968 {
    UnkFadeOwner_l053968* owner;
};

static inline f32 UnkClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7101053968(void* effects, base::math::Vector3* a, base::math::Vector3* b, f32 x, f32 y, f32 z) {
    UnkFadeColor to(UnkClampPositive(a->x), UnkClampPositive(a->y), UnkClampPositive(a->z),
                    UnkClampPositive(y * 1.2f));
    UnkFadeColor from(UnkClampPositive(b->x), UnkClampPositive(b->y), UnkClampPositive(b->z),
                      UnkClampPositive(z * 1.2f));
    fn_7100209968(&static_cast<UnkFadeUser_l053968*>(effects)->owner->node, x, &to, &from);
}
