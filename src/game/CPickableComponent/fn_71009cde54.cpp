// CPickableComponent unit (tools/tu_map.py): calls the script function `name` with the arguments `fmt` describes and
// tells whether the call succeeded. The name's spaces are left out first. A name that is no script function is
// remembered by its hash, and later calls with it do nothing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdarg.h>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "types.h"

using UnkString128_9cde54 = UnkBufferString<0x80, g_unk_7101a1b750>;

static inline const char* TextOf(const UnkString128_9cde54& str) {
    const char* text = str.Str()->data;
    return text ? text : "";
}

// A name's hash, copied one element at a time when the array grows.
struct UnkNameHash_9cde54 {
    u64 value;

    UnkNameHash_9cde54(u64 value) : value(value) {}
    UnkNameHash_9cde54(const UnkNameHash_9cde54& other) : value(other.value) {}
};

struct UnkScriptRunner {
    u8 pad_0x0[0x40];
    base::global::CRntVector<UnkNameHash_9cde54> field_0x40;

    bool IsRemembered(u64 hash) const {
        for (u32 i = 0; i < field_0x40.count; ++i)
            if (field_0x40.data[i].value == hash)
                return true;
        return false;
    }
};

bool fn_71009cde54(UnkScriptRunner* self, const char* name, const char* fmt, ...) {
    char buf[0x200];
    if (!name)
        return false;
    UnkString128_9cde54 str(name);
    s32 n = 0;
    const char* p = str.Str()->data;
    for (u64 left = str.Str()->length; left != 0; --left, ++p) {
        char c = *p;
        if (c != ' ')
            buf[n++] = c;
    }
    buf[n] = 0;
    {
        UnkString128_9cde54 stripped(buf);
        CRntString_Assign(str.Str(), stripped.Str());
    }
    u64 hash = str.Str()->key;
    bool result = false;
    if (!self->IsRemembered(hash)) {
        if (fn_71010c0bb0(g_unk_7172a01d18, TextOf(str)) != 0) {
            va_list args;
            va_start(args, fmt);
            s32 r = fn_71010bf400(g_unk_7172a01d18, fmt, args);
            result = fn_71010c0d80(g_unk_7172a01d18, r, buf, 0x100, nullptr, nullptr) == 1;
            va_end(args);
        } else {
            self->field_0x40.PushBackCopy(hash);
        }
    }
    return result;
}
