// CGameManager's unit (tools/tu_map.py unit 2553): writes the value a property bag holds under a key into a
// string, as text, whatever the value's type.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cstdio>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "game/PropertyBag.h"
#include "game/UnkBlob_u71.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::CVector4D;

using UnkPropertyText_le03f50 = UnkBufferString<0x80, g_unk_7101a1b750>;

struct UnkInlineString_e01680;

void fn_71000947d4(UnkBlob_u71* self);

// A custom-data block, empty at first, released when it goes out of scope.
struct UnkCustomData_le03f50 {
    UnkBlob_u71 blob;

    UnkCustomData_le03f50() { fn_71000947d4(&blob); }
    ~UnkCustomData_le03f50() {
        if (blob.owns && blob.data) {
            fn_7100083c30(blob.data);
            blob.data = nullptr;
        }
    }
};

static inline const char* Text(const CRntString& str) { return str.data ? str.data : g_empty_text; }

// A record as the searches for the key itself and for the numbers see it (the same layout as PropertyRecord).
struct UnkKeyedRecord_le03f50 {
    u64 position;
    u64 key;
    u32 kind;  // a letter for the value's type
};
using KeyedIter = UnkIter<UnkKeyedRecord_le03f50>;

static inline KeyedIter Iter(PropertyRecord* record) {
    return KeyedIter{reinterpret_cast<UnkKeyedRecord_le03f50*>(record)};
}
static inline KeyedIter End(PropertyBag* bag) { return Iter(bag->records.end()); }

// The record of the value written under `key`, or the end of the records.
static inline KeyedIter Find(PropertyBag* bag, const u64& key) {
    KeyedIter begin = Iter(bag->records.begin());
    KeyedIter end = Iter(bag->records.end());
    return std::find_if(begin, end, [&key](const UnkKeyedRecord_le03f50& r) { return r.key == key; });
}

// Moves the bag's stream to the value under `key`; false when the bag has none of that kind.
static inline bool Seek(PropertyBag& bag, const u64& key, u32 kind) {
    RecordIter end{bag.records.end()};
    RecordIter found = FindKeyRecord(RecordIter{bag.records.begin()}, end, key);
    if (found != end && (*found).kind == kind) {
        const u64 position = (*found).position;
        CRntFile_Seek(&bag.stream, position, 0);
        return true;
    }
    return false;
}

// The same, for the numbers and vectors. Kept apart: the original searches for them in another form than for the
// text and the custom data.
static inline bool SeekNumber(PropertyBag* bag, const u64& key, u32 kind) {
    KeyedIter record = Find(bag, key);
    if (record != End(bag) && (*record).kind == kind) {
        CRntFile_Seek(&bag->stream, (*record).position, 0);
        return true;
    }
    return false;
}

// Reads the value under `key` if it is there and of the type `kind` stands for. Otherwise it is left as it was.
template <char kind, class T>
static inline void Get(PropertyBag* bag, const u64& key, T* value) {
    if (SeekNumber(bag, key, kind))
        fn_710007c70c(&bag->stream, value, sizeof(T));
}

static inline void Get(PropertyBag* bag, const u64& key, UnkPropertyText_le03f50* value) {
    if (Seek(*bag, key, 's')) {
        char text[0x100];
        fn_710007ca94(&bag->stream, text);
        CRntString_AssignCString(value->Str(), text);
    }
}

// The block is not copied: it points into the bag's stream.
static inline void Get(PropertyBag* bag, const u64& key, UnkBlob_u71* value) {
    if (Seek(*bag, key, 'c')) {
        fn_710007c70c(&bag->stream, &value->size, sizeof(value->size));
        value->data = bag->stream.data + bag->stream.position;
        CRntFile_Seek(&bag->stream, value->size, 1);
    }
}

// Returns whether the bag has the key. Faithful: a value of a type with no case here leaves the text unset.
// CLEANUP(steering): cast: the searches walk the bag's records as another record type of the same layout
bool fn_7100e03f50(PropertyBag* bag, const u64* key, UnkInlineString_e01680* out, bool flag) {
    KeyedIter record = Find(bag, *key);
    if (record == End(bag))
        return false;

    char text[0x100];
    switch ((*record).kind) {
    case 'p':
    case 's': {
        UnkPropertyText_le03f50 value;
        Get(bag, (*record).key, &value);
        std::sprintf(text, "%s", Text(*value.Str()));
        break;
    }
    case 'U': {
        u64 value;
        Get<'U'>(bag, (*record).key, &value);
        std::sprintf(text, "%lu", value);
        break;
    }
    case 'I': {
        s64 value;
        Get<'I'>(bag, (*record).key, &value);
        std::sprintf(text, "%ld", value);
        break;
    }
    case 'b': {
        bool value;
        Get<'b'>(bag, (*record).key, &value);
        std::sprintf(text, "%s", value ? "true" : "false");
        break;
    }
    case 'c': {
        UnkCustomData_le03f50 value;
        Get(bag, (*record).key, &value.blob);
        std::sprintf(text, "[CustomData:%u]", value.blob.size);
        break;
    }
    case 'f': {
        f32 value;
        Get<'f'>(bag, (*record).key, &value);
        std::sprintf(text, "%.3f", value);
        break;
    }
    case 'i': {
        s32 value;
        Get<'i'>(bag, (*record).key, &value);
        std::sprintf(text, "%d", value);
        break;
    }
    case 'u': {
        u32 value;
        Get<'u'>(bag, (*record).key, &value);
        std::sprintf(text, "%d", value);
        break;
    }
    case 'v': {
        CVector3D value;
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        Get<'v'>(bag, (*record).key, &value);
        std::sprintf(text, "(%f, %f, %f)", value.x, value.y, value.z);
        break;
    }
    case 'w': {
        CVector4D value{0.0f, 0.0f, 0.0f, 0.0f};
        Get<'w'>(bag, (*record).key, &value);
        std::sprintf(text, "(%f, %f, %f, %f)", value.x, value.y, value.z, value.w);
        break;
    }
    case 'y': {
        CVector2D value{0.0f, 0.0f};
        Get<'y'>(bag, (*record).key, &value);
        std::sprintf(text, "(%f, %f)", value.x, value.y);
        break;
    }
    }
    CRntString_AssignCString(reinterpret_cast<CRntString*>(out), text);
    return true;
}
