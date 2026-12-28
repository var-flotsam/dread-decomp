// Unit 2662: runs a script call that is due: pushes one Lua value for each letter of its parameter format ('b',
// 'f', 'i' or 's'), read from its parameters under the names "Param1", "Param2"..., and calls the function below
// them on the stack.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdio>

#include "../../../lib/lua/lua.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::global::CStrId;

using PropertyRecords = base::global::CRntVector<PropertyRecord>;

struct UnkTimed_b0253;

struct UnkScriptCondition_l073c30 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual bool vf_0x10();  // whether the function is there
};

struct UnkScriptCall_l073c30 {
    u8 pad_0x0[0x10];
    UnkScriptCondition_l073c30* function;  // 0x10
    CRntString format;                     // 0x18: a letter per parameter
    PropertyBag* params;                   // 0x48
};
static_assert(__builtin_offsetof(UnkScriptCall_l073c30, params) == 0x48, "UnkScriptCall_l073c30 layout");

static inline const char* Text(const CRntString& str) { return str.data ? str.data : g_empty_text; }

static inline RecordIter Find(PropertyRecords& records, const CStrId& name) {
    return FindKeyRecord(RecordIter{records.begin()}, RecordIter{records.end()}, name.data->Key());
}

template <class T>
static inline void Read(CRntFile* stream, const PropertyRecord& record, T* value) {
    CRntFile_Seek(stream, record.position, 0);
    fn_710007c70c(stream, value, sizeof(T));
}

// The readers. A value that is missing or of another type is left as it was.
static inline void Get(PropertyBag* params, const CStrId& name, bool* value) {
    RecordIter record = Find(params->records, name);
    if (record != RecordIter{params->records.end()} && (*record).kind == 'b')
        Read(&params->stream, *record, value);
}

static inline void Get(PropertyBag* params, const CStrId& name, s32* value) {
    RecordIter record = Find(params->records, name);
    if (record != RecordIter{params->records.end()} && (*record).kind == 'i')
        Read(&params->stream, *record, value);
}

// An integer is converted.
static inline void Get(PropertyBag* params, const CStrId& name, f32* value) {
    RecordIter record = Find(params->records, name);
    if (record != RecordIter{params->records.end()}) {
        switch ((*record).kind) {
        case 'f':
            Read(&params->stream, *record, value);
            break;
        case 'i': {
            s32 integer;
            Read(&params->stream, *record, &integer);
            *value = integer;
            break;
        }
        }
    }
}

// The text in place, or null.
static inline const char* GetText(PropertyBag* params, const CStrId& name) {
    RecordIter record = Find(params->records, name);
    if (record != RecordIter{params->records.end()} && (*record).kind == 's')
        return reinterpret_cast<const char*>(params->stream.data + (*record).position);
    return nullptr;
}

// Faithful: a missing parameter is passed as whatever its unset local holds, except a string.
void fn_7101073c30(UnkTimed_b0253* object) {
    UnkScriptCall_l073c30* self = reinterpret_cast<UnkScriptCall_l073c30*>(object);
    if (self->function && self->function->vf_0x10()) {
        for (u64 i = 0; i < self->format.length; ++i) {
            char text[0x20];
            std::sprintf(text, "Param%d", static_cast<s32>(i + 1));
            CStrId name(text, true);
            switch (Text(self->format)[i]) {
            case 'b': {
                bool value;
                Get(self->params, name, &value);
                lua_pushboolean(g_unk_7172a01d18, value);
                break;
            }
            case 'f': {
                f32 value;
                Get(self->params, name, &value);
                lua_pushnumber(g_unk_7172a01d18, value);
                break;
            }
            case 'i': {
                s32 value;
                Get(self->params, name, &value);
                lua_pushinteger(g_unk_7172a01d18, value);
                break;
            }
            case 's': {
                const char* value = GetText(self->params, name);
                lua_pushstring(g_unk_7172a01d18, value);
                break;
            }
            }
        }
        char error[0x100];
        fn_71010c0d80(g_unk_7172a01d18, self->format.length, error, sizeof(error), nullptr, nullptr);
    }
}
