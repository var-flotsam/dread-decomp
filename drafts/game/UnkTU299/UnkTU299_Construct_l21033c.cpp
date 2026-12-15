// Unit 299: constructor of an object owning six small growable pointer arrays and three sub-objects.
// Names and layouts are placeholders.
#include "types.h"
#include "base/global/CRntVector.h"

extern char g_unk_7101a1fff8[];

struct UnkPtrArray {
    void** data;
    u32 count;
    u32 capacity;
    u32 field_0x10;
    u8 field_0x14;
    u32 field_0x18;
    base::IAllocator* allocator;

    void Init() {
        data = nullptr;
        count = 0;
        field_0x10 = 0x20;
        field_0x14 = 1;
        field_0x18 = 0x38;
        allocator = GetDefaultAllocator();
        if (capacity < 0x80) {
            void** fresh = static_cast<void**>(allocator->Allocate(0x400, 8, field_0x18));
            if (data) {
                __builtin_memcpy(fresh, data, count * 8ull);
                allocator->Free(data);
            }
            data = fresh;
            capacity = 0x80;
        }
    }
};

struct UnkAuxA;
struct UnkAuxB;
struct UnkAuxC;
struct UnkAuxD;
struct UnkAuxE;
void fn_710020e93c(void* self);
void fn_71001d948c(UnkAuxA* self, u32 id, bool flag);
void fn_71001e83cc(UnkAuxB* self, u32 id, bool flag);
void fn_71001e5284(UnkAuxC* self);
void fn_71001e74bc(UnkAuxD* self);
void fn_71001e659c(UnkAuxE* self);

struct UnkConstructed {
    void* vtable;
    void* field_0x8;
    void* field_0x10;
    u32 id;
    void* field_0x20;
    UnkPtrArray arrays[6];
    u8 flag;
    void* field_0x120;
    void* field_0x128;
    void* field_0x130;

    void Construct(u32 id_, bool large, bool flag_);
};

void UnkConstructed::Construct(u32 id_, bool large, bool flag_) {
    {
        id = id_;
        vtable = g_unk_7101a1fff8 + 0x10;
        field_0x8 = nullptr;
        for (UnkPtrArray& array : arrays)
            array.Init();
        field_0x10 = nullptr;
        flag = flag_ & 1;
        field_0x120 = nullptr;
        field_0x128 = nullptr;
        field_0x130 = nullptr;
        void* aux = AllocateObject(0x10, 0x38);
        fn_710020e93c(aux);
        field_0x10 = aux;
        if (large) {
            auto* obj = static_cast<UnkAuxA*>(AllocateObject(0xae58, 0x38));
            fn_71001d948c(obj, id_, true);
            field_0x20 = obj;
        } else {
            auto* obj = static_cast<UnkAuxB*>(AllocateObject(0x178, 0x38));
            fn_71001e83cc(obj, id_, true);
            field_0x20 = obj;
        }
        if (flag) {
            auto* c = static_cast<UnkAuxC*>(AllocateObject(0x130, 8));
            fn_71001e5284(c);
            field_0x128 = c;
            auto* d = static_cast<UnkAuxD*>(AllocateObject(0x140, 8));
            fn_71001e74bc(d);
            field_0x120 = d;
            auto* e = static_cast<UnkAuxE*>(AllocateObject(0x188, 8));
            fn_71001e659c(e);
            field_0x130 = e;
        }
    }
}

void fn_710021033c(UnkConstructed* self, u32 id, bool large, bool flag) {
    self->Construct(id, large, flag);
}
