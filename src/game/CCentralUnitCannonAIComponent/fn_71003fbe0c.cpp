// CCentralUnitCannonAIComponent unit (tools/tu_map.py): after the base's part (fn_71010f97ec), when the
// owner (+0x30) tracks an object (+0x220), hooks the callback fn_71003fe80c (link at +0x14a28, handle at
// +0x14a40) up to it, dropping any earlier handle first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkAnimationLink.h"
#include "types.h"

u32 fn_71003fe80c(char* p0, char* p1);

struct UnkCannonAI_l3fbe0c {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x149f0];
    UnkAnimationLink link;  // 0x14a28
};
static_assert(__builtin_offsetof(UnkCannonAI_l3fbe0c, link) == 0x14a28, "link");

// The base AI component's part (src/game/UnkTU2702/fn_71010f97ec.cpp).
struct UnkAIComponent_l0f97ec;
void fn_71010f97ec(UnkAIComponent_l0f97ec* self);

void fn_71003fbe0c(UnkCannonAI_l3fbe0c* self) {
    fn_71010f97ec(reinterpret_cast<UnkAIComponent_l0f97ec*>(self));
    if (UnkWeakTarget* track = static_cast<UnkWeakTarget*>(self->owner->field_0x220)) {
        self->link.context = self;
        self->link.callback = reinterpret_cast<void (*)()>(fn_71003fe80c);
        self->link.Attach(track);
    }
}
