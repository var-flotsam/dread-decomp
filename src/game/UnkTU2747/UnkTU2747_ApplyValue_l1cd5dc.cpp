// GUI::CDisplayObject's unit (tools/tu_map.py, unit 2747): sets the reflected field a property bag's record is
// named after (a bool, float, int or string id) from the record's value; true when the field took it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/PropertyBag.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU56.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;
using base::global::StrIdBase;
using base::reflection::CType;

// The record being applied and the bag it is in (UnkGuiEntryIter).
struct UnkGuiRecordIter_l1cd5dc {
    PropertyBag* bag;
    PropertyRecord* record;
};

struct UnkField_l1cd5dc {
    u8 pad_0x0[0xb0];
};

// A class's fields, by the hash of their names.
struct UnkFieldTable_l1cd5dc {
    u8 pad_0x0[0xe8];
    UnkField_l1cd5dc* fields;  // 0xe8
    u64* keys;                 // 0xf0
    u32 count;                 // 0xf8

    UnkField_l1cd5dc* End() { return fields + count; }
    UnkField_l1cd5dc* Find(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    // The field with that name hash, null when there is none.
    UnkField_l1cd5dc* FindField(const u64& key) {
        UnkField_l1cd5dc* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

// A typed pointer: the object with its class, or a value with its type.
struct UnkTyped_l1cd5dc {
    const void* type;
    void* ptr;
};

// A string id released with the count decremented and tested in one step (CStrId's releases take two).
struct UnkTextId_l1cd5dc : StrIdBase {
    UnkTextId_l1cd5dc() : StrIdBase(BuiltOutOfLine()) {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    ~UnkTextId_l1cd5dc() { Release(); }

    // Releases the string, leaving the empty id.
    void Release() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
    // Takes over the reference a freshly built id holds.
    void ReleaseAndTake(const StrIdBase& built) {
        Release();
        data = built.data;
    }
};

// Moves the bag's stream to the value under `key`; false when the bag has none of that kind.
static inline bool SeekTo_l1cd5dc(PropertyBag& bag, const u64& key, u32 kind) {
    RecordIter end{bag.records.end()};
    RecordIter found = FindKeyRecord(RecordIter{bag.records.begin()}, end, key);
    if (found != end && (*found).kind == kind) {
        const u64 position = (*found).position;
        CRntFile_Seek(&bag.stream, position, 0);
        return true;
    }
    return false;
}

// Sets the field named by `key` from the value `in` points at, of the type T.
template <class T>
static inline bool SetField_l1cd5dc(UnkGuiDisplayObject* self, const u64& key, void* in) {
    auto* table = reinterpret_cast<UnkFieldTable_l1cd5dc*>(const_cast<base::reflection::CClass*>(self->GetClass()));
    UnkTyped_l1cd5dc obj = {self->GetClass(), self};
    UnkTyped_l1cd5dc value = {base::reflection::ValueType<T>(), in};
    if (UnkField_l1cd5dc* field = table->FindField(key))
        return SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&obj),
                             reinterpret_cast<UnkReflValueArg*>(&value));
    return false;
}

// Sets the field the record `it` is at is named after from its value, of the type T and the kind letter `kind`.
template <class T>
static inline bool ApplyValue_l1cd5dc(UnkGuiDisplayObject* self, const UnkGuiRecordIter_l1cd5dc* it, u32 kind) {
    T value;
    PropertyBag& bag = *it->bag;
    if (SeekTo_l1cd5dc(bag, it->record->key, kind))
        fn_710007c70c(&bag.stream, &value, sizeof(value));
    return SetField_l1cd5dc<T>(self, it->record->key, &value);
}

bool fn_71011cd5dc(UnkGuiDisplayObject* self, const UnkGuiEntryIter* __attribute__((noescape)) entry) {
    auto* it = reinterpret_cast<const UnkGuiRecordIter_l1cd5dc*>(entry);
    switch (it->record->kind) {
    case 'b':
        return ApplyValue_l1cd5dc<bool>(self, it, 'b');
    case 'f':
        return ApplyValue_l1cd5dc<f32>(self, it, 'f');
    case 'i':
        return ApplyValue_l1cd5dc<s32>(self, it, 'i');
    case 's': {
        UnkTextId_l1cd5dc value;
        PropertyBag& bag = *it->bag;
        if (SeekTo_l1cd5dc(bag, it->record->key, 's')) {
            char text[0x100];
            fn_710007ca94(&bag.stream, text);
            value.ReleaseAndTake(StrIdBase(text, true));
        }
        return SetField_l1cd5dc<CStrId>(self, it->record->key, &value);
    }
    }
    return false;
}
