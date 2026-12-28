// CActionSet's unit (unit 1729): reads one action from the action set's file (fn_7100b8c420), adds a node
// for it to the action map (keyed by its id and its name's key) and fills it from the file.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CStrId;

struct UnkActionSet_b0104;
struct UnkUnit1728Big_b49;

u64 ReadLengthPrefixedStrIdFromFile(CRntFile* file, void* out);
void fn_7100b8970c(UnkUnit1728Big_b49* self);
struct UnkActionDef_lb89854;
void fn_7100b89854(UnkActionDef_lb89854* value, const CStrId* name, const u64* id, CRntFile* file, void* set);

namespace {

struct UnkActionNode_lb8c420 {
    u64 id;  // 0x0
    s64 name_key;  // 0x8
    u8 value[0x1c0];  // 0x10
    UnkActionNode_lb8c420* next;  // 0x1d0: in the map's list
    UnkActionNode_lb8c420* prev;  // 0x1d8
    UnkActionNode_lb8c420* chain;  // 0x1e0: in its bucket

    UnkActionNode_lb8c420(u64 id_, s64 key_) : id(id_), name_key(key_) {
        fn_7100b8970c(reinterpret_cast<UnkUnit1728Big_b49*>(value));
        prev = nullptr;
        chain = nullptr;
        next = nullptr;
    }

    // From the map's allocator; null when it has no memory.
    static void* operator new(size_t size, base::IAllocator* allocator, u32 flags) noexcept {
        return allocator->Allocate(size, 8, flags);
    }
};
static_assert(sizeof(UnkActionNode_lb8c420) == 0x1e8, "layout");

struct UnkActionSetMap_lb8c420 {
    u8 pad_0x0[0x68];
    base::IAllocator* allocator;  // 0x68
    u32 flags;  // 0x70
    u32 count;  // 0x74
    UnkActionNode_lb8c420** buckets;  // 0x78
    u32 bucket_used;  // 0x80
    u32 bucket_count;  // 0x84
    u8 pad_0x88[0x18];
    UnkActionNode_lb8c420* last;  // 0xa0
    UnkActionNode_lb8c420* first;  // 0xa8

    UnkActionNode_lb8c420** Bucket(u64 id, s64 name_key) {
        if (!bucket_used)
            return nullptr;
        u64 h = name_key + id;
        u32 index = (static_cast<u32>(h >> 32) ^ static_cast<u32>(h)) % bucket_count;
        return buckets + index;
    }

    // A new node at the head of its bucket and the end of the list. Returns the node's value.
    UnkUnit1728Big_b49* Add(u64 id, s64 name_key) {
        UnkActionNode_lb8c420** bucket = Bucket(id, name_key);
        UnkActionNode_lb8c420* chain = *bucket;
        UnkActionNode_lb8c420* node = new (allocator, flags) UnkActionNode_lb8c420(id, name_key);
        node->chain = chain;
        *bucket = node;
        if (!first) {
            first = node;
        } else if (last) {
            node->prev = last;
            last->next = node;
        }
        last = node;
        count++;
        return reinterpret_cast<UnkUnit1728Big_b49*>(node->value);
    }
};
static_assert(__builtin_offsetof(UnkActionSetMap_lb8c420, first) == 0xa8, "layout");

}  // namespace

void* fn_7100b8c420(UnkActionSet_b0104* set, CRntFile* file) {
    UnkActionSetMap_lb8c420* self = reinterpret_cast<UnkActionSetMap_lb8c420*>(set);
    u64 key;
    CRntFile_Read(file, &key, 8, 1);
    CStrId name;
    ReadLengthPrefixedStrIdFromFile(file, &name);
    u64 id = key;
    UnkUnit1728Big_b49* value = self->Add(id, name.data->string.key);
    fn_7100b89854(reinterpret_cast<UnkActionDef_lb89854*>(value), &name, &id, file, self);
    return value;
}
