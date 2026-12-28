// Unit 1501: the position held by the movement's mode of kind 6 when it has one, else the actor's own
// position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "game/UnkTU1501.h"

struct UnkMode_l9ebe68 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10, the mode's kind
    u8 pad_0x14[0x188];
    base::math::Vector3 field_0x19c;
};

struct UnkActor_l9ebe68 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
};

struct UnkMovement_l9ebe68 {
    u8 pad_0x0[0x30];
    UnkActor_l9ebe68* actor;  // 0x30
    u8 pad_0x38[0x2ce0];
    base::UnkCountedArray<UnkMode_l9ebe68*, 1> modes;  // 0x2d18
};
static_assert(__builtin_offsetof(UnkMovement_l9ebe68, modes) == 0x2d18, "layout");

base::math::Vector3 fn_71009ebe68(UnkHelper* helper) {
    UnkMovement_l9ebe68* self = reinterpret_cast<UnkMovement_l9ebe68*>(helper);
    UnkMode_l9ebe68* mode = base::FindState(self->modes, 6);
    if (mode)
        return mode->field_0x19c;
    return self->actor->transform.GetTranslation();
}
