// Unit 2666 Lua binding: looks up the entity named by the first argument and hands the property bag of the
// second, with the file path the bag holds, to the game manager's receiver.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../../src/game_s7/PropertyBagS7.h"
#include "../../../src/game_s7/UnkIter.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCameraComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;


struct UnkIdHash_l087650 {
    u8 pad_0x0[0x30];
    u64 hash;
};

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l087650(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    u64 key = reinterpret_cast<UnkIdHash_l087650*>(id.data)->hash;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

// The entity the game manager knows by the name `id`.
inline UnkWeakTarget* FindByName_l087650(UnkGameManager* manager, const CStrId& id) {
    u32 k = g_unk_71727bebb8;
    u64 key = reinterpret_cast<UnkIdHash_l087650*>(id.data)->hash;
    alignas(8) u32 flags = k;
    return fn_7100debbc8(manager, &key, &flags);
}

// EXPERIMENT: the receiver's two trailing pairs passed by value as a type with its own copy constructor
// (in memory, with no lifetime markers on the caller's temporaries).
struct UnkBagPairArg_l087650 {
    UnkBagPair pair;
    UnkBagPairArg_l087650() = default;
    UnkBagPairArg_l087650(const UnkBagPairArg_l087650& other) : pair(other.pair) {}
};

inline void Send_l087650(CCameraComponent* receiver, PropertyBag* bag, void* target, void* info,
                         UnkBagPairArg_l087650 a, UnkBagPairArg_l087650 b) {
    fn_71010e560c(receiver, bag, target, info, a.pair, b.pair);
}

s32 fn_7101087650(lua_State* L) {
    CCameraComponent* receiver = fn_7100defcec(g_unk_7101d47310);
    if (!receiver)
        return 0;

    const char* name;
    PropertyBag bag;
    if (fn_71010c0270(L, "st", &name, &bag)) {
        UnkWeakTarget* target = FindByName_l087650(g_unk_7101d47310, CStrId(name, true));
        if (target) {
            const CStrId& path_id = GameManagerIdTable().field_0x7d0;
            PropertyRecord* it = FindRecord_l087650(bag, path_id);
            const char* text = nullptr;
            if (it != &bag.records.data[bag.records.count] && it->kind == 's')
                text = reinterpret_cast<const char*>(bag.stream.data + it->position);
            CFilePathStrId path(text, true);
            Send_l087650(receiver, &bag, target, &path, UnkBagPairArg_l087650(), UnkBagPairArg_l087650());
        }
    }
    return 0;
}
