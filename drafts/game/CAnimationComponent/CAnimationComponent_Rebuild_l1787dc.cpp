// CAnimationComponent's unit: rebuilds the component's list of entries from the owner's char class,
// keeping those whose required flags the component allows, sorts it and optionally applies it.
// Names and layouts are placeholders.
#include <new>

#include "base/core/CAsset.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkCountedRef_l2a6d38.h"
#include "game/UnkTU365.h"
#include "types.h"

const base::reflection::CClass* fn_71011abbd4();  // CCharClass::refl_GetClass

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

void fn_710117c2e4(base::global::CRntVector<UnkAnimResRef_b52>* self, u32 capacity);
struct UnkAssetRef_117d4d0;
struct UnkSortCmp {};
void fn_710117c430(UnkAssetRef_117d4d0* first, UnkAssetRef_117d4d0* last, UnkSortCmp compare);
void fn_7101178b00(UnkAnimationComponent* self, bool sync, f32 time);

// A counted resource with the flags it requires.
struct UnkAnimEntry_l1787dc : base::core::CAsset {
    u8 pad_0x58[0x8];
    u32 required_flags;  // 0x60
};
static_assert(__builtin_offsetof(UnkAnimEntry_l1787dc, required_flags) == 0x60, "layout");

struct UnkAnimEntryRef_l1787dc {
    UnkAnimEntry_l1787dc* ptr;

    UnkAnimEntryRef_l1787dc(const base::core::CAsset* const& other) {
        ptr = static_cast<UnkAnimEntry_l1787dc*>(const_cast<base::core::CAsset*>(other));
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkAnimEntryRef_l1787dc() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

void fn_71002a6ab8(UnkCountedRefArrays_l2a6d38* self, const UnkCountedRefArrays_l2a6d38* other);

// A copy of the char class's dictionary of entries.
struct UnkDictCopy_l1787dc {
    alignas(8) u8 storage[sizeof(UnkCountedRefArrays_l2a6d38)];

    UnkCountedRefArrays_l2a6d38* Get() { return reinterpret_cast<UnkCountedRefArrays_l2a6d38*>(storage); }
    explicit UnkDictCopy_l1787dc(const UnkCountedRefArrays_l2a6d38* other) { fn_71002a6ab8(Get(), other); }
    ~UnkDictCopy_l1787dc() {
        UnkCountedRefArrays_l2a6d38* dict = Get();
        dict->Clear();
        if (dict->keys)
            dict->allocator->Free(dict->keys);
        if (dict->values)
            dict->allocator->Free(dict->values);
    }
};


struct UnkCharClass_l1787dc {
    u8 pad_0x0[0xd0];
    UnkCountedRefArrays_l2a6d38 entries;  // 0xd0
};

struct UnkAnimOwner_l1787dc {
    u8 pad_0x0[0x28];
    base::reflection::ReflectedObject* char_class;  // 0x28
};

struct UnkAnimComponent_l1787dc {
    u8 pad_0x0[0x30];
    UnkAnimOwner_l1787dc* owner;  // 0x30
    u8 pad_0x38[0x10];
    base::global::CRntVector<UnkAnimResRef_b52> entries;  // 0x48
    u32 allowed_flags;                                    // 0x70
};
static_assert(__builtin_offsetof(UnkAnimComponent_l1787dc, entries) == 0x48, "layout");
static_assert(__builtin_offsetof(UnkAnimComponent_l1787dc, allowed_flags) == 0x70, "layout");

// Appends a new reference to the entry.
static inline void PushEntry(base::global::CRntVector<UnkAnimResRef_b52>* vec,
                             const UnkAnimEntryRef_l1787dc& entry) {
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

static inline UnkCharClass_l1787dc* AsCharClass(base::reflection::ReflectedObject* obj) {
    if (obj)
        return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71011abbd4())
                   ? reinterpret_cast<UnkCharClass_l1787dc*>(obj)
                   : nullptr;
    return nullptr;
}

void fn_71011787dc(UnkAnimTags_ovb0010* tags, bool flag) {
    UnkAnimComponent_l1787dc* self = reinterpret_cast<UnkAnimComponent_l1787dc*>(tags);
    for (u64 i = 0; i < self->entries.count; ++i)
        self->entries.data[i].~UnkAnimResRef_b52();
    self->entries.count = 0;

    UnkDictCopy_l1787dc all(&AsCharClass(self->owner->char_class)->entries);
    UnkCountedRef_l2a6d38* values = all.Get()->values;
    for (u64 i = all.Get()->count; i != 0; --i) {
        UnkAnimEntryRef_l1787dc entry(values[i - 1].ptr);
        // Nearly every entry is allowed.
        if (__builtin_expect((~self->allowed_flags & entry.ptr->required_flags) == 0, true))
            PushEntry(&self->entries, entry);
    }
    fn_710117c430(reinterpret_cast<UnkAssetRef_117d4d0*>(self->entries.begin()),
                  reinterpret_cast<UnkAssetRef_117d4d0*>(self->entries.end()), UnkSortCmp());
    if (flag)
        fn_7101178b00(reinterpret_cast<UnkAnimationComponent*>(self), true, -1.0f);
}
