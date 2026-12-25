// CGunComponent unit (tools/tu_map.py unit 1304): creates a primary gun by its reflected class name,
// sets its ids, handle and settings, and adds it to the gun component's list for the gun's slot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/UnkNoArg.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGun.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

void fn_7100ae986c(UnkStrIdHandle* self, const CStrId& id);

// A handle built in place from an id by fn_7100ae986c, released when it goes out of scope.
class UnkStrIdHandleTemp_l83b0c4 {
public:
    explicit UnkStrIdHandleTemp_l83b0c4(const CStrId& id) { fn_7100ae986c(get(), id); }
    ~UnkStrIdHandleTemp_l83b0c4() { get()->id.~CStrId(); }
    UnkStrIdHandle* get() { return reinterpret_cast<UnkStrIdHandle*>(storage); }

private:
    alignas(UnkStrIdHandle) char storage[sizeof(UnkStrIdHandle)];
};

// Sets a handle field to the handle for `id`.
inline void SetHandle_l83b0c4(UnkStrIdHandle& dst, const CStrId& id) {
    UnkStrIdHandleTemp_l83b0c4 handle(id);
    dst.id = handle.get()->id;
    dst.field_0x8 = handle.get()->field_0x8;
}

// A reflected type as the factory reads it: the object's size and its in-place constructor.
struct UnkGunType_l83b0c4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x10];
    u64 size;  // 0x18
    u8 pad_0x20[0x8];
    void (*construct)(void* object);  // 0x28
};

// A primary gun (CPrimaryGun or a class derived from it).
struct UnkPrimaryGun_l83b0c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual u32 vf_0xe8();  // the gun's slot
    virtual void vf_0xf0(s32 value);
    virtual void vf_0xf8();
    virtual void vf_0x100(s32 value);
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8(const CStrId& id);

    u8 pad_0x8[0x8];
    CStrId field_0x10;
    void* field_0x18;
    CStrId field_0x20;
    UnkStrIdHandle field_0x28;
    u8 pad_0x38[0x28];
    u64 field_0x60;
    u64 field_0x68;
    CStrId field_0x70;
};
static_assert(__builtin_offsetof(UnkPrimaryGun_l83b0c4, field_0x70) == 0x70, "layout");

struct UnkSecondaryGun_l83b83c;

using UnkGunList_l83b0c4 = CRntVector<UnkPrimaryGun_l83b0c4*>;
using UnkGunSlots_l83b0c4 = CRntVector<UnkGunList_l83b0c4>;

// Grows the slot lists to n (fn_71008419cc, a copy of base::refl_ResizeSubVecs).
struct UnkClone_fn_71008419cc;
extern template void base::refl_ResizeSubVecs<UnkClone_fn_71008419cc>(
    CRntVector<base::UnkCloneSubVec<UnkClone_fn_71008419cc>>* v, u32 n);

inline void GrowSlots_l83b0c4(UnkGunSlots_l83b0c4& slots, u32 n) {
    base::refl_ResizeSubVecs(reinterpret_cast<CRntVector<base::UnkCloneSubVec<UnkClone_fn_71008419cc>>*>(&slots), n);
}

// Resizes the slot lists to n, freeing the lists dropped.
inline void ResizeSlots_l83b0c4(UnkGunSlots_l83b0c4& slots, u32 n) {
    if (slots.count < n) {
        GrowSlots_l83b0c4(slots, n);
    } else if (slots.count > n) {
        for (u32 i = n; i < slots.count; ++i)
            slots.data[i].Free();
        slots.count = n;
    }
}

// The list at `index`, growing the slot lists to it first (to the next multiple of the step).
inline UnkGunList_l83b0c4& SlotAt_l83b0c4(UnkGunSlots_l83b0c4& slots, u32 index) {
    if (slots.grow_on_access && slots.count <= index) {
        u32 cap = slots.capacity;
        if (cap <= index && slots.step != 0) {
            u32 grown = (index / slots.step + 1) * slots.step;
            if (cap < grown) {
                UnkGunList_l83b0c4* p = static_cast<UnkGunList_l83b0c4*>(
                    slots.allocator->Allocate((u64)grown * sizeof(UnkGunList_l83b0c4), 8, slots.flags));
                if (slots.data) {
                    UnkGunList_l83b0c4* src = slots.data;
                    UnkGunList_l83b0c4* dst = p;
                    for (u32 i = 0; i < slots.count; ++i, ++dst, ++src)
                        new (dst) UnkGunList_l83b0c4(static_cast<UnkGunList_l83b0c4&&>(*src));
                    slots.allocator->Free(slots.data);
                }
                slots.data = p;
                slots.capacity = grown;
            }
        }
        GrowSlots_l83b0c4(slots, index + 1);
    }
    return slots.data[index];
}

// Appends a gun to a slot's list, growing it as CRntVector::PushBack does; the count is read again
// only once the new array and capacity are stored.
inline void Append_l83b0c4(UnkGunList_l83b0c4& list, UnkPrimaryGun_l83b0c4* gun) {
    u32 n = list.count;
    u32 old_capacity = list.capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && list.step != 0)
        new_capacity = (n / list.step + 1) * list.step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    UnkPrimaryGun_l83b0c4** p;
    if (old_capacity < new_capacity) {
        p = static_cast<UnkPrimaryGun_l83b0c4**>(
            list.allocator->Allocate((u64)new_capacity * sizeof(*p), 8, list.flags));
        if (list.data) {
            __builtin_memcpy(p, list.data, (u64)list.count * sizeof(*p));
            list.allocator->Free(list.data);
        }
        list.data = p;
        list.capacity = new_capacity;
        n = list.count;
    } else {
        p = list.data;
    }
    p[n] = gun;
    ++list.count;
}

struct UnkGunComponent_l83b0c4 {
    u8 pad_0x0[0x30];
    void* field_0x30;
    u8 pad_0x38[0xc8 - 0x38];
    UnkGunSlots_l83b0c4 primary;  // 0xc8
};
static_assert(__builtin_offsetof(UnkGunComponent_l83b0c4, primary) == 0xc8, "layout");

// Looks up a reflected type by its name's 64-bit id.
inline const UnkGunType_l83b0c4* FindType_l83b0c4(const char* name) {
    UnkVersionRegistry* registry = g_unk_7101d4c8d0;
    u64 id = StringCrc64(name, __builtin_strlen(name));
    return reinterpret_cast<const UnkGunType_l83b0c4*>(fn_71000a5118(registry, &id));
}

UnkPrimaryGun_l83b0c4* fn_710083b0c4(UnkGunComponent_l83b0c4* self, const char* name, const char* type_name,
                                     const char* c, f32 value, const char* handle_name, const char* e,
                                     const char* f, const char* g, const char* h, UnkNoArg, s32 i, s32 j) {
    const UnkGunType_l83b0c4* type = FindType_l83b0c4(type_name);
    if (!type)
        return nullptr;
    if (!fn_710009d50c(type->refl_GetDynamicClass(), fn_7100096100()))
        return nullptr;
    if (!fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(type), fn_71008570a4()))
        return nullptr;
    if (!type->construct)
        return nullptr;
    void* object = GetDefaultAllocator()->Allocate(type->size, 8, 5);
    if (!object)
        return nullptr;
    type->construct(object);
    UnkPrimaryGun_l83b0c4* gun = static_cast<UnkPrimaryGun_l83b0c4*>(object);

    {
        CStrId id(name, true);
        gun->field_0x20 = id;
    }
    gun->field_0x18 = self->field_0x30;
    {
        CStrId id(c, true);
        gun->field_0x10 = id;
    }
    fn_71008359f4(reinterpret_cast<UnkSecondaryGun_l83b83c*>(gun), value);
    SetHandle_l83b0c4(gun->field_0x28, CStrId(handle_name, true));
    gun->vf_0x1b8(CStrId(e, true));
    gun->field_0x60 = StringCrc64(f, __builtin_strlen(f));
    gun->field_0x68 = StringCrc64(g, __builtin_strlen(g));
    {
        CStrId id(h, true);
        gun->field_0x70 = id;
    }
    gun->vf_0xf0(i);
    gun->vf_0x100(j);

    if (self->primary.count <= gun->vf_0xe8())
        ResizeSlots_l83b0c4(self->primary, gun->vf_0xe8() + 1);
    Append_l83b0c4(SlotAt_l83b0c4(self->primary, gun->vf_0xe8()), gun);
    return gun;
}
