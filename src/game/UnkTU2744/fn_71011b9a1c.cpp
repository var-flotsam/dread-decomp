// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"
#include "game/UnkIdHashData_b0209.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkGuiRefCount_b0209 {
    s32 count;
};

struct UnkGuiRefNode_b0209 {
    CStrId key;
    UnkGuiRefCount_b0209* value;
    UnkGuiRefNode_b0209* next;
    UnkGuiRefNode_b0209* prev;
    UnkGuiRefNode_b0209* chain;  // 0x20
};

struct UnkGuiRefMap_b0209 {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;
    UnkGuiRefNode_b0209** buckets;  // 0x10
    u32 bucket_count;               // 0x18
    u32 bucket_capacity;            // 0x1c
};

struct UnkGuiRefs_b0209 {
    u8 pad_0x0[8];
    UnkGuiRefMap_b0209* map;  // 0x8
};

// A string id built from a run-time string (fn_7100000850).
struct UnkBuiltId_b0209 {
    union {
        CStrId id;
    };
    explicit UnkBuiltId_b0209(const CRntString& str) { CStrId_ConstructFromRntString(&id, str, true); }
    ~UnkBuiltId_b0209() { id.~CStrId(); }
};

// As its definition (src/game/UnkUnit2744/UnkUnit2744_Remove_b51.cpp) has it.
struct UnkOwner_71011b9bc4;
void fn_71011b9bc4(UnkOwner_71011b9bc4* self, const char* const* name);

// Typed as its caller (src/game/GUI/CSprite/CSprite_Image_ovb0076.cpp) declares it.
struct UnkGuiRoot;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71011b9a1c(UnkGuiRoot* root, const CRntString* sheet) {
    UnkGuiRefs_b0209* self = reinterpret_cast<UnkGuiRefs_b0209*>(root);
    UnkGuiRefMap_b0209* map = self->map;
    if (!map)
        return;
    const char* text = sheet->data;
    if (!text)
        text = g_empty_text;
    UnkGuiRefNode_b0209* found = nullptr;
    {
        CStrId id(text, true);
        if (map->bucket_count) {
            auto* d = reinterpret_cast<UnkIdHashData_b0209*>(id.data);
            u32 hash = d->hash_a ^ d->hash_b;
            u32 index = hash % map->bucket_capacity;
            UnkGuiRefNode_b0209** slot = map->buckets + index;
            if (slot) {
                for (UnkGuiRefNode_b0209* n = *slot; n; n = n->chain) {
                    if (n->key.data == id.data) {
                        found = n;
                        break;
                    }
                }
            }
        }
    }
    if (!found)
        return;
    map = self->map;
    UnkGuiRefCount_b0209* ref;
    {
        UnkBuiltId_b0209 id(*sheet);
        auto* d = reinterpret_cast<UnkIdHashData_b0209*>(id.id.data);
        u32 hash = d->hash_a ^ d->hash_b;
        u32 index = hash % map->bucket_capacity;
        UnkGuiRefNode_b0209* n = map->buckets[index];
        while (n->key.data != id.id.data)
            n = n->chain;
        ref = n->value;
    }
    if (--ref->count == 0)
        fn_71011b9bc4(reinterpret_cast<UnkOwner_71011b9bc4*>(self), &sheet->data);
}
