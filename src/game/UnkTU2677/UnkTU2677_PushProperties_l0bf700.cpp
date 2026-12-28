// Unit 2677: pushes a new Lua table with the values of a property bag, each under its id's text (an integer
// becomes a number). Values of other kinds, and those whose id the bag did not keep, are left out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/PropertyBag.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CStrId;
using base::math::CVector3D;

using UnkText_l0bf700 = UnkBufferString<0x80, g_unk_7101a1b750>;

base::math::CVector3D* fn_71010c0ff0(lua_State* L);

// The keys of a bag's values, in a singly linked list. It lives on the stack only, so the order of its fields is
// known from nothing but the order the original clears them in.
struct UnkKeyList_l0bf700 {
    struct Node {
        u64 value;
        Node* next;
    };

    Node* tail;
    u32 count;
    Node* head;
    base::IAllocator* allocator;
    u32 flags;

    UnkKeyList_l0bf700() : tail(nullptr), count(0), head(nullptr), allocator(GetDefaultAllocator()), flags(0x13) {}
    ~UnkKeyList_l0bf700() { Clear(); }

    void Clear() {
        for (Node* node = head; node;) {
            Node* next = node->next;
            allocator->Free(node);
            node = next;
        }
        tail = nullptr;
        count = 0;
        head = nullptr;
    }

    void PushBack(const u64& value) {
        Node* node = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (!node)
            return;
        node->value = value;
        node->next = nullptr;
        if (count == 0) {
            head = tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
            ++count;
        }
    }
};

// Adds the keys of the bag's values to `keys`, in the bag's order.
static inline void CollectKeys(const PropertyBag& bag, UnkKeyList_l0bf700& keys) {
    for (const PropertyRecord& record : bag.records)
        keys.PushBack(record.key);
}

static inline RecordIter Find(PropertyBag* bag, u64 key) {
    return FindKeyRecord(RecordIter{bag->records.begin()}, RecordIter{bag->records.end()}, key);
}

template <class T>
static inline void Read(PropertyBag* bag, const PropertyRecord& record, T* value) {
    CRntFile_Seek(&bag->stream, record.position, 0);
    fn_710007c70c(&bag->stream, value, sizeof(T));
}

// The id a key belongs to, when the bag kept it.
static inline bool FindName(PropertyBag* bag, u64 key, CStrId* name) {
    for (CStrId *it = bag->names.data, *end = it + bag->names.count; it != end; ++it) {
        if (it->data->Key() == key) {
            *name = *it;
            return true;
        }
    }
    return false;
}

// The readers. A value that is missing or of another type is left as it was.
static inline void Get(PropertyBag* bag, u64 key, bool* value) {
    RecordIter record = Find(bag, key);
    if (record != RecordIter{bag->records.end()} && (*record).kind == 'b')
        Read(bag, *record, value);
}

static inline void Get(PropertyBag* bag, u64 key, s32* value) {
    RecordIter record = Find(bag, key);
    if (record != RecordIter{bag->records.end()} && (*record).kind == 'i')
        Read(bag, *record, value);
}

// An integer is converted.
static inline void Get(PropertyBag* bag, u64 key, f32* value) {
    RecordIter record = Find(bag, key);
    if (record != RecordIter{bag->records.end()}) {
        switch ((*record).kind) {
        case 'f':
            Read(bag, *record, value);
            break;
        case 'i': {
            s32 integer;
            Read(bag, *record, &integer);
            *value = integer;
            break;
        }
        }
    }
}

static inline void Get(PropertyBag* bag, u64 key, UnkText_l0bf700* value) {
    RecordIter record = Find(bag, key);
    if (record != RecordIter{bag->records.end()} && (*record).kind == 's') {
        char text[0x100];
        CRntFile_Seek(&bag->stream, (*record).position, 0);
        fn_710007ca94(&bag->stream, text);
        CRntString_AssignCString(value->Str(), text);
    }
}

static inline void Get(PropertyBag* bag, u64 key, CVector3D* value) {
    RecordIter record = Find(bag, key);
    if (record != RecordIter{bag->records.end()} && (*record).kind == 'v')
        Read(bag, *record, value);
}

void fn_71010bf700(lua_State* L, void* table) {
    PropertyBag* bag = static_cast<PropertyBag*>(table);
    lua_newtable(L);
    UnkKeyList_l0bf700 keys;
    CollectKeys(*bag, keys);
    for (UnkKeyList_l0bf700::Node* node = keys.head; node; node = node->next) {
        u64 key = node->value;
        CStrId name;
        if (!FindName(bag, key, &name))
            continue;
        RecordIter record = Find(bag, key);
        if (record == RecordIter{bag->records.end()})
            continue;
        switch ((*record).kind) {
        case 'b': {
            bool value = false;
            Get(bag, key, &value);
            lua_pushboolean(L, value);
            lua_setfield(L, -2, name.Text());
            break;
        }
        case 'f': {
            f32 value = 0.0f;
            Get(bag, key, &value);
            lua_pushnumber(L, value);
            lua_setfield(L, -2, name.Text());
            break;
        }
        case 'i': {
            s32 value = 0;
            Get(bag, key, &value);
            lua_pushnumber(L, value);
            lua_setfield(L, -2, name.Text());
            break;
        }
        case 's': {
            UnkText_l0bf700 text(g_empty_text);
            Get(bag, key, &text);
            lua_pushstring(L, text.Str()->data ? text.Str()->data : g_empty_text);
            lua_setfield(L, -2, name.Text());
            break;
        }
        case 'v':
            Get(bag, key, fn_71010c0ff0(L));
            lua_setfield(L, -2, name.Text());
            break;
        }
    }
}
