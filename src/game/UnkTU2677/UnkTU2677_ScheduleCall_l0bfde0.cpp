// Unit 2677: schedules a call of the Lua function in argument 2 after the time in argument 1, with the values from
// argument 4 on. The format string in argument 3 has one letter per value ('b', 'f', 'i' or 's'); the values go
// into a new property bag under the names "Param1", "Param2"...
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdio>
#include <cstring>

#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "base/UnkHashStream.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkObj_71011a50cc.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU2538.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU2737.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkGooplotRecords_ovb0123;  // another unit's name for the bag

void fn_7100595e28(UnkGooplotRecords_ovb0123* self, const u64* key, f32 value);
void fn_710109703c(PropertyBag* bag, const u64& key, s32 value);
void fn_71010971fc(PropertyBag* bag, const u64& key, bool value);
void* fn_710109e770(lua_State* L, int index);
u32 fn_71011a5ac0(UnkScheduler_b0253* self, u32 a, u32 b, f32 time, void* x, void* y, void* z);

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

// The scheduler of Lua calls, made at its first use.
static inline UnkScheduler_b0253* Scheduler() {
    if (!g_unk_71727bc260)
        g_unk_71727bc260 = new (AllocateObject(0x98, 0x3f)) UnkObj_71011a50cc();
    return reinterpret_cast<UnkScheduler_b0253*>(g_unk_71727bc260);
}

// Returns the scheduled call's number, or -1 when argument 2 holds no function.
s32 fn_71010bfde0(lua_State* L, bool a, bool b) {
    f32 time = luaL_checknumber(L, 1);
    void* function = fn_710109e770(L, 2);
    if (!function)
        return -1;
    const char* format = luaL_checkstring(L, 3);
    PropertyBag* params = new (AllocateObject(sizeof(PropertyBag), 6)) PropertyBag;
    s32 argument = 4;
    for (u32 i = 0; i < std::strlen(format); ++i) {
        char text[32];
        std::sprintf(text, "Param%d", i + 1);
        CStrId name(text, true);
        switch (format[i]) {
        case 's':
            WriteOnce(params, name, luaL_checkstring(L, argument++));
            break;
        case 'b':
            WriteOnce(params, name, fn_71010a4900(L, argument++) != 0);
            break;
        case 'f':
            WriteOnce(params, name, static_cast<f32>(luaL_checknumber(L, argument++)));
            break;
        case 'i':
            WriteOnce(params, name, static_cast<s32>(luaL_checkinteger(L, argument++)));
            break;
        }
    }
    UnkScheduler_b0253* scheduler = Scheduler();
    CRntString text(format);
    return fn_71011a5ac0(scheduler, a, b, time, function, &text, params);
}
