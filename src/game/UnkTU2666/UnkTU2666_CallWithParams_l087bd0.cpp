// Unit 2666 (Lua bindings): calls the game manager's fn_7100df6be8 with the name in argument 1, the format
// string in argument 2 ('b', 'f', 'i' and 's' letters) and a new property bag holding the arguments from the
// third on, one per letter, under the names "Param1", "Param2"...
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdio>
#include <cstring>

#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "base/UnkHashStream.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

struct UnkGooplotRecords_ovb0123;  // another unit's name for the bag

void fn_7100595e28(UnkGooplotRecords_ovb0123* self, const u64* key, f32 value);
void fn_710109703c(PropertyBag* bag, const u64& key, s32 value);
void fn_71010971fc(PropertyBag* bag, const u64& key, bool value);
void fn_7100df6be8(UnkGameManager* manager, const char* name, const char* format, PropertyBag* params);

// Each writes a value into the bag under a name that has no record yet.
static inline void WriteOnce(PropertyBag* bag, const CStrId& name, bool value) {
    fn_71010971fc(bag, name.data->Key(), value);
}

static inline void WriteOnce(PropertyBag* bag, const CStrId& name, f32 value) {
    u64 key = name.data->Key();
    fn_7100595e28(reinterpret_cast<UnkGooplotRecords_ovb0123*>(bag), &key, value);
}

static inline void WriteOnce(PropertyBag* bag, const CStrId& name, s32 value) {
    fn_710109703c(bag, name.data->Key(), value);
}

static inline void WriteOnce(PropertyBag* bag, const CStrId& name, const char* value) {
    RecordIter end{bag->records.end()};
    if (FindKeyRecord(RecordIter{bag->records.begin()}, end, name.data->Key()) == end) {
        u64 position = fn_710007c1a4(&bag->stream);
        CRntFile_WriteFormat(&bag->stream, "s", value);
        bag->records.PushBackCopy(PropertyRecord(position, name.data->Key(), 's'));
    }
}

s32 fn_7101087bd0(lua_State* L) {
    const char* function_name = luaL_checkstring(L, 1);
    const char* format = luaL_checkstring(L, 2);
    PropertyBag* params = new (AllocateObject(sizeof(PropertyBag), 6)) PropertyBag;
    s32 argument = 3;
    for (u32 i = 0; i < std::strlen(format); ++i) {
        char text[32];
        std::sprintf(text, "Param%d", i + 1);
        CStrId name(text, true);
        switch (format[i]) {
        case 'b':
            WriteOnce(params, name, fn_71010a4900(L, argument++) != 0);
            break;
        case 'f':
            WriteOnce(params, name, static_cast<f32>(luaL_checknumber(L, argument++)));
            break;
        case 'i':
            WriteOnce(params, name, static_cast<s32>(luaL_checkinteger(L, argument++)));
            break;
        case 's':
            WriteOnce(params, name, luaL_checkstring(L, argument++));
            break;
        }
    }
    fn_7100df6be8(g_unk_7101d47310, function_name, format, params);
    return 0;
}
