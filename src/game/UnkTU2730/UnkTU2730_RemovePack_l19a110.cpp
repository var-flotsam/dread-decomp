// Unit 2730: removes from the manager's list of counted object references the first one whose object has the
// given file path, keeping the order of the rest.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::global::CFilePathStrId;

// A listed object: counted (atomically) and named by a file path.
struct UnkPathObject_l19a110 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
    u8 pad_0xc[0x304];
    CFilePathStrId path;  // 0x310
};
static_assert(__builtin_offsetof(UnkPathObject_l19a110, path) == 0x310, "layout");

static inline void Release_l19a110(UnkPathObject_l19a110* p) {
    __atomic_fetch_sub(&p->ref_count, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&p->ref_count, __ATOMIC_SEQ_CST) == 0)
        p->vf_0x10();
}

// A counted reference to one.
struct UnkPathObjectRef_l19a110 {
    UnkPathObject_l19a110* ptr;

    UnkPathObjectRef_l19a110(const UnkPathObjectRef_l19a110& other) {
        ptr = nullptr;
        if (UnkPathObject_l19a110* p = other.ptr) {
            __atomic_fetch_add(&p->ref_count, 1, __ATOMIC_SEQ_CST);
            if (UnkPathObject_l19a110* old = ptr)
                Release_l19a110(old);
            ptr = p;
        }
    }
    ~UnkPathObjectRef_l19a110() {
        if (UnkPathObject_l19a110* p = ptr)
            Release_l19a110(p);
    }
};

using UnkPathObjectList_l19a110 = base::global::CRntVector<UnkPathObjectRef_l19a110>;

// A forward iterator over the list's references.
struct UnkPathIter_l19a110 {
    UnkPathObjectRef_l19a110* ref;

    UnkPathObjectRef_l19a110& operator*() const { return *ref; }
    UnkPathIter_l19a110& operator++() {
        ++ref;
        return *this;
    }
    bool operator==(const UnkPathIter_l19a110& other) const { return ref == other.ref; }
    bool operator!=(const UnkPathIter_l19a110& other) const { return ref != other.ref; }
};

// Holds for a reference to the object loaded from `path`.
struct UnkPathIs_l19a110 {
    CFilePathStrId path;

    bool operator()(const UnkPathObjectRef_l19a110& e) const { return e.ptr->path == path; }
};

// std::find_if with the predicate by reference, written here because the file cannot include <algorithm>.
template <class Iter, class Pred>
static inline Iter FindIf_l19a110(Iter first, Iter last, const Pred& pred) {
    for (; first != last; ++first)
        if (pred(*first))
            break;
    return first;
}

static inline UnkPathIter_l19a110 Begin(UnkPathObjectList_l19a110& list) { return {list.data}; }
static inline UnkPathIter_l19a110 End(UnkPathObjectList_l19a110& list) { return {list.data + list.count}; }

// Moves the reference after `index` down into its place.
static inline void MoveNextDown(UnkPathObjectList_l19a110& list, u64 index) {
    UnkPathObjectRef_l19a110* at = &list.data[index];
    new (at) UnkPathObjectRef_l19a110(at[1]);
    (&list.data[index])[1].~UnkPathObjectRef_l19a110();
}

static inline void EraseAt(UnkPathObjectList_l19a110& list, u32 index) {
    list.data[index].~UnkPathObjectRef_l19a110();
    for (u64 i = index; i < list.count - 1; ++i)
        MoveNextDown(list, i);
    list.count = list.count - 1;
}

// Erases the first reference to the object `ref` refers to.
static inline void Remove(UnkPathObjectList_l19a110& list, const UnkPathObjectRef_l19a110& ref) {
    for (u64 i = 0; i != list.count; ++i) {
        if (list.data[i].ptr == ref.ptr) {
            EraseAt(list, i);
            break;
        }
    }
}

struct UnkPathObjectOwner_l19a110 {
    u8 pad_0x0[0xe0];
    UnkPathObjectList_l19a110 objects;  // 0xe0
};

void fn_710119a110(void* root, const base::UnkStrIdMemberOf<g_file_path_pool>* id) {
    UnkPathObjectList_l19a110& objects = static_cast<UnkPathObjectOwner_l19a110*>(root)->objects;
    UnkPathIter_l19a110 it = FindIf_l19a110(Begin(objects), End(objects),
                                            UnkPathIs_l19a110{reinterpret_cast<const CFilePathStrId&>(*id)});
    if (objects.count == 0 || it == End(objects))
        return;
    Remove(objects, *it);
}
