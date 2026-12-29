// CScorpiusSpikeBallPrickAttack unit (tools/tu_map.py): two identical copy constructors of a layered
// attack class (three vtables stored in turn, each layer's fields copied), shaped like fn_71003e14c0
// (src/game/CBigFistAttack/fn_71003e14c0.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "reflected/CScorpiusSpikeBallPrickAttack.h"
#include "types.h"

extern void* g_unk_7101a60490[];
extern void* g_unk_7101a60a90[];

static inline void CopyLayers_sbp(char* self, const char* other) {
    auto* to = reinterpret_cast<CScorpiusSpikeBallPrickAttack*>(self);
    auto* from = reinterpret_cast<const CScorpiusSpikeBallPrickAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&to->owner, &from->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a60490[2];
    to->scorpius_char_class = from->scorpius_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a60a90[2];
    __builtin_memcpy(&to->countdown, &from->countdown, 24);
}

void fn_710068bd4c(char* self, const char* other) { CopyLayers_sbp(self, other); }
void fn_710068bda8(char* self, const char* other) { CopyLayers_sbp(self, other); }
