// CActor's unit (tools/tu_map.py unit 341): Begin and End (slots 0x160 and 0x168) of a reflected
// map from string ids to arrays of 0x40-byte polymorphic elements. The iterator walks the map's
// nodes (the first at +0x40 of the map, null past the end); its constructor and assignment
// re-point its cached (key, value) through fn_710023c550, kept out of line.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/UnkDestructors.h"
#include "base/UnkOwnedVector.h"
#include "game/UnkMapElem40.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkActorArrayMapNode_b49a1;

struct UnkActorArrayMap_b49a1 {
    u8 unk_0x0[0x40];
    UnkActorArrayMapNode_b49a1* first;
};

struct UnkActorArrayMapIter_b49a1;

struct UnkActorArrayMapIter_b49a1 {
    UnkActorArrayMapNode_b49a1* node;
    base::UnkIterValue<UnkOwnedVector<UnkMapElem40>, base::UnkStrIdMember> current;

    explicit UnkActorArrayMapIter_b49a1(UnkActorArrayMapNode_b49a1* node) : node(node) { fn_710023c550(this); }
    UnkActorArrayMapIter_b49a1& operator=(const UnkActorArrayMapIter_b49a1& other) {
        node = other.node;
        fn_710023c550(this);
        return *this;
    }
};

void fn_71002488f4(const UnkActorArrayMap_b49a1* map, UnkActorArrayMapIter_b49a1* out) {
    *out = UnkActorArrayMapIter_b49a1(map->first);
}

void fn_7100248a18(const UnkActorArrayMap_b49a1* map, UnkActorArrayMapIter_b49a1* out) {
    *out = UnkActorArrayMapIter_b49a1(nullptr);
}
