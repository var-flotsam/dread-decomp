// CGameManager's unit (tools/tu_map.py unit 2553): what the game manager does once its fade is over: it calls the
// Lua function asked for (fn_7100df6be8 keeps its name, its parameter format and the parameters) with one argument
// for each letter of the format, then the callback asked for.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdio>
#include <memory>

#include "../../../lib/lua/lua.h"
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::global::CStrId;

using UnkScriptText_ldf6688 = UnkBufferString<0x80, g_unk_7101a1b750>;
using PropertyRecords = base::global::CRntVector<PropertyRecord>;

struct UnkGameManagerFade;

// A function to call once with its context.
struct UnkCallback_ldf6688 {
    void* context;
    void (*fn)(void* context);

    void CallOnce() {
        if (fn) {
            UnkCallback_ldf6688 taken = *this;
            *this = UnkCallback_ldf6688{};
            taken.fn(taken.context);
        }
    }
};

// The game manager's part for the end of a fade.
struct UnkFadeEnd_ldf6688 {
    u8 pad_0x0[0x6ac];
    u32 field_0x6ac;
    u8 pad_0x6b0[0x8];
    CRntString function_name;             // 0x6b8
    CRntString format;                    // 0x6e8: a letter per parameter: 'b', 'f', 'i' or 's'
    std::unique_ptr<PropertyBag> params;  // 0x718: under the names "Param1", "Param2"...
    UnkCallback_ldf6688 on_end;           // 0x720
};
static_assert(__builtin_offsetof(UnkFadeEnd_ldf6688, function_name) == 0x6b8, "UnkFadeEnd_ldf6688 layout");
static_assert(__builtin_offsetof(UnkFadeEnd_ldf6688, on_end) == 0x720, "UnkFadeEnd_ldf6688 layout");

static inline const char* Text(const CRntString& str) { return str.data ? str.data : g_empty_text; }
static inline bool IsEmpty(const CRntString& str) { return !str.data || !*str.data; }

static inline RecordIter Find(PropertyRecords& records, const CStrId& name) {
    return FindKeyRecord(RecordIter{records.begin()}, RecordIter{records.end()}, name.data->Key());
}

template <class T>
static inline void Read(CRntFile* stream, const PropertyRecord& record, T* value) {
    CRntFile_Seek(stream, record.position, 0);
    fn_710007c70c(stream, value, sizeof(T));
}

// The readers. A value that is missing or of another type is left as it was.
static inline void Get(PropertyRecords& records, CRntFile* stream, const CStrId& name, bool* value) {
    RecordIter record = Find(records, name);
    if (record != RecordIter{records.end()} && (*record).kind == 'b')
        Read(stream, *record, value);
}

static inline void Get(PropertyRecords& records, CRntFile* stream, const CStrId& name, s32* value) {
    RecordIter record = Find(records, name);
    if (record != RecordIter{records.end()} && (*record).kind == 'i')
        Read(stream, *record, value);
}

// An integer is converted.
static inline void Get(PropertyRecords& records, CRntFile* stream, const CStrId& name, f32* value) {
    RecordIter record = Find(records, name);
    if (record != RecordIter{records.end()}) {
        switch ((*record).kind) {
        case 'f':
            Read(stream, *record, value);
            break;
        case 'i': {
            s32 integer;
            Read(stream, *record, &integer);
            *value = integer;
            break;
        }
        }
    }
}

static inline void Get(PropertyRecords& records, CRntFile* stream, const CStrId& name, UnkScriptText_ldf6688* value) {
    RecordIter record = Find(records, name);
    if (record != RecordIter{records.end()} && (*record).kind == 's') {
        char text[0x100];
        CRntFile_Seek(stream, (*record).position, 0);
        fn_710007ca94(stream, text);
        CRntString_AssignCString(value->Str(), text);
    }
}

// Calls the function on the Lua stack with the `count` arguments above it.
static inline void Call(s32 count) {
    char error[0x100];
    fn_71010c0d80(g_unk_7172a01d18, count, error, sizeof(error), nullptr, nullptr);
}

// Faithful: a missing parameter is passed as whatever its unset local holds, except a string.
void fn_7100df6688(UnkGameManagerFade* manager) {
    UnkFadeEnd_ldf6688* self = reinterpret_cast<UnkFadeEnd_ldf6688*>(manager);
    self->field_0x6ac = 0;
    if (!IsEmpty(self->function_name)) {
        CRntString function_name(self->function_name);
        CRntString_AssignCString(&self->function_name, g_empty_text);
        CRntString format(self->format);
        CRntString_AssignCString(&self->format, g_empty_text);
        std::unique_ptr<PropertyBag> taken(self->params.release());

        if (!IsEmpty(format) && taken) {
            std::unique_ptr<PropertyBag> params(std::move(taken));
            if (fn_71010c0bb0(g_unk_7172a01d18, function_name.data)) {
                PropertyRecords& records = params->records;
                CRntFile* stream = &params->stream;
                for (u64 i = 0; i < format.length; ++i) {
                    char text[0x20];
                    std::sprintf(text, "Param%d", static_cast<s32>(i + 1));
                    CStrId name(text, true);
                    switch (Text(format)[i]) {
                    case 'b': {
                        bool value;
                        Get(records, stream, name, &value);
                        lua_pushboolean(g_unk_7172a01d18, value);
                        break;
                    }
                    case 'f': {
                        f32 value;
                        Get(records, stream, name, &value);
                        lua_pushnumber(g_unk_7172a01d18, value);
                        break;
                    }
                    case 'i': {
                        s32 value;
                        Get(records, stream, name, &value);
                        lua_pushinteger(g_unk_7172a01d18, value);
                        break;
                    }
                    case 's': {
                        UnkScriptText_ldf6688 value;
                        Get(records, stream, name, &value);
                        lua_pushstring(g_unk_7172a01d18, Text(*value.Str()));
                        break;
                    }
                    }
                }
                Call(format.length);
            }
        } else {
            fn_7100000790(function_name.data, g_empty_text, 0);
        }
    }
    self->on_end.CallOnce();
}
