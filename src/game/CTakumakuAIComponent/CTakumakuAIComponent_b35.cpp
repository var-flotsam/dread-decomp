// A function in the CTakumakuAIComponent unit: on event 6, when the object at +0x30 has a component at
// +0x220 for which fn_7101178e6c(…, 11) holds, fn_71006d5bf8 runs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "types.h"

struct UnkTakumakuComponent;
struct UnkTakumakuOwner {
    u8 unk_0x0[0x220];
    UnkTakumakuComponent* field_0x220;
};
struct UnkTakumakuAI {
    u8 unk_0x0[0x30];
    UnkTakumakuOwner* owner;
};

void fn_71006d5bf8(UnkTakumakuAI* self);

void fn_71006d5ba8(UnkTakumakuAI* self, u32 event) {
    UnkTakumakuOwner* owner = self->owner;
    if (owner == nullptr)
        return;
    UnkTakumakuComponent* component = owner->field_0x220;
    if (event != 6)
        return;
    if (component != nullptr && fn_7101178e6c(component, 11))
        fn_71006d5bf8(self);
}
