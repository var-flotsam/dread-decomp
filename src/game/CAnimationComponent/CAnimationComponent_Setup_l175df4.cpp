// CAnimationComponent's unit: with a char class, fills the component's list of entries with those of the class
// whose required flags the component allows, and gives the owner its tracks when the animation class names a
// file for them. Names and layouts are placeholders.
#include "base/core/CAsset.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkCountedRef_l2a6d38.h"
#include "game/UnkTU1643.h"
#include "game/UnkTU365.h"
#include "game/UnkTU399.h"
#include "types.h"

// A counted reference whose move constructor starts empty and takes a new reference to the other's
// resource (the other keeps its own until it is destroyed).
struct UnkAnimResRef_b52 {
    base::core::CAsset* ptr;

    UnkAnimResRef_b52(UnkAnimResRef_b52&& other) {
        ptr = nullptr;
        if (ptr != other.ptr) {
            base::core::CAsset* p = other.ptr;
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
    }
    ~UnkAnimResRef_b52() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};

// A counted resource with the flags it requires.
struct UnkAnimEntry_l175df4 : base::core::CAsset {
    u8 pad_0x58[0x8];
    u32 required_flags;  // 0x60
};
static_assert(__builtin_offsetof(UnkAnimEntry_l175df4, required_flags) == 0x60, "layout");

struct UnkAnimEntryRef_l175df4 {
    UnkAnimEntry_l175df4* ptr;

    UnkAnimEntryRef_l175df4(const base::core::CAsset* const& other) {
        ptr = static_cast<UnkAnimEntry_l175df4*>(const_cast<base::core::CAsset*>(other));
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkAnimEntryRef_l175df4() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

void fn_71002a6ab8(UnkCountedRefArrays_l2a6d38* self, const UnkCountedRefArrays_l2a6d38* other);

// A copy of the char class's dictionary of entries.
struct UnkDictCopy_l175df4 {
    alignas(8) u8 storage[sizeof(UnkCountedRefArrays_l2a6d38)];

    UnkCountedRefArrays_l2a6d38* Get() { return reinterpret_cast<UnkCountedRefArrays_l2a6d38*>(storage); }
    explicit UnkDictCopy_l175df4(const UnkCountedRefArrays_l2a6d38* other) { fn_71002a6ab8(Get(), other); }
    ~UnkDictCopy_l175df4() {
        UnkCountedRefArrays_l2a6d38* dict = Get();
        dict->Clear();
        if (dict->keys)
            dict->allocator->Free(dict->keys);
        if (dict->values)
            dict->allocator->Free(dict->values);
    }
};


struct UnkCharClass_l175df4 {
    u8 pad_0x0[0xd0];
    UnkCountedRefArrays_l2a6d38 entries;  // 0xd0
};

struct UnkAnimOwner_l175df4 {
    u8 pad_0x0[0x28];
    base::reflection::ReflectedObject* char_class;  // 0x28
};

// The owner's CCharClassAnimationComponent.
struct UnkAnimClass_l175df4 {
    u8 pad_0x0[0x68];
    base::global::StringPoolEntry* tracks_path;  // 0x68, a file path id's entry
};

struct UnkAnimTracks_617c {
    virtual void vf_0x0();
    virtual ~UnkAnimTracks_617c();
};

template <class T>
struct UnkOwnedPtr {
    T* ptr;

    UnkOwnedPtr() : ptr(nullptr) {}
    ~UnkOwnedPtr() { Reset(nullptr); }
    void Reset(T* p) {
        T* old = ptr;
        ptr = p;
        if (old)
            delete old;
    }
    T* Release() {
        T* p = ptr;
        ptr = nullptr;
        return p;
    }
    UnkOwnedPtr& operator=(UnkOwnedPtr&& o) {
        Reset(o.Release());
        return *this;
    }
};

// Creates the tracks the file with the path id `path` describes.
UnkOwnedPtr<UnkAnimTracks_617c> fn_7100db27a8(void* factory, base::global::StringPoolEntry* const& path);

struct UnkAnimTreeNode_ovb0097;

struct UnkAnimComponent_l175df4 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* anim_class;  // 0x10
    u8 pad_0x18[0x18];
    UnkAnimOwner_l175df4* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkOwnedPtr<UnkAnimTracks_617c> tracks;               // 0x40
    base::global::CRntVector<UnkAnimResRef_b52> entries;  // 0x48
    u32 allowed_flags;                                    // 0x70
};
static_assert(__builtin_offsetof(UnkAnimComponent_l175df4, entries) == 0x48, "layout");
static_assert(__builtin_offsetof(UnkAnimComponent_l175df4, allowed_flags) == 0x70, "layout");

// Appends a new reference to the entry.
static inline void PushEntry(base::global::CRntVector<UnkAnimResRef_b52>* vec,
                             const UnkAnimEntryRef_l175df4& entry) {
    u32 n = vec->count;
    u32 new_capacity = vec->capacity;
    if (new_capacity <= n && vec->step != 0)
        new_capacity = (n / vec->step + 1) * vec->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_710117c2e4(vec, new_capacity);
    UnkAnimResRef_b52* slot = &vec->data[vec->count];
    slot->ptr = nullptr;
    base::core::CAsset* p = entry.ptr;
    if (p)
        ++p->ref_count;
    base::core::CAsset* old = slot->ptr;
    if (old && --old->ref_count == 0)
        fn_710001737c(old);
    slot->ptr = p;
    ++vec->count;
}

static inline UnkCharClass_l175df4* AsCharClass(base::reflection::ReflectedObject* obj) {
    if (obj)
        return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71011abbd4())
                   ? reinterpret_cast<UnkCharClass_l175df4*>(obj)
                   : nullptr;
    return nullptr;
}

static inline UnkAnimClass_l175df4* AsAnimClass(base::reflection::ReflectedObject* obj) {
    if (obj)
        return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71007105e4())
                   ? reinterpret_cast<UnkAnimClass_l175df4*>(obj)
                   : nullptr;
    return nullptr;
}

bool fn_7101175df4(UnkAnimComponent_l175df4* self) {
    if (!AsCharClass(self->owner->char_class))
        return false;

    UnkDictCopy_l175df4 all(&AsCharClass(self->owner->char_class)->entries);
    UnkCountedRef_l2a6d38* values = all.Get()->values;
    for (u64 i = all.Get()->count; i != 0; --i) {
        UnkAnimEntryRef_l175df4 entry(values[i - 1].ptr);
        if ((self->allowed_flags & entry.ptr->required_flags) == entry.ptr->required_flags)
            PushEntry(&self->entries, entry);
    }

    UnkAnimClass_l175df4* anim_class = AsAnimClass(self->anim_class);
    if (anim_class->tracks_path != &g_file_path_pool->empty) {
        if (!self->tracks.ptr)
            self->tracks = fn_7100db27a8(g_unk_7172758b18, anim_class->tracks_path);
        fn_71002d589c(reinterpret_cast<UnkAnimTreeNode_ovb0097*>(self->tracks.ptr), self->owner);
    }
    return true;
}
