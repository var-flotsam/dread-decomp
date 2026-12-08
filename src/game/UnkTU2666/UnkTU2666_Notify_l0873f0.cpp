// Unit 2666 Lua binding: reads a table ("t"), takes the string it holds under one reflected id as a file
// path and hands the table with that path to the game manager's receiver. Names and layouts are
// placeholders.
#include <algorithm>

#include "../../game_s7/PropertyBagS7.h"
#include "../../game_s7/UnkIter.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkReceiver;
void fn_71010e560c(UnkReceiver* receiver, PropertyBag* bag, void* target, void* info, const UnkBagPair& a,
                   const UnkBagPair& b);

struct UnkIdHash_l0873f0 {
    u8 pad_0x0[0x30];
    u64 hash;
};

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l0873f0(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    u64 key = reinterpret_cast<UnkIdHash_l0873f0*>(id.data)->hash;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

s32 fn_71010873f0(lua_State* L) {
    UnkReceiver* receiver = static_cast<UnkReceiver*>(fn_7100defcec(g_unk_7101d47310));
    if (!receiver)
        return 0;

    PropertyBag bag;
    if (fn_71010c0270(L, "t", &bag)) {
        const CStrId& name = base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0xfa];
        PropertyRecord* it = FindRecord_l0873f0(bag, name);
        const char* path = nullptr;
        if (it != &bag.records.data[bag.records.count] && it->kind == 's')
            path = reinterpret_cast<const char*>(bag.stream.data + it->position);
        CFilePathStrId id(path, true);
        fn_71010e560c(receiver, &bag, nullptr, &id, UnkBagPair(), UnkBagPair());
    }
    return 0;
}
