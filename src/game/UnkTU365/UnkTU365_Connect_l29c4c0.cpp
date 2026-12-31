// Unit 365 (navmesh::CNavMeshGenerator): connects two areas both ways: each records the other with
// the key (id and kind) it is reached through, adding the key to an existing link or a new link.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdKindKey.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CRntVector;

struct UnkNavLink_l29c4c0;

struct UnkNavArea_l29c4c0 {
    u32 field_0x0;
    CRntVector<u16> cells;                 // 0x8
    CRntVector<UnkNavLink_l29c4c0> links;  // 0x30
    u8 pad_0x58[0x8];
};
static_assert(sizeof(UnkNavArea_l29c4c0) == 0x60, "UnkNavArea_l29c4c0 layout");

// Another area and the keys this one reaches it through.
struct UnkNavLink_l29c4c0 {
    UnkNavArea_l29c4c0* other;
    CRntVector<UnkIdKindKey> keys{15};

    explicit UnkNavLink_l29c4c0(UnkNavArea_l29c4c0* other) : other(other) {}
    ~UnkNavLink_l29c4c0() { keys.Free(); }
};
static_assert(sizeof(UnkNavLink_l29c4c0) == 0x30, "layout");

// Appends a copy of `link` (its keys copied).
void fn_710029cba8(CRntVector<UnkNavLink_l29c4c0>* self, const UnkNavLink_l29c4c0* link);

// The link to the same area as `probe`, or the end of the links.
inline UnkNavLink_l29c4c0* FindLink_l29c4c0(CRntVector<UnkNavLink_l29c4c0>& links, const UnkNavLink_l29c4c0& probe) {
    for (u32 i = 0; i < links.count; ++i)
        if (links.data[i].other == probe.other)
            return &links.data[i];
    return &links.data[links.count];
}

// The equal key, or the end of the keys.
inline UnkIdKindKey* FindKey_l29c4c0(CRntVector<UnkIdKindKey>& keys, const UnkIdKindKey& key) {
    for (u32 i = 0; i < keys.count; ++i)
        if (keys.data[i].id == key.id && keys.data[i].kind == key.kind)
            return &keys.data[i];
    return &keys.data[keys.count];
}

// Adds the key at the end, growing the array like the engine's append (it hangs when there is no step).
inline void AddKey_l29c4c0(CRntVector<UnkIdKindKey>& keys, const UnkIdKindKey& key) {
    u32 count = keys.count;
    u32 capacity = keys.capacity;
    if (capacity <= count && keys.step != 0)
        capacity = keys.GrownCapacity(count);
    if (static_cast<s32>(count) >= static_cast<s32>(capacity))
        for (;;) {
        }
    keys.Reserve(capacity);
    new (&keys.data[keys.count]) UnkIdKindKey(key);
    ++keys.count;
}

void fn_710029c4c0(UnkNoArg, UnkNavArea_l29c4c0* a, u16 a_id, u8 a_kind, UnkNavArea_l29c4c0* b, u16 b_id,
                   u8 b_kind) {
    if (a == b)
        return;
    UnkNavLink_l29c4c0* to_b = FindLink_l29c4c0(a->links, UnkNavLink_l29c4c0(b));
    if (to_b != a->links.end()) {
        if (FindKey_l29c4c0(to_b->keys, UnkIdKindKey(a_id, a_kind)) == to_b->keys.end())
            AddKey_l29c4c0(to_b->keys, UnkIdKindKey(a_id, a_kind));
    } else {
        UnkNavLink_l29c4c0 added(b);
        AddKey_l29c4c0(added.keys, UnkIdKindKey(a_id, a_kind));
        fn_710029cba8(&a->links, &added);
    }
    UnkNavLink_l29c4c0* to_a = FindLink_l29c4c0(b->links, UnkNavLink_l29c4c0(a));
    if (to_a != b->links.end()) {
        if (FindKey_l29c4c0(to_a->keys, UnkIdKindKey(b_id, b_kind)) == to_a->keys.end())
            AddKey_l29c4c0(to_a->keys, UnkIdKindKey(b_id, b_kind));
    } else {
        UnkNavLink_l29c4c0 added(a);
        AddKey_l29c4c0(added.keys, UnkIdKindKey(b_id, b_kind));
        fn_710029cba8(&b->links, &added);
    }
}
