// Unit 347: move-assignment of a named map of bound objects: takes the other's name and settings,
// rebinds each object to this map (re-inserting it by its key), then empties the other map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkBoundMap_b260.h"
#include "game/UnkBoundObject_b260.h"
#include "game/UnkGameManager.h"
#include "game/UnkIdMap_b260.h"
#include "types.h"

using base::global::CStrId;

struct UnkBoundObject_b260;

using UnkIdNode_b260 = UnkIdMap_b260::TNode;

static_assert(__builtin_offsetof(UnkBoundMap_b260, map.first) == 0x50, "layout");


UnkBoundMap_b260* fn_71002632a8(UnkBoundMap_b260* self, UnkBoundMap_b260* other) {
    self->name.ReleaseAndTake(other->name);
    self->map.field_0x48 = other->map.field_0x48;
    for (UnkIdNode_b260* node = other->map.first; node; node = node->next) {
        UnkBoundObject_b260* object = node->value;
        if (object->owner == other)
            object->owner = nullptr;
        object->owner = self;
        self->map.Insert(object->key, object);
    }
    other->map.Clear();
    return self;
}
