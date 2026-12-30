// CBehaviorTreeAIComponent unit (tools/tu_map.py, the name from reflection): the constructor body of
// fn_710036a3e4 (src/game/CBehaviorTreeAIComponent/CBehaviorTreeAIComponent_Ctor_A2_b76.cpp) without the
// class-entry pass: the base constructor (fn_71010f813c), the vtable, and the 7 bytes at +0x146ac and the 16
// at +0x146b8 cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBehaviorTreeAIComponent.h"
#include "game/UnkObject_7101a24230.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkBtAI_A2_b76;
struct UnkBtAI_ovb0016;

void fn_710036932c(UnkBtAI_ovb0016* object) {
    fn_71010f813c(reinterpret_cast<UnkBtAI_A2_b76*>(object));
    auto* self = reinterpret_cast<UnkObject_7101a24230*>(object);
    self->vtable = reinterpret_cast<char*>(g_unk_7101a24230) + 0x10;
    __builtin_memset(self->block_0x146ac, 0, sizeof(self->block_0x146ac));
    __builtin_memset(self->block_0x146b8, 0, sizeof(self->block_0x146b8));
}
