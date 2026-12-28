// CFXPool::CDefinition's unit (tools/tu_map.py, unit 2654): the moving "set element at key" of a
// reflected map of {file-path id, word} records (slot 0x148): the record is found or added out of line
// (fn_710104ff64), its id (from the file-path pool, g_file_path_pool) released as a destructor would (decrement and test in two steps, the empty
// id of a reloaded pool left) and replaced by the other's (left empty), then the word is copied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using namespace base::global;

char* fn_710104ff64(void*, u32);  // as src/clones/ declares it

struct UnkFXPoolRecord_b42a3 {
    StringPoolEntry* id;
    u64 value;
};

void fn_710104f7a4(void* self, const u32* key, UnkFXPoolRecord_b42a3* other) {
    auto* e = reinterpret_cast<UnkFXPoolRecord_b42a3*>(fn_710104ff64(self, *key));
    if (StringPool* pool = g_file_path_pool) {
        if (e->id && e->id != &pool->empty) {
            --e->id->ref_count;
            if (e->id->ref_count == 0) {
                StringPool_Release(pool, e->id);
                pool = g_file_path_pool;
            }
        }
        e->id = &pool->empty;
    }
    e->id = other->id;
    other->id = &g_file_path_pool->empty;
    e->value = other->value;
}
