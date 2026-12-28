// CGameObject's unit (tools/tu_map.py, unit 2650): sets an object's reflected fields from a property bag, each
// value on the field of its name; bools, floats, integers and strings only.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../../src/game_aca57c/UnkBufferString.h"
#include "base/UnkLinkedList.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CEnumType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CGameObject.h"
#include "game/PropertyBag.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU56.h"
#include "game/UnkTU85.h"
#include "types.h"

namespace base::global { class TRntString128; }
extern template const base::reflection::CType& base::reflection::PrimitiveType<base::global::TRntString128>::Get();

using base::global::CRntFile;
using base::reflection::CType;

using PropertyRecords = base::global::CRntVector<PropertyRecord>;
using UnkText_l04418c = UnkBufferString<0x80, g_unk_7101a1b750>;

struct UnkField_l043a04 {
    u8 pad_0x0[0x10];
    const base::reflection::ReflectedObject* type;  // 0x10, a reflected type descriptor
    u8 pad_0x18[0x98];
};
static_assert(sizeof(UnkField_l043a04) == 0xb0, "layout");

// A class's fields, by the hash of their names.
struct UnkFieldTable_l043a04 {
    u8 pad_0x0[0xe8];
    UnkField_l043a04* fields;  // 0xe8
    u64* keys;                 // 0xf0
    u32 count;                 // 0xf8

    UnkField_l043a04* End() { return fields + count; }
    UnkField_l043a04* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    // The field with that name hash, null when there is none.
    UnkField_l043a04* FindField(u64 key) {
        UnkField_l043a04* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

// A typed pointer: the object with its class, or a value with its type.
struct UnkTyped_l043a04 {
    const void* type;
    void* ptr;
};

struct UnkKeyNode_l04418c {
    u64 value;
    UnkKeyNode_l04418c* next;
};

// A list of keys, nodes from the default allocator.
struct UnkKeyList_l04418c : base::UnkLinkedList<UnkKeyNode_l04418c> {
    UnkKeyList_l04418c() {
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkKeyList_l04418c() { Clear(); }

    void PushKey(const u64& value) {
        void* memory = allocator->Allocate(sizeof(UnkKeyNode_l04418c), 8, flags);
        if (memory)
            PushBack(new (memory) UnkKeyNode_l04418c{value, nullptr});
    }
};

static inline RecordIter FindRecord(PropertyRecords& records, const u64& key) {
    return FindKeyRecord(RecordIter{records.begin()}, RecordIter{records.end()}, key);
}

template <class T>
static inline void Read(CRntFile* stream, const PropertyRecord& record, T* value) {
    CRntFile_Seek(stream, record.position, 0);
    fn_710007c70c(stream, value, sizeof(T));
}

// The readers. A value that is missing or of another type is left as it was.
static inline void Get(PropertyRecords& records, CRntFile* stream, const u64& key, bool* value) {
    RecordIter record = FindRecord(records, key);
    if (record != RecordIter{records.end()} && (*record).kind == 'b')
        Read(stream, *record, value);
}

static inline void Get(PropertyRecords& records, CRntFile* stream, const u64& key, s32* value) {
    RecordIter record = FindRecord(records, key);
    if (record != RecordIter{records.end()} && (*record).kind == 'i')
        Read(stream, *record, value);
}

// An integer is converted.
static inline void Get(PropertyRecords& records, CRntFile* stream, const u64& key, f32* value) {
    RecordIter record = FindRecord(records, key);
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

static inline void Get(PropertyRecords& records, CRntFile* stream, const u64& key, UnkText_l04418c* value) {
    RecordIter record = FindRecord(records, key);
    if (record != RecordIter{records.end()} && (*record).kind == 's') {
        char text[0x100];
        CRntFile_Seek(stream, (*record).position, 0);
        fn_710007ca94(stream, text);
        CRntString_AssignCString(value->Str(), text);
    }
}

// Sets the field named by `key` from the value `in` points at, of the type `Type` gives.
template <const CType* (*Type)()>
static inline bool Set(UnkCameraCtrl* self, u64 key, void* in) {
    UnkFieldTable_l043a04* table =
        reinterpret_cast<UnkFieldTable_l043a04*>(const_cast<base::reflection::CClass*>(self->vf_0x0()));
    UnkTyped_l043a04 obj = {self->vf_0x0(), self};
    UnkTyped_l043a04 value = {Type(), in};
    if (UnkField_l043a04* field = table->FindField(key))
        return SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field),
                                      reinterpret_cast<const UnkReflFieldObject*>(&obj),
                                      reinterpret_cast<UnkReflValueArg*>(&value));
    return false;
}

// Reads the value written under `key` into `value`, then sets the field of that name from it.
template <const CType* (*Type)(), class T>
static inline void SetFromBag(UnkCameraCtrl* self, PropertyBag* bag, u64 key, T* value) {
    Get(bag->records, &bag->stream, key, value);
    Set<Type>(self, key, value);
}

void fn_710104418c(UnkCameraCtrl* self, PropertyBag* bag) {
    PropertyRecords& records = bag->records;

    UnkKeyList_l04418c keys;
    for (const PropertyRecord& record : records)
        keys.PushKey(record.key);

    for (UnkKeyNode_l04418c* n = keys.head; n; n = n->next) {
        const u64 key = n->value;
        RecordIter record = FindRecord(records, key);
        if (record == RecordIter{records.end()})
            continue;
        switch ((*record).kind) {
        case 'b': {
            bool value = false;
            SetFromBag<base::reflection::ValueType<bool>>(self, bag, key, &value);
            break;
        }
        case 'f': {
            f32 value = 0.0f;
            SetFromBag<base::reflection::ValueType<f32>>(self, bag, key, &value);
            break;
        }
        case 'i': {
            s32 value = 0;
            SetFromBag<base::reflection::ValueType<s32>>(self, bag, key, &value);
            break;
        }
        case 's': {
            UnkText_l04418c value(g_empty_text);
            SetFromBag<base::reflection::ValueType<base::global::TRntString128>>(self, bag, key, &value);
            break;
        }
        }
    }
}
