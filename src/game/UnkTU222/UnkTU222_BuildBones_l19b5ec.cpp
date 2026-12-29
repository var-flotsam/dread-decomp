// Unit 222: builds a skeleton's bone dictionary (keyed by name hash) from a list of bone definitions,
// then updates the owner's children.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "game/FindFirstDescendantWithPayload.h"
#include "game/UnkRecord98_b54a1.h"
#include "game/UnkTU212.h"
#include "game/UnkTU221.h"
#include "types.h"

using base::global::CRntSmallDictionary;

struct UnkKeyedArray98_b54a1;
struct UnkNode_b0253;

u64 StringCrc64(const char* str, u64 length);
void fn_710019b7e8(UnkKeyedArray98_b54a1* self, u32 capacity);
void fn_7100194a9c(UnkNode_b0253* self);
void fn_7100194cfc(UnkRecord98_b54a1* self, u8* transform, UnkRecord98_b54a1* parent, const char* name, bool flag);

// A bone record built on the stack before it is moved into the dictionary.
struct alignas(8) UnkBoneTemp_b0261 {
    UnkRecord98_b54a1 record;

    UnkBoneTemp_b0261() { fn_7100194a9c(reinterpret_cast<UnkNode_b0253*>(this)); }
    ~UnkBoneTemp_b0261() { fn_710019506c(reinterpret_cast<UnkObject_710019506c*>(this)); }
};

struct UnkBoneDefEntry_b0261 {
    u8* transform;       // 0x0: the transform data (+0x24 is passed on)
    const char* name;    // 0x8
    const char* parent;  // 0x10
    bool flag;           // 0x18
};

struct UnkBoneDefNode_b0261 {
    UnkBoneDefEntry_b0261* entry;  // 0x0
    UnkBoneDefNode_b0261* next;    // 0x8
};

struct UnkBoneDefList_b0261 {
    u32 count;  // 0x0
    u8 pad_0x4[4];
    UnkBoneDefNode_b0261* first;  // 0x8
};

struct UnkChildOwner_b0261 {
    u8 pad_0x0[0x28];
    u32 child_count;  // 0x28
    u8 pad_0x2c[0x14];
    UnkBillboardDrawable** children;  // 0x40
};

// The skeleton as a lookup sees it: the bone array's fields in line after the owner.
struct UnkBoneLookup_b0261 {
    UnkChildOwner_b0261* owner;  // 0x0
    UnkRecord98_b54a1* values;   // 0x8
    u64* keys;                   // 0x10
    u32 count;                   // 0x18

    UnkRecord98_b54a1* End() const { return &values[count]; }

    // The bone under key, or End().
    UnkRecord98_b54a1* Find(const u64& key) const {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
};

struct UnkBoneSkeleton_b0261 {
    UnkChildOwner_b0261* owner;   // 0x0
    CRntSmallDictionary<u64, UnkRecord98_b54a1> bones;  // 0x8: the bones by name hash
    bool done;                    // 0x30

    const UnkBoneLookup_b0261* Lookup() const { return reinterpret_cast<const UnkBoneLookup_b0261*>(this); }
};
static_assert(__builtin_offsetof(UnkBoneSkeleton_b0261, bones.values) ==
              __builtin_offsetof(UnkBoneLookup_b0261, values));
static_assert(__builtin_offsetof(UnkBoneSkeleton_b0261, bones.keys) == __builtin_offsetof(UnkBoneLookup_b0261, keys));
static_assert(__builtin_offsetof(UnkBoneSkeleton_b0261, bones.count) ==
              __builtin_offsetof(UnkBoneLookup_b0261, count));

inline u64 HashName_b0261(const char* name) {
    return StringCrc64(name, __builtin_strlen(name));
}

// Appends the value under key and returns the new entry.
inline UnkRecord98_b54a1* Add_b0261(CRntSmallDictionary<u64, UnkRecord98_b54a1>& bones, u64 key,
                                    UnkBoneTemp_b0261&& value) {
    if (bones.count == bones.capacity)
        fn_710019b7e8(reinterpret_cast<UnkKeyedArray98_b54a1*>(&bones), bones.step + bones.count);
    bones.keys[bones.count] = key;
    fn_7100194ba4(&bones.values[(u64)bones.count], &value.record);
    u32 count = bones.count + 1;
    bones.count = count;
    UnkRecord98_b54a1* end = bones.values + count;
    return count ? end - 1 : bones.values;
}

// CLEANUP(steering): parent view: the find loop and its end compare load the bone values from the skeleton, not through
// the kept address of its bone array
void fn_710019b5ec(UnkBoneSkeleton_b0261* self, UnkBoneDefList_b0261* list, UnkChildOwner_b0261* owner) {
    self->owner = owner;
    self->bones.values = nullptr;
    self->bones.keys = nullptr;
    self->bones.count = 0;
    self->bones.capacity = 0;
    self->bones.step = 10;
    self->bones.flags = 0x36;
    self->bones.allocator = GetDefaultAllocator();
    self->done = true;
    fn_710019b7e8(reinterpret_cast<UnkKeyedArray98_b54a1*>(&self->bones), list->count);
    UnkBoneDefNode_b0261* node = list->first;
    for (u32 i = 0; i < list->count; i++) {
        if (!node)
            continue;
        UnkRecord98_b54a1* parent_bone = nullptr;
        const char* parent_name = node->entry->parent;
        if (parent_name) {
            UnkRecord98_b54a1* found = self->Lookup()->Find(HashName_b0261(parent_name));
            parent_bone = found == self->Lookup()->End() ? nullptr : found;
        }
        u64 key = HashName_b0261(node->entry->name);
        UnkRecord98_b54a1* bone = Add_b0261(self->bones, key, UnkBoneTemp_b0261());
        UnkBoneDefEntry_b0261* entry = node->entry;
        fn_7100194cfc(bone, entry->transform + 0x24, parent_bone, entry->name, entry->flag);
        node = node->next;
    }
    UnkChildOwner_b0261* children_owner = self->owner;
    for (u64 i = 0; i < children_owner->child_count; i++)
        fn_710019b304(children_owner->children[i]);
}
