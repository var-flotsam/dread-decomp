// CSabotoruSpawnPointComponent's unit: a reflected setter that copies the
// link (a callback set holding a lazily resolved handle) passed as its argument into the component's
// link at +0x3b8, unless either one is resolved to a dead target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflValue.h"
#include "game/UnkLink_7101a33fa0.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkSabotoruSpawnPoint_la1c634 {
    u8 pad_0x0[0x3b8];
    UnkLink_7101a33fa0 link;  // 0x3b8
};

struct UnkReflSelf_la1c634 {
    void* vtable;
    UnkSabotoruSpawnPoint_la1c634* component;  // 0x8
};

// The argument's storage: out of line when flagged so or larger than 8 bytes.
static inline const void* ArgValue(const UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

void fn_7100a1c634(UnkReflSelf_la1c634* self, UnkReflValue* const* args) {
    const UnkReflValue* arg = args[0];
    UnkSabotoruSpawnPoint_la1c634* component = self->component;
    UnkLink_7101a33fa0 link(*static_cast<const UnkLink_7101a33fa0*>(ArgValue(arg)));
    if (link.HasTargetIfResolved() && component->link.HasTargetIfResolved())
        component->link = link;
}
