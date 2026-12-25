// CAreaFXComponent's unit: builds a pair of results from one 16-byte record (copied field by field into
// each by-value argument) and two different third arguments (fn_71007fdc30).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAreaFXComponent.h"
#include "game/UnkAreaFXResult_A5_b66.h"
#include "types.h"

struct UnkAreaFXResultPair_A5_b66 {
    UnkAreaFXResult_A5_b66 first;
    UnkAreaFXResult_A5_b66 second;
};

UnkAreaFXResultPair_A5_b66 fn_71007fdff0(const UnkAreaFXRecord_A5_b66* self, void* a, void* b, void* c) {
    return {fn_71007fdc30(*self, a, b), fn_71007fdc30(*self, a, c)};
}
