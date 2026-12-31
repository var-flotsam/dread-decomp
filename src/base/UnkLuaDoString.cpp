// From unit 2668 of tools/tu_map.py (0x710109c64c-0x710109d670): the engine's script console next to
// the embedded Lua. fn_710109c880 runs a string as a chunk (a string that starts with a space is
// printed: it runs as "print(...)"), with an array pushed for the length of the run, and
// reports an error message through a callback; fn_710109c9e0 pops that array again. The start-up settings hand it to the engine
// (src/engine/HostArguments.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>
#include <string.h>

#include "../../lib/lua/lua.h"
#include "../../lib/lua/lauxlib.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkLuaArrayStack.h"
#include "game/UnkTU2668.h"
#include "types.h"

// The array as a new slot of the stack gets it: empty, with room for 400 elements.
static inline void InitArray(UnkLuaArray& array) {
    array.data = nullptr;
    array.count = 0;
    array.capacity = 0;
    array.step = 10;
    array.field_0x14 = true;
    array.flags = 6;
    array.allocator = GetDefaultAllocator();
    if (array.capacity < 400) {
        u64* p = static_cast<u64*>(array.allocator->Allocate(400 * sizeof(u64), 8, array.flags));
        if (array.data) {
            memcpy(p, array.data, (u64)array.count * sizeof(u64));
            array.allocator->Free(array.data);
        }
        array.data = p;
        array.capacity = 400;
    }
}

// The error report: the message, then two words (both 2 here).
typedef void (*UnkLuaReportFn)(const char* message, s32 a, s32 b);

// The unit's statics as one block: the function below reaches the array stack through its start.
struct UnkLuaStatics_7172a01d20 {
    u8 pad_0x0[0x880];
    UnkLuaArrayStack stack;  // 0x880
};
extern UnkLuaStatics_7172a01d20 g_unk_7172a01d20 __attribute__((visibility("hidden")));

// Runs `str`; on an error, pops the error object and reports its message if there is a callback.
void fn_710109c880(const char* str, UnkLuaReportFn report) {
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 6;
    u64* data = static_cast<u64*>(allocator->Allocate(0x190 * sizeof(u64), 8, flags));
    u32 top = g_unk_7172a025a0.count;
    UnkLuaArray& scratch = g_unk_7172a025a0.entries[top];
    scratch.data = data;
    scratch.count = 0;
    scratch.capacity = 0x190;
    scratch.step = 10;
    scratch.field_0x14 = true;
    scratch.flags = flags;
    scratch.allocator = allocator;
    g_unk_7172a025a0.count = top + 1;

    char buf[0x400];
    if (*str == ' ') {
        sprintf(buf, "print(%s)", str);
        str = buf;
    }
    // The state is read again for each call (each could replace it).
    if ((luaL_loadbuffer(g_unk_7172a01d18, str, strlen(str), str) != 0 ||
         lua_pcall(g_unk_7172a01d18, 0, LUA_MULTRET, 0) != 0) &&
        !lua_isnil(g_unk_7172a01d18, -1)) {
        const char* message = lua_tostring(g_unk_7172a01d18, -1);
        lua_pop(g_unk_7172a01d18, 1);
        if (report)
            report(message ? message : "(error object is not a string)", 2, 2);
    }
    fn_710109c9e0();
}

// Sets the number of arrays: new ones are made, those past the end are freed.
static inline void Resize(UnkLuaArrayStack& stack, u32 new_count) {
    if (stack.count < new_count) {
        for (u32 i = stack.count; i < new_count; ++i)
            InitArray(stack.entries[i]);
    } else {
        for (u64 i = new_count; i < stack.count; ++i)
            stack.entries[i].Free();
    }
    stack.count = new_count;
}

// Releases the values in the array the last run pushed, then shrinks the stack by one, freeing the
// array. The shrink is the stack's general resize, so a pop of an empty stack would build
// 0xffffffff new slots, as in the original.
void fn_710109c9e0() {
    UnkLuaArray& top = (g_unk_7172a01d20.stack.entries + g_unk_7172a01d20.stack.count)[-1];
    for (u64* it = top.data, *end = top.data + top.count; it != end; ++it)
        fn_71000a1c60(reinterpret_cast<base::reflection::UnkReflValue*>(*it));
    Resize(g_unk_7172a01d20.stack, g_unk_7172a01d20.stack.count - 1);
}

// lua_pcall with an array pushed for the call's reflected values and popped after it, as
// fn_710109c880 runs a string. The state is the caller's.
s32 fn_710109cef0(lua_State* L, s32 nargs, s32 nresults, s32 errfunc) {
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 6;
    u64* data = static_cast<u64*>(allocator->Allocate(0x190 * sizeof(u64), 8, flags));
    u32 top = g_unk_7172a025a0.count;
    UnkLuaArray& scratch = g_unk_7172a025a0.entries[top];
    scratch.data = data;
    scratch.count = 0;
    scratch.capacity = 0x190;
    scratch.step = 10;
    scratch.field_0x14 = true;
    scratch.flags = flags;
    scratch.allocator = allocator;
    g_unk_7172a025a0.count = top + 1;
    s32 result = lua_pcall(L, nargs, nresults, errfunc);
    fn_710109c9e0();
    return result;
}
