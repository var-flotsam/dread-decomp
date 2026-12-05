// Unit 1115 (the registry of objects, as src/game/UnkTU1115/UnkTU1115_Registry_ovb0255.cpp): creates an
// object from a name, an id, a list of string ids and a list of numbers, appends it to the registry's
// objects and files it by id in the index. Names and layouts are placeholders.
#include <new>

#include "UnkLeftoverReg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkQueryTag_b50.h"
#include "types.h"

using base::global::CStrId;

struct UnkQueryEntry_b50;
u64* AppendU32KeyU64ValueToSmallDictionary(void* map, const u32* key, UnkQueryEntry_b50* const* entry);

// A growable list of string ids (CRntVector's layout) whose growth moves the ids over, releasing the
// moved-from ones in two steps.
struct UnkIdList_l6f9524 {
    CStrId* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkIdList_l6f9524(const UnkIdList_l6f9524& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        Reserve(other.capacity);
        if (other.count != 0) {
            const CStrId* end = other.data + other.count;
            for (const CStrId* p = other.data; p != end; ++p)
                PushBack(*p);
        }
    }
    ~UnkIdList_l6f9524() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].Reset();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }

    void Reserve(u32 n) {
        if (capacity < n) {
            CStrId* p = static_cast<CStrId*>(allocator->Allocate((u64)n * sizeof(CStrId), 8, flags));
            if (CStrId* old = data) {
                u64 j = 0;
                for (u32 i = 0; i < count; ++i, ++j, ++old) {
                    CStrId::MoveConstruct(&p[j], *old);
                    old->Reset();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    void PushBack(const CStrId& id) {
        u32 new_capacity = capacity;
        u32 n = count;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) CStrId(id);
        ++count;
    }
};

// A list of numbers that frees its array when it goes.
struct UnkU32List_l6f9524 : base::global::CRntVector<u32> {
    UnkU32List_l6f9524(const UnkU32List_l6f9524& other) : base::global::CRntVector<u32>(other) {}
    ~UnkU32List_l6f9524() { Free(); }
};

struct UnkRegObj_l6f9524;
struct UnkRegistry_l6f9524;

// Constructs the object at `obj` (0x70 bytes) for the registry.
void fn_71006f8120(UnkRegObj_l6f9524* obj, UnkRegistry_l6f9524* owner, const CStrId& name, u32 id,
                   UnkIdList_l6f9524 ids, UnkU32List_l6f9524 values);

struct UnkRegistry_l6f9524 {
    u8 pad_0x0[0x40];
    u8 index[0x28];                                           // 0x40
    base::global::CRntVector<UnkRegObj_l6f9524*> objects;  // 0x68
};

// Allocates an object and constructs it for the registry.
static UnkRegObj_l6f9524* NewObject(UnkRegistry_l6f9524* owner, const CStrId& name, u32 id,
                                    const UnkIdList_l6f9524& ids, const UnkU32List_l6f9524& values) {
    auto* obj = static_cast<UnkRegObj_l6f9524*>(AllocateObject(0x70, 4));
    fn_71006f8120(obj, owner, name, id, ids, values);
    return obj;
}

struct UnkQueryHolder_b50;

void fn_71006f9524(UnkQueryHolder_b50* holder, UnkQueryTag_b50 tag, void* data, const UnkIdList_l6f9524& ids,
                   u32 mode, const UnkU32List_l6f9524& values) {
    auto* self = reinterpret_cast<UnkRegistry_l6f9524*>(holder);
    const auto* name = static_cast<const CStrId*>(data);
    UnkRegObj_l6f9524* obj = NewObject(self, *name, mode, ids, values);
    self->objects.PushBack(obj);
    AppendU32KeyU64ValueToSmallDictionary(self->index, &mode, reinterpret_cast<UnkQueryEntry_b50* const*>(&obj));
}
