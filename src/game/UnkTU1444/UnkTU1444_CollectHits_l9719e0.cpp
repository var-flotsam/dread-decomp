// Unit 1444 of tools/tu_map.py: rebuilds the state's list of links. The old ones are dropped; then, when the
// stored object is complete, the movement's hits along it are collected and each gets an object of its own (named
// after the hit's index), kept by a weak handle with the hit's last word.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU376.h"
#include "game/UnkTU57.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::Vector3;

extern char g_unk_7101a85488[];
extern char g_unk_7101a854a8[];
extern CStrId g_unk_717273a780 __attribute__((visibility("hidden")));

struct UnkState_l97176c;

// The virtual destructor of a list's elements.
struct UnkElemVtbl_l9719e0 {
    void (*dtor)(void* self);
};

// What a hit is made of, for the object built from it.
struct UnkHitData_l9719e0 {
    Vector3 field_0x0;
    Vector3 field_0xc;
    Vector3 field_0x18;
    Vector3 field_0x24;
    Vector3 field_0x30;
    u32 field_0x3c;
    u32 value;  // 0x40

    UnkHitData_l9719e0(const UnkHitData_l9719e0& other)
        : field_0x0(other.field_0x0), field_0xc(other.field_0xc), field_0x18(other.field_0x18),
          field_0x24(other.field_0x24), field_0x30(other.field_0x30), field_0x3c(other.field_0x3c),
          value(other.value) {}
};

struct UnkHit_l9719e0 {
    const UnkElemVtbl_l9719e0* vtable;
    UnkHitData_l9719e0 data;

    UnkHit_l9719e0(const UnkHit_l9719e0& other)
        : vtable(reinterpret_cast<const UnkElemVtbl_l9719e0*>(g_unk_7101a85488 + 0x10)), data(other.data) {}
    void Destroy() { vtable->dtor(this); }
};
static_assert(sizeof(UnkHit_l9719e0) == 0x50, "layout");

// A counted reference to a weak handle.
struct UnkHandleRef_l9719e0 {
    WeakHandle* handle;

    explicit UnkHandleRef_l9719e0(WeakHandle* p) : handle(nullptr) { AssignRef(&handle, p); }
    ~UnkHandleRef_l9719e0() {
        if (WeakHandle* p = handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkLink_l9719e0 {
    const UnkElemVtbl_l9719e0* vtable;
    WeakHandle* handle;
    u32 value;

    UnkLink_l9719e0(const UnkHandleRef_l9719e0& ref, u32 value_)
        : vtable(reinterpret_cast<const UnkElemVtbl_l9719e0*>(g_unk_7101a854a8 + 0x10)), handle(nullptr) {
        AssignRef(&handle, ref.handle);
        value = value_;
    }
    void Destroy() { vtable->dtor(this); }
};
static_assert(sizeof(UnkLink_l9719e0) == 0x18, "layout");

void fn_7100975000(base::global::CRntVector<u8>* vector, u32 capacity);

// base::global::CRntVector's layout, over elements destroyed through their vtable.
template <class T>
struct UnkElemVector_l9719e0 {
    T* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkElemVector_l9719e0(u32 step_, u32 flags_)
        : data(nullptr), count(0), capacity(0), step(step_), field_0x14(true), flags(flags_),
          allocator(GetDefaultAllocator()) {}
    ~UnkElemVector_l9719e0() {
        if (data) {
            Clear();
            allocator->Free(data);
            capacity = 0;
        }
    }

    void Clear() {
        for (u32 i = 0; i < count; ++i)
            data[i].Destroy();
        count = 0;
    }

    // Appends an element; a capacity that cannot grow past the count hangs, as in CRntVector.
    void Append(const UnkHandleRef_l9719e0& ref, u32 value) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_7100975000(reinterpret_cast<base::global::CRntVector<u8>*>(this), new_capacity);
        new (&data[count]) T(ref, value);
        ++count;
    }

    T* begin() { return data; }
    T* end() { return data + count; }
};

// The stored object's working copy (fn_71002b57bc builds it, fn_71002b6094 destroys it).
struct UnkPayload_l9719e0 {
    u16 field_0x0;
    s16 first;  // 0x2
    u8 pad_0x4[0x1a];
    s16 last;  // 0x1e
    u8 pad_0x20[0x18];
    base::global::StringPoolEntry* name;  // 0x38
    u8 pad_0x40[0xc0];

    UnkPayload_l9719e0() { fn_71002b57bc(Object()); }
    ~UnkPayload_l9719e0() { fn_71002b6094(Object()); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    bool IsComplete() const { return first != -1 && last != -1 && name != &g_string_pool->empty; }
};
static_assert(sizeof(UnkPayload_l9719e0) == 0x100, "layout");

struct UnkHitState_l9719e0 {
    u8 pad_0x0[0xd0];
    UnkObject_0x100 stored;  // 0xd0
    bool has_stored;         // 0x1d0
    u8 pad_0x1d1[0x37];
    UnkElemVector_l9719e0<UnkLink_l9719e0> links;  // 0x208
};
static_assert(__builtin_offsetof(UnkHitState_l9719e0, links) == 0x208, "layout");

// The weak handle of `target`, created on first use (the count first, as a base's constructor sets it).
static inline WeakHandle* HandleOf(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

// Keeps `object` in the list by its weak handle.
static inline void AddLink(UnkElemVector_l9719e0<UnkLink_l9719e0>& links, UnkWeakTarget* object, u32 value) {
    UnkHandleRef_l9719e0 ref(HandleOf(object));
    links.Append(ref, value);
}

// A string on 0x80 bytes of inline storage.
struct UnkString80_l9719e0 : UnkBufferString<0x80, g_unk_7101a1b750> {
    explicit UnkString80_l9719e0(const CRntString& str) { CRntString_Assign(Str(), &str); }
};

// An id's whole string, counting the read.
static inline const CRntString& TextOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

void fn_7100974910(UnkHitState_l9719e0* self, UnkElemVector_l9719e0<UnkHit_l9719e0>* out);
struct UnkUnit1444_l974cec;
struct UnkCollisionObject;
UnkCollisionObject* fn_7100974cec(UnkUnit1444_l974cec* self, const CStrId* name, const void* data);

// The collider for a hit, under `name`.
static inline UnkWeakTarget* MakeCollider(UnkHitState_l9719e0* self, const CStrId& name, const UnkHitData_l9719e0& hit) {
    return reinterpret_cast<UnkWeakTarget*>(fn_7100974cec(reinterpret_cast<UnkUnit1444_l974cec*>(self), &name, &hit));
}

void fn_71009719e0(UnkState_l97176c* state) {
    auto* self = reinterpret_cast<UnkHitState_l9719e0*>(state);
    self->links.Clear();
    UnkPayload_l9719e0 payload;
    if (self->has_stored)
        fn_71002b5c90(payload.Object(), &self->stored);
    if (!self->has_stored || !payload.IsComplete())
        return;

    UnkElemVector_l9719e0<UnkHit_l9719e0> hits(10, 0xf);
    fn_7100974910(self, &hits);
    if (hits.count == 0)
        return;
    u32 index = 0;
    for (UnkHit_l9719e0 hit : hits) {
        UnkString80_l9719e0 name(TextOf(g_unk_717273a780));
        fn_710007f634(name.Str(), index);
        UnkWeakTarget* object = MakeCollider(self, CStrId(*name.Str(), true), hit.data);
        AddLink(self->links, object, hit.data.value);
        ++index;
    }
}
