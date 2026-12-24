#pragma once

// Destructors shared by many classes (tools/gen_clones.py, kind "dtor"): store the class's vtable, release
// the members (string ids, counted pointers, list nodes, listeners), then call the base destructor if there
// is one (and, for the deleting form, operator delete). Each is an instantiation over a traits type that
// names its vtable and base, and a list of member descriptors, because most of the classes are not laid out
// here. The refl_ prefix of these templates says nothing: they are plain destructors.
//
// Names, layouts and comments in this file: (checked #1411)

#include <new>

#include "base/BlockFreeList.h"
#include "base/RefCounted.h"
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

// A string id, laid out and released as base::global::CStrId (Pool is g_string_pool) or CFilePathStrId
// (g_file_path_pool). Where reflection names the owner it is that class (fn_71000ce740 returns
// CRntVector<CStrId>'s element); this copy of it is kept for the instantiations below.
template <global::StringPool*& Pool>
struct UnkStrIdMemberOf {
    global::StringPoolEntry* data;

    // A copy of the pool's empty id, as CStrId's copy constructor makes one.
    UnkStrIdMemberOf() : data(UnkEmptyStrIdOf<Pool>::Data()) {
        if (&Pool->empty != data)
            ++data->ref_count;
    }
    // Moves take the id and leave the pool's empty string (fn_71000de484); copy-assignment retains the new id
    // first (fn_71000de574).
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

// A counted pointer that drops its count when destroyed (the object is base::RefCounted).
struct UnkRefPtrMember {
    RefCounted* ptr;

    ~UnkRefPtrMember() {
        if (RefCounted* p = ptr)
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

// The destructor of a linked list (count at +8, first and last node at +0x10/+0x18) that frees each node
// through the allocator at `Alloc`; `Next` is the offset of the node's next pointer (fn_7100084838 and its
// copies). Some of these lists also link their nodes backwards (fn_71002a3aa8's).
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

// A listener registration at `Sub` (AnimationListener, game/AnimationListener.h, where link_vtable is
// 0x7101a22d48). Sub+0x18 holds the weak handle of the component it listens to. Its destructor, inlined into
// the class's, takes it off the component's list while the handle still has a target (+0x10) and drops the
// handle's count. link_vtable(): the registration's vtable; unlink(target, link): fn_710117b3f0 (list at
// target+0x438) or fn_71010cb2fc (at +0x7b8).
template <class Tag>
struct UnkLinkTraits;

template <class Tag, u32 Sub>
inline void refl_ReleaseLink(char* self) {
    using Traits = UnkLinkTraits<Tag>;
    char* link = self + Sub;
    *reinterpret_cast<char**>(link) = Traits::link_vtable() + 0x10;
    UnkRefPtrMember* handle = reinterpret_cast<UnkRefPtrMember*>(link + 0x18);
    if (handle->ptr) {
        if (char* target = *reinterpret_cast<char**>(reinterpret_cast<char*>(handle->ptr) + 0x10))
            Traits::unlink(target, link);
    }
    handle->~UnkRefPtrMember();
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

// vtable(), base_vtable(): the class's and its base's; member_vtable(): the block pool's at +0x30
// (g_block_pool_vtable).
template <class Tag>
struct UnkPoolListDtorTraits;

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

// The deleting destructor of a linked list with its own block pool at +0x30 (UnkPoolList,
// base/UnkCloneHelpers.h): the pool is told to ignore frees (+0x6c), the list is cleared, the pool gives its
// buffer (+0x60) back to its parent allocator (+0x38), then the base list's destructor runs (fn_71000ebfec
// and its copies).
template <class Tag, u32 Next>
void refl_PoolListDeletingDtor(char* self) {
    using Traits = UnkPoolListDtorTraits<Tag>;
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

// base::global::CRntVector<base::global::CStrId>::GrowAt, out of line: the element at `index`. When
// `grow_on_access` is set and the index is past the end, the vector first grows to reach it, filled with
// empty ids; when it is not set, the address returned may be past the end.
base::UnkStrIdMember* fn_71000ce740(base::global::CRntVector<base::UnkStrIdMember>* self, u32 index);
