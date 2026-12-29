// CArenaManager::CTunableArenaManager's unit (tools/tu_map.py): frees the vector at 0x8 of 0x80-byte
// entries with an out-of-line destructor (a copy of fn_7100ad1f48 in src/clones/, with its own destructor).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkClone.h"
#include "base/global/CRntVector.h"
#include "types.h"

void CArenaManager_DestroyArenaEntry(char*);

struct UnkArenaEntry_b44a3;
template <>
struct UnkCloneDtorTraits<UnkArenaEntry_b44a3> {
    static void destroy(char* p) { CArenaManager_DestroyArenaEntry(p); }
};

using UnkArenaEntries_b44a3 = base::global::CRntVector<UnkCloneDtorElem<UnkArenaEntry_b44a3, 0x80>>;

struct UnkArenaManager_b44a3 {
    u8 pad_0x0[8];
    UnkArenaEntries_b44a3 field_0x8;
};

void fn_7100e1480c(char* self) {
    reinterpret_cast<UnkArenaManager_b44a3*>(self)->field_0x8.Free();
}
