// The begin iterator of the string-id hash maps of fn_7100f79248 (five copies over five value types): a temporary
// iterator starts at the map's first node and is advanced (fn_7100f5aff0 and its copy), the
// result starts at the node it reached and is advanced in turn, and the temporary's cached
// entry (kind 1: a key and a value) is destroyed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "base/reflection.h"
#include "game/UnkMapHead.h"
#include "game/UnkTU2604.h"
#include "game/UnkTU2640.h"
#include "game/UnkTU2647.h"
#include "game/sound/UnkMusicMapValue.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

template <u32 ValueSize, void (*Destroy)(void*)>
struct UnkMapIter {
    void* node;
    union {
        struct {
            UnkStrIdTwoStep key;
            u8 value[ValueSize];  // destroyed by Destroy
        } entry;  // kind 1
    };
    u32 kind;

    void Advance();

    inline ~UnkMapIter() {
        switch (kind) {
        case 1:
            Destroy(entry.value);
            entry.key.~UnkStrIdTwoStep();
            kind = 0;
            break;
        case 2:
            kind = 0;
            break;
        }
    }
};

template <u32 ValueSize, void (*Destroy)(void*)>
inline void Begin(const UnkMapHead* map, UnkMapIter<ValueSize, Destroy>* out) {
    UnkMapIter<ValueSize, Destroy> it;
    it.node = map->head;
    it.kind = 0;
    it.Advance();
    out->node = it.node;
    out->Advance();
}

void fn_7100f79844(const UnkMapHead* map, UnkMapIter<0x3a8, fn_7100d8f9e4>* out) {
    Begin(map, out);
}

void fn_7101042728(const UnkMapHead* map, UnkMapIter<0x5d0, fn_7101036e34>* out) {
    Begin(map, out);
}

void fn_7100f8760c(const UnkMapHead* map, UnkMapIter<0x68, DestroyMusicMapValue>* out) {
    Begin(map, out);
}

void fn_7100f97270(const UnkMapHead* map, UnkMapIter<0x78, fn_7100f8da4c>* out) {
    Begin(map, out);
}

void fn_7101005c20(const UnkMapHead* map, UnkMapIter<0x50, fn_7100fee034>* out) {
    Begin(map, out);
}
