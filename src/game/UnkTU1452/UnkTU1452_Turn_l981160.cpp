// Unit 1452: picks the animation to play from whether the target point lies on the side the actor
// faces (its transform's y angle), the owner's state and the given flags and speed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1450.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "types.h"

void fn_7100981604(UnkUnit1452_b56* self, bool flag);
void fn_71009817c4(UnkUnit1452_b56* self, bool flag);
void fn_7100981aac(UnkUnit1452_b56* self, bool flag);
void fn_7100981c6c(UnkUnit1452_b56* self, bool flag);

struct UnkOwner_l981160 {
    u8 pad_0x0[0x2b0];
    char* state;  // 0x2b0
};

struct UnkActor_l981160 {
    u8 pad_0x0[0x10];
    f32 x;  // 0x10
    u8 pad_0x14[0xa4];
    Transform xform;  // 0xb8
};

static inline bool IsInFront(UnkActor_l981160* actor, const f32* point) {
    f32 dx = *point - actor->x;
    return dx * actor->xform.GetAngle().y > 0.0f;
}

void fn_7100981160(UnkUnit1452_b56* self, UnkActor_l981160* actor, const f32* point, f32 speed, bool turn,
                   bool flag) {
    UnkOwner_l981160* owner = reinterpret_cast<UnkOwner_l981160*>(fn_710097f1b8(self));
    if (fn_710034f544(owner->state) == 1 || IsInFront(actor, point)) {
        if (turn)
            fn_71009817c4(self, flag);
        else if (speed < 0.0f)
            fn_7100981c6c(self, flag);
        else
            fn_7100981aac(self, flag);
    } else {
        fn_7100981604(self, flag);
    }
}
