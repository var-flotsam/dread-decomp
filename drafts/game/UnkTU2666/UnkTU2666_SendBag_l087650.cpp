// Unit 2666 (lua_bind): a script binding that looks up the entity named by its first argument and hands
// the property bag of its second, with the file path the bag holds, to the game manager's receiver.
// Names and layouts are placeholders.
#include <algorithm>

#include "../../../lib/lua/lua.h"
#include "../../../src/game_s7/PropertyBagS7.h"
#include "../../../src/game_s7/UnkIter.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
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

struct UnkReceiver;
void fn_71010e560c(UnkReceiver* receiver, PropertyBag* bag, void* target, void* info, const UnkBagPair& a,
                   const UnkBagPair& b);

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l087650(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    u64 key = reinterpret_cast<UnkIdHash_l087650*>(id.data)->hash;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

s32 fn_7101087650(lua_State* L) {
    UnkReceiver* receiver = static_cast<UnkReceiver*>(fn_7100defcec(g_unk_7101d47310));
    if (!receiver)
        return 0;
    const char* name;
    PropertyBag bag;
    if (fn_71010c0270(L, "st", &name, &bag)) {
        alignas(8) u32 kind;
        UnkWeakTarget* target;
        {
            UnkGameManager* manager = g_unk_7101d47310;
            u64 key;
            CStrId id(name, true);
            u32 k = g_unk_71727bebb8;
            key = reinterpret_cast<UnkIdHash_l087650*>(id.data)->hash;
            kind = k;
            target = fn_7100debbc8(manager, &key, &kind);
        }
        if (target) {
            const CStrId& path_id = base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0xfa];
            PropertyRecord* it = FindRecord_l087650(bag, path_id);
            const char* text = nullptr;
            if (it != &bag.records.data[bag.records.count] && it->kind == 's')
                text = reinterpret_cast<const char*>(bag.stream.data) + it->position;
            CFilePathStrId path(text, true);
            fn_71010e560c(receiver, &bag, target, &path, UnkBagPair(), UnkBagPair());
        }
    }
    return 0;
}
