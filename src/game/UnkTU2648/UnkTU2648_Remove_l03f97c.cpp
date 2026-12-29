// Unit 2648: looks up the entry of a string-id map for a resource key (as fn_710103edc0 turns it into an
// id); unless the entry is locked, notifies it and erases it. Returns whether there was one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/UnkTU2648.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdMap_l03f804;
struct UnkIdNode_l03f804;

// The value a node holds.
struct UnkEntry_l03f97c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();

    u8 unk_0x8[0x4c];
    u32 locked;  // 0x54
    u8 unk_0x58[0x578];
};
static_assert(__builtin_offsetof(UnkEntry_l03f97c, locked) == 0x54, "locked");

using UnkMap_l03f97c = base::global::CRntDictionary<CStrId, UnkEntry_l03f97c>;
static_assert(__builtin_offsetof(UnkMap_l03f97c::TNode, bucket_next) == 0x5e8, "chain");

struct UnkIdMap_l03f97c;

bool fn_710103f97c(UnkIdMap_l03f97c* map, const UnkResKey& key) {
    const auto* self = reinterpret_cast<const UnkMap_l03f97c*>(map);
    CStrId id = fn_710103edc0(key);
    if (!self->FindNode(id))
        return false;
    UnkEntry_l03f97c* entry = &self->FindNode(id)->value;
    if (!entry->locked) {
        entry->vf_0x28();
        fn_710103f804(reinterpret_cast<UnkIdMap_l03f804*>(map), &id);
    }
    return true;
}
