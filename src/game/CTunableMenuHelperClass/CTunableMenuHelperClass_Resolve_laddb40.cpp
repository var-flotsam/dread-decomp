// CTunableMenuHelperClass unit: resolves a dotted path ("a.b.c") from a reflected object, one member
// at a time, and returns the value it reaches (empty when a step fails).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/BlockFreeList.h"
#include "base/UnkNodeOwner.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/reflection.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::global::CRntString;
using base::reflection::CType;
using base::reflection::UnkReflValue;

// An object seen through its type: the descriptor and a pointer to the object.
struct UnkReflRef {
    const CType* type;
    void* data;
};

// The member `key` (a name's CRC-64) of the object `obj` refers to.
UnkReflValue fn_7100addcc8(const UnkReflRef* obj, const u64* key);

// The string list's constructor: nodes from the default allocator with flags 0x13, no pool block.
static inline void InitPathParts(UnkStrList30* list) {
    list->field_0x8 = 0;
    list->field_0x10 = nullptr;
    list->field_0x18 = nullptr;
    list->field_0x20 = GetDefaultAllocator();
    *reinterpret_cast<u32*>(list->pad_0x28) = 0x13;
    list->vtable = g_unk_7101a1a4a8 + 2;
    list->field_0x30 = g_block_pool_vtable + 0x10;
    list->field_0x38 = nullptr;
    BlockFreeList_Construct(&list->field_0x40);
    *reinterpret_cast<u32*>(list->pad_0x68) = 0;
    list->field_0x6c = 0;
}

static inline void SetEmpty(UnkReflValue* v) {
    v->data = nullptr;
    v->type = nullptr;
    v->alloc_flags = 2;
    v->by_reference = 1;
}

// The path's parts, destroyed out of line.
struct PathParts : UnkStrList30 {
    PathParts() { InitPathParts(this); }
    ~PathParts() { fn_71000732d4(this); }
};

// A reflected value this function owns.
struct OwnedValue {
    UnkReflValue value;

    // A reference to the object `data` points to, of type `type`.
    OwnedValue(const CType* type, void* data) {
        value.alloc_flags = 2;
        value.data = nullptr;
        value.type = nullptr;
        fn_71000a18d4(&value, type, data, true);
    }
    ~OwnedValue() { fn_71000a1c60(&value); }
};

UnkReflValue fn_7100addb40(const UnkReflRef* root, const CRntString* path) {
    UnkReflValue result;
    PathParts parts;
    fn_71000730a0(path->data ? path->data : g_empty_text, ".", &parts);
    if (parts.field_0x8 == 0) {
        SetEmpty(&result);
        return result;
    }
    OwnedValue current(root->type, root->data);
    for (UnkListNode<0x30>* node = parts.field_0x10; node; node = node->next) {
        // The object the value holds, seen through its type (no object when it is empty).
        UnkReflValue& value = current.value;
        UnkReflRef ref;
        ref.type = value.type;
        if (ref.type)
            ref.data = value.by_reference == 1 || ref.type->m_size > 8 ? value.data : &value;
        else
            ref.data = nullptr;
        u64 key;
        fn_7100066630(&key, reinterpret_cast<const CRntString*>(node));
        UnkReflValue next = fn_7100addcc8(&ref, &key);
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(&current.value),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&next));
        fn_71000a1c60(&next);
        if (!current.value.type) {
            SetEmpty(&result);
            return result;
        }
    }
    fn_71000a179c(&result, &current.value);
    return result;
}
