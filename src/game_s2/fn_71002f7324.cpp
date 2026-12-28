// Looks up an entry of a hash table of reference-counted objects, keyed by the object at +0x8 of `key`
// (its hash is the xor of two words at +0x30), and returns a counted reference to it. A missing entry is
// created through the table's vtable slot at +0x48.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCache.h"
#include "base/core/CAsset.h"
#include "game/UnkRefCounted_2f7324.h"
#include "game/UnkTU426.h"
#include "game/UnkTable.h"
#include "game_s2/UnkKey.h"
#include "game_s2/UnkKeyBody.h"
#include "types.h"

struct UnkRef_71002f7324 {
    UnkRefCounted_2f7324* field_0x0;
    ~UnkRef_71002f7324() {}
};

struct UnkNode_71002f7324 {
    UnkKeyBody* field_0x0;
    UnkRefCounted_2f7324* field_0x8;
    UnkNode_71002f7324* field_0x10;
};


UnkRef_71002f7324 fn_71002f7324(UnkTable* self, UnkKey* key, u32 a, void* b) {
    UnkRefCounted_2f7324* found;
    if (self->field_0x10) {
        u32 h = key->field_0x8->field_0x30 ^ key->field_0x8->field_0x34;
        u32 index = h % self->field_0x14;
        if (index < self->field_0x10) {
            UnkNode_71002f7324* node = *fn_71002f7a2c(self->field_0x8, index);
            while (node) {
                if (node->field_0x0 == key->field_0x8) {
                    found = node->field_0x8;
                    base::UnkLoadRequest visitor = {g_unk_7101a19610 + 0x10, 0, a, b};
                    fn_7100017390(found, &visitor);
                    goto have;
                }
                node = node->field_0x10;
            }
        }
    }
    found = self->vf_0x48(key, a, b);
have:
    UnkRef_71002f7324 result = {nullptr};
    if (found) {
        ++found->field_0x54;
        result.field_0x0 = found;
    }
    return result;
}
