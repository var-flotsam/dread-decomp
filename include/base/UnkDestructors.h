#pragma once

// Destructors of classes whose members are string ids or refcounted pointers
// (tools/gen_clones.py, kind "dtor"): store the class's vtable, release each member, then call
// the base destructor (and, for the deleting form, operator delete). The class layouts are
// unknown; each destructor is an instantiation over a traits type that names its vtable and
// base, and a list of member descriptors.

#include <new>

#include "base/BlockFreeList.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base {

// The empty id of a pool, which a default id copies: base::global::CStrId::Empty() for the string pool,
// g_empty_file_path_id for the file-path pool.
template <global::StringPool*& Pool>
struct UnkEmptyStrIdOf;
template <>
struct UnkEmptyStrIdOf<g_string_pool> {
    static global::StringPoolEntry* Data() { return base::global::CStrId::Empty().data; }
};
template <>
struct UnkEmptyStrIdOf<g_file_path_pool> {
    static global::StringPoolEntry* Data() { return g_empty_file_path_id.data; }
};

// A string id released in two steps (the original reloads the id and the count after the
// decrement, and the pool after a release), unlike CStrId. Which engine type it is is unknown.
// Pool is the global pool pointer: most use g_string_pool; some keyed collections use
// CFilePathStrId's (g_file_path_pool).
template <global::StringPool*& Pool>
struct UnkStrIdMemberOf {
    global::StringPoolEntry* data;

    // A copy of the pool's empty id, as CStrId's copy constructor makes one (fn_71007bf3f0 builds
    // three, fn_7100e211cc seven, in UnkStrIdPathResource).
    UnkStrIdMemberOf() : data(UnkEmptyStrIdOf<Pool>::Data()) {
        if (&Pool->empty != data)
            ++data->ref_count;
    }
    // Moves take the id and leave the pool's empty string; copy-assignment retains the new id
    // first. Inferred from fn_71000de484/fn_71000de574, which these don't match yet (scheduling).
    UnkStrIdMemberOf(UnkStrIdMemberOf&& other) : data(other.data) { other.data = &Pool->empty; }
    UnkStrIdMemberOf& operator=(const UnkStrIdMemberOf& other) {
        if (data != other.data) {
            global::StringPoolEntry* d = other.data;
            global::StringPool* pool = Pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }

    bool operator==(const UnkStrIdMemberOf& other) const { return data == other.data; }
    bool operator!=(const UnkStrIdMemberOf& other) const { return data != other.data; }

    ~UnkStrIdMemberOf() {
        if (global::StringPool* pool = Pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = Pool;
                }
            }
            data = &pool->empty;
        }
    }
};
using UnkStrIdMember = UnkStrIdMemberOf<g_string_pool>;

// An intrusively refcounted object (count at +8). Its vtable (0x7101a20a08, the base of the weak handle's
// 0x7101a209e0 and of every other class whose slot 2 is 0x710023de64) has the destructor at slot 0, the
// deleting destructor at slot 1 and Delete at slot 2. Whoever drops the last count calls Delete.
struct UnkRefCounted {
    virtual ~UnkRefCounted();
    // Deletes the object: `delete this` (0x710023de64, a null-checked call of slot 1, shared by every
    // derived class). The name is inferred.
    virtual void Delete();
    s32 ref_count;
};

struct UnkRefPtrMember {
    UnkRefCounted* ptr;

    ~UnkRefPtrMember() {
        if (UnkRefCounted* p = ptr)
            if (--p->ref_count == 0)
                p->Delete();
    }
};

// Member descriptors: the member's type and offset.
template <class T, u32 Offset>
struct UnkMemberAt {
    static void Release(char* self) { reinterpret_cast<T*>(self + Offset)->~T(); }
};
template <u32 Offset>
using UnkStrIdAt = UnkMemberAt<UnkStrIdMember, Offset>;
template <u32 Offset>
using UnkRefPtrAt = UnkMemberAt<UnkRefPtrMember, Offset>;

template <class Tag>
struct UnkDtorTraits;  // vtable(), and base(char*) unless the class has no base destructor

// Members are released in the order given (the reverse of their declaration order).
// The deleting forms free through __builtin_operator_delete, as a compiler-generated deleting
// destructor does, so dead stores to the object before the free are dropped.
template <class Tag, class... Members>
void refl_Dtor(char* self) {
    using Traits = UnkDtorTraits<Tag>;
    *reinterpret_cast<char**>(self) = Traits::vtable() + 0x10;
    (Members::Release(self), ...);
    Traits::base(self);
}

// A class without a base destructor call (fn_7100256184 and its copies).
template <class Tag, class... Members>
void refl_DtorNoBase(char* self) {
    *reinterpret_cast<char**>(self) = UnkDtorTraits<Tag>::vtable() + 0x10;
    (Members::Release(self), ...);
}

template <class Tag, class... Members>
void refl_DeletingDtor(char* self) {
    using Traits = UnkDtorTraits<Tag>;
    *reinterpret_cast<char**>(self) = Traits::vtable() + 0x10;
    (Members::Release(self), ...);
    Traits::base(self);
    __builtin_operator_delete(self);
}

// The deleting destructor of a class without a base destructor call.
template <class Tag, class... Members>
void refl_DeletingDtorNoBase(char* self) {
    using Traits = UnkDtorTraits<Tag>;
    *reinterpret_cast<char**>(self) = Traits::vtable() + 0x10;
    (Members::Release(self), ...);
    __builtin_operator_delete(self);
}

// A list of member descriptors, released in order.
template <class... Members>
struct UnkMembers {
    static void Release(char* self) { (Members::Release(self), ...); }
};

// A destructor whose base destructor is inlined: the class's vtable and members, then the
// base's vtable (UnkDtorTraits::base_vtable) and members (fn_71002e1904, fn_71002e19d0 and
// their copies).
template <class Tag, class Derived, class Base>
void refl_DtorInlineBase(char* self) {
    using Traits = UnkDtorTraits<Tag>;
    *reinterpret_cast<char**>(self) = Traits::vtable() + 0x10;
    Derived::Release(self);
    *reinterpret_cast<char**>(self) = Traits::base_vtable() + 0x10;
    Base::Release(self);
}

template <class Tag, class Derived, class Base>
void refl_DeletingDtorInlineBase(char* self) {
    using Traits = UnkDtorTraits<Tag>;
    *reinterpret_cast<char**>(self) = Traits::vtable() + 0x10;
    Derived::Release(self);
    *reinterpret_cast<char**>(self) = Traits::base_vtable() + 0x10;
    Base::Release(self);
    __builtin_operator_delete(self);
}

// An element of unknown type whose destructor stores its vtable and releases members (no base
// destructor call), as held by some collection iterator values.
template <class Tag, u64 Size, class... Members>
struct UnkDtorElem {
    alignas(8) char data[Size];

    ~UnkDtorElem() {
        *reinterpret_cast<char**>(data) = UnkDtorTraits<Tag>::vtable() + 0x10;
        (Members::Release(data), ...);
    }
};

// The destructor of a singly linked list (count at +8, head and tail at +0x10/+0x18) that
// frees each node through the allocator at `Alloc`; `Next` is the node's link (fn_7100084838
// and its copies).
template <class Tag, u32 Alloc, u32 Next>
void refl_ListDtor(char* self) {
    *reinterpret_cast<char**>(self) = UnkDtorTraits<Tag>::vtable() + 0x10;
    char* n = *reinterpret_cast<char**>(self + 0x10);
    while (n) {
        char* next = *reinterpret_cast<char**>(n + Next);
        (*reinterpret_cast<IAllocator**>(self + Alloc))->Free(n);
        n = next;
    }
    *reinterpret_cast<u32*>(self + 8) = 0;
    *reinterpret_cast<char**>(self + 0x10) = nullptr;
    *reinterpret_cast<char**>(self + 0x18) = nullptr;
}

// The deleting form (fn_7100085188 and its copies): the stores before the free are dropped.
template <class Tag, u32 Alloc, u32 Next>
void refl_ListDeletingDtor(char* self) {
    refl_ListDtor<Tag, Alloc, Next>(self);
    __builtin_operator_delete(self);
}

// A secondary base at `Sub` that is linked into a list owned by a refcounted object (held at
// Sub+0x18; the list at +0x10 of the owner). Its destructor, inlined into the class's, unlinks it
// and releases the owner. link_vtable(): the secondary base's vtable; unlink(list, link).
template <class Tag>
struct UnkLinkTraits;

template <class Tag, u32 Sub>
inline void refl_ReleaseLink(char* self) {
    using Traits = UnkLinkTraits<Tag>;
    char* link = self + Sub;
    *reinterpret_cast<char**>(link) = Traits::link_vtable() + 0x10;
    UnkRefPtrMember* owner = reinterpret_cast<UnkRefPtrMember*>(link + 0x18);
    if (owner->ptr) {
        if (char* list = *reinterpret_cast<char**>(reinterpret_cast<char*>(owner->ptr) + 0x10))
            Traits::unlink(list, link);
    }
    owner->~UnkRefPtrMember();
}

// fn_7100390618 and its copies.
template <class Tag, u32 Sub>
void refl_LinkedDtor(char* self) {
    *reinterpret_cast<char**>(self) = UnkDtorTraits<Tag>::vtable() + 0x10;
    refl_ReleaseLink<Tag, Sub>(self);
    UnkDtorTraits<Tag>::base(self);
}

// fn_71003906a8 and its copies.
template <class Tag, u32 Sub>
void refl_LinkedDeletingDtor(char* self) {
    *reinterpret_cast<char**>(self) = UnkDtorTraits<Tag>::vtable() + 0x10;
    refl_ReleaseLink<Tag, Sub>(self);
    UnkDtorTraits<Tag>::base(self);
    __builtin_operator_delete(self);
}

// The deleting destructor of a class holding an inline array of `Stride`-byte records at
// `First`, counted at +8, each with two refcounted pointers (at Lo and Hi, released high first;
// fn_7100331b48 and its copies). The records' pointers are only 4-aligned.
template <class Tag, u32 First, u32 Stride, u32 Lo, u32 Hi>
void refl_RefPairArrayDeletingDtor(char* self) {
    *reinterpret_cast<char**>(self) = UnkDtorTraits<Tag>::vtable() + 0x10;
    for (u64 i = 0; i < *reinterpret_cast<u32*>(self + 8); ++i) {
        char* e = self + First + i * Stride;
        reinterpret_cast<UnkRefPtrMember*>(e + Hi)->~UnkRefPtrMember();
        reinterpret_cast<UnkRefPtrMember*>(e + Lo)->~UnkRefPtrMember();
    }
    __builtin_operator_delete(self);
}

}  // namespace base

namespace base {

// vtable(), base_vtable(): the class's and its base's; member_vtable(): the member at +0x30.
template <class Tag>
struct UnkListOwnerTraits;

// Frees the nodes of refl_ListDtor's list (allocator at +0x20, link at `Next`).
template <class Tag, u32 Next>
inline void refl_FreeListNodes(char* self) {
    char* n = *reinterpret_cast<char**>(self + 0x10);
    while (n) {
        char* next = *reinterpret_cast<char**>(n + Next);
        (*reinterpret_cast<IAllocator**>(self + 0x20))->Free(n);
        n = next;
    }
}

// The deleting destructor of a class derived from such a list: it sets the flag at +0x6c, clears
// the list, destroys the member at +0x30 (a block at +0x60 freed through its allocator at +0x38)
// and runs the base's destructor, whose stores are dropped (fn_71000ebfec and its copies).
template <class Tag, u32 Next>
void refl_ListOwnerDeletingDtor(char* self) {
    using Traits = UnkListOwnerTraits<Tag>;
    *reinterpret_cast<char**>(self) = Traits::vtable() + 0x10;
    *reinterpret_cast<bool*>(self + 0x6c) = true;
    refl_FreeListNodes<Tag, Next>(self);
    *reinterpret_cast<u32*>(self + 8) = 0;
    *reinterpret_cast<char**>(self + 0x10) = nullptr;
    *reinterpret_cast<char**>(self + 0x18) = nullptr;
    *reinterpret_cast<char**>(self + 0x20) = nullptr;
    *reinterpret_cast<char**>(self + 0x30) = Traits::member_vtable() + 0x10;
    if (char* p = *reinterpret_cast<char**>(self + 0x60)) {
        BlockFreeList_Reset(reinterpret_cast<BlockFreeList*>(self + 0x40));
        (*reinterpret_cast<IAllocator**>(self + 0x38))->Free(p);
        *reinterpret_cast<char**>(self + 0x38) = nullptr;
    }
    *reinterpret_cast<char**>(self) = Traits::base_vtable() + 0x10;
    refl_FreeListNodes<Tag, Next>(self);
    __builtin_operator_delete(self);
}

}  // namespace base

// The element at `index` of a string-id vector, growing it with empty ids to reach it.
base::UnkStrIdMember* fn_71000ce740(base::global::CRntVector<base::UnkStrIdMember>* self, u32 index);
