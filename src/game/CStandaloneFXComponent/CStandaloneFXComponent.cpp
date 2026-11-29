// Destructors of a component (vtable 0x7101a75008) holding an array (base::global::CRntVector's layout) of
// 0x40-byte records released by fn_710081348c; the same shape as fn_7100b19f44.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CStandaloneFXComponent.h"
#include "game/UnkComponent.h"
#include "types.h"

extern void* g_unk_7101a75008[];

struct UnkStruct_710081348c;

struct UnkFxRecord {
    u8 data[0x40];
    __attribute__((always_inline)) ~UnkFxRecord() { fn_710081348c(reinterpret_cast<UnkStruct_710081348c*>(this)); }
};

struct UnkFxRecordArray {
    UnkFxRecord* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    __attribute__((always_inline)) ~UnkFxRecordArray() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].~UnkFxRecord();
            count = 0;
            allocator->vf_0x48(data);
            capacity = 0;
        }
    }
};

struct UnkFxComponentBase : UnkBaseComponent {
    __attribute__((always_inline)) ~UnkFxComponentBase() { fn_71010c4194(this); }
};

struct UnkFxComponent : UnkFxComponentBase {
    u8 unk_0x40[0x10];
    UnkFxRecordArray records;

    __attribute__((always_inline)) ~UnkFxComponent() { vtable = g_unk_7101a75008 + 2; }
};

void CStandaloneFXComponent_Destroy(UnkFxComponent* self) { self->~UnkFxComponent(); }
void CStandaloneFXComponent_DestroyAndDelete(UnkFxComponent* self) {
    self->~UnkFxComponent();
    operator delete(self);
}

struct UnkFxInstance_ovb0103;
struct UnkFxVector_ovb0103;
struct UnkModelManager;

void fn_7100815150(UnkFxInstance_ovb0103* self);
void fn_7100815758(UnkFxVector_ovb0103* self, u32 n);
void fn_71011a870c(UnkModelManager* self);
bool fn_71011a91c4(UnkModelManager* self, void* handle, u32 id);
extern UnkModelManager* g_unk_71726b0cd8;

struct UnkFxDesc_7100812c1c {
    u8 pad_0x0[0x40];
    u32 field_0x40;  // 0x40
};

// The part of a 0x40-byte record this function reads.
struct Unk1_7100812c1c {
    UnkFxDesc_7100812c1c* field_0x0;  // 0x0
    u8 pad_0x8[0x30];
    void* field_0x38;  // 0x38
};

static inline UnkModelManager* GetModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(fn_71000839a0(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Element accessor of the array: grows it when the index is past the end and growing is allowed.
static inline UnkFxRecord& RecordAt(UnkFxRecordArray* v, u32 index) {
    if (v->field_0x14 && v->count <= index) {
        u32 n = v->capacity;
        if (n <= index && v->step != 0)
            n = (index / v->step + 1) * v->step;
        fn_7100815758(reinterpret_cast<UnkFxVector_ovb0103*>(v), n);
        fn_7100815758(reinterpret_cast<UnkFxVector_ovb0103*>(v), index + 1);
        for (u32 i = v->count; i < index + 1; ++i)
            fn_7100815150(reinterpret_cast<UnkFxInstance_ovb0103*>(&v->data[i]));
        v->count = index + 1;
    }
    return v->data[index];
}

static inline void ReleaseHandle(Unk1_7100812c1c* rec) {
    if (rec->field_0x38) {
        fn_71011a91c4(GetModelManager(), rec->field_0x38, rec->field_0x0->field_0x40);
        rec->field_0x38 = nullptr;
    }
}

void fn_7100812c1c(UnkFxComponent* self) {
    u32 n = self->records.count;
    for (u32 i = 0; i < n; ++i)
        ReleaseHandle(reinterpret_cast<Unk1_7100812c1c*>(&RecordAt(&self->records, i)));
}
