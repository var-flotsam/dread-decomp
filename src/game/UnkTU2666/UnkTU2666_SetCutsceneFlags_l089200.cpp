// Unit 2666 (lua_bind): a script binding that takes an entity's name, the name of an entry of its cutscene
// component and a table of bools; hands the component the bools as a byte array, ordered by the keys of their names
// (the largest first).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "../../../lib/lua/lua.h"
#include "base/UnkSList.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkCutsceneComponent_l7a9a04;
void fn_71007a9a04(UnkCutsceneComponent_l7a9a04* self, const CStrId& id, const CRntVector<u8>& bytes);

// The 64-bit key of a string id; all ones until it is set.
struct UnkNameKey_l089200 {
    u64 value;

    UnkNameKey_l089200() : value(~0ull) {}
    UnkNameKey_l089200(const UnkNameKey_l089200& other) : value(other.value) {}
    UnkNameKey_l089200& operator=(const UnkNameKey_l089200& other) {
        value = other.value;
        return *this;
    }
};

struct UnkKeyNode_l089200 {
    UnkNameKey_l089200 value;
    UnkKeyNode_l089200* next;
};

// A local list of keys, with the word the static lists have before the body (UnkSList), its nodes from the
// default allocator.
struct UnkKeyList_l089200 : base::UnkSListWord, base::UnkLinkedList<UnkKeyNode_l089200> {
    using Node = UnkKeyNode_l089200;

    UnkKeyList_l089200() {
        allocator = GetDefaultAllocator();
        flags = 0x13;
        head = nullptr;
        tail = nullptr;
        count = 0;
    }
    ~UnkKeyList_l089200() {
        for (Node* n = head; n;) {
            Node* next = n->next;
            allocator->Free(n);
            n = next;
        }
    }

    void Add(const UnkNameKey_l089200& value) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (!n)
            return;
        n->value.value = value.value;
        n->next = nullptr;
        PushBack(n);
    }

    // The value at `index`, or null past the end.
    UnkNameKey_l089200* At(u32 index) {
        Node* n = head;
        for (u32 i = 0; i < count; ++i) {
            if (i == index)
                return &n->value;
            n = n->next;
        }
        return nullptr;
    }
};

struct UnkKeyArray_l089200 : CRntVector<UnkNameKey_l089200> {
    UnkKeyArray_l089200() : CRntVector<UnkNameKey_l089200>(0xf) {}
    ~UnkKeyArray_l089200() { Free(); }
};

struct UnkByteArray_l089200 : CRntVector<u8> {
    // Empty, with room for `n` bytes.
    explicit UnkByteArray_l089200(u32 n) : CRntVector<u8>(0xf) {
        if (n) {
            u8* p = static_cast<u8*>(allocator->Allocate(n, 8, flags));
            if (data) {
                std::memcpy(p, data, count);
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    ~UnkByteArray_l089200() { Free(); }
};

static inline const UnkNameKey_l089200& KeyOf(const PropertyRecord& record) {
    return reinterpret_cast<const UnkNameKey_l089200&>(record.key);
}

// Adds the keys of the values in the bag to `keys`, in the bag's order.
static inline void CollectKeys(const PropertyBag& bag, UnkKeyList_l089200& keys) {
    for (const PropertyRecord& record : bag.records)
        keys.Add(KeyOf(record));
}

// The entity registered under the given name, looked up with the given flags.
static inline UnkWeakTarget* FindEntity(UnkGameManager* manager, const CStrId& id, u32 flags_value) {
    u64 key = id.data->Key();
    u32 flags = flags_value;
    return fn_7100debbc8(manager, &key, &flags);
}

// Reads the bool written under `key` into `out`, when the bag has one.
static inline void ReadBool(PropertyBag& bag, const u64& key, u8* out) {
    RecordIter end{bag.records.end()};
    RecordIter it = FindKeyRecord(RecordIter{bag.records.begin()}, end, key);
    if (!(it == end) && it.p->kind == 'b') {
        CRntFile_Seek(&bag.stream, it.p->position, 0);
        fn_710007c70c(&bag.stream, out, 1);
    }
}

s32 fn_7101089200(lua_State* L) {
    const char* entity_name;
    const char* entry_name;
    PropertyBag flags;
    if (fn_71010c0270(L, "sst", &entity_name, &entry_name, &flags)) {
        UnkWeakTarget* entity = FindEntity(g_unk_7101d47310, CStrId(entity_name, true), g_unk_71727bebb8);
        if (void* component = fn_71004067a4(entity)) {
            u32 count = flags.records.count;
            UnkByteArray_l089200 values(count);
            UnkKeyList_l089200 names;
            CollectKeys(flags, names);
            UnkKeyArray_l089200 keys;
            keys.Reserve(count);
            for (u32 i = 0; i < names.count; ++i)
                keys.GrowAt(i) = *names.At(i);

            for (u32 i = 0; i < count - 1; ++i) {
                for (u32 j = 0; j < count - 1 - i; ++j) {
                    if (keys.GrowAt(j).value < keys.GrowAt(j + 1).value) {
                        UnkNameKey_l089200 key = keys.GrowAt(j);
                        keys.GrowAt(j) = keys.GrowAt(j + 1);
                        keys.GrowAt(j + 1) = key;
                    }
                }
            }

            for (u32 i = 0; i < count; ++i) {
                PropertyRecord* record = flags.records.data;
                for (u32 j = 0; j < count; ++j, ++record) {
                    if (record->key == keys.GrowAt(i).value) {
                        ReadBool(flags, record->key, &values.GrowAt(i));
                        break;
                    }
                }
            }
            fn_71007a9a04(static_cast<UnkCutsceneComponent_l7a9a04*>(component), CStrId(entry_name, true), values);
        }
    }
    return 0;
}
