// Unit 257 of tools/tu_map.py (no class hint): creates the object this one holds (+0x78) in its pool
// (g_unk_716e34c2e0): a 0x1c0-byte object, constructed with fn_710019c6c0 (src/game_s1/UnkUnit224/
// UnkUnit224_Ctor_A1_b69.cpp) and added to the pool's chained hash set of pointers like
// src/base/UnkUnit204/UnkPooledCreate_b54.cpp does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntDictionary.h"
#include "game/UnkPool252.h"
#include "game/UnkTU204.h"
#include "game/UnkTextNode257.h"
#include "types.h"

struct UnkObject224_b69a1;
void fn_710019c6c0(UnkObject224_b69a1* self);

struct UnkHolder_b0202;

void fn_71001c3d80(UnkHolder_b0202* self) {
    UnkPool252* pool = static_cast<UnkPool252*>(g_unk_716e34c2e0);
    void* obj = AllocateObject(0x1c0, 0x3b);
    fn_710019c6c0(static_cast<UnkObject224_b69a1*>(obj));
    if (obj)
        pool->objects.InsertChecked(reinterpret_cast<u64>(obj), reinterpret_cast<u64>(obj));
    reinterpret_cast<UnkTextNode257*>(self)->layer = static_cast<UnkBlendLayer224*>(obj);
}
