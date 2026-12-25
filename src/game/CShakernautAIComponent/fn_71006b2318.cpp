// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkBvhTree.h"

struct Unk2_71006b2318 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    u32 field_0x8;  // 0x8

    void AddRef() { ++field_0x8; }
    void Release() {
        if (--field_0x8 == 0)
            vf_0x10();
    }
};

struct Unk3_71006b2318 {
    Unk2_71006b2318* field_0x0;  // 0x0

    Unk3_71006b2318(const Unk3_71006b2318& other) : field_0x0(nullptr) { *this = other; }
    ~Unk3_71006b2318() {
        if (field_0x0)
            field_0x0->Release();
    }
    Unk3_71006b2318& operator=(const Unk3_71006b2318& other) {
        Unk2_71006b2318* obj = other.field_0x0;
        if (obj != field_0x0) {
            if (obj)
                obj->AddRef();
            if (field_0x0)
                field_0x0->Release();
            field_0x0 = obj;
        }
        return *this;
    }
};

struct UnkElement_71006b2318 {
    base::math::CVector3D field_0x0;  // 0x0
    u32 field_0xc;  // 0xc
    u32 field_0x10;  // 0x10
    Unk3_71006b2318 field_0x18;  // 0x18

    UnkElement_71006b2318(const UnkElement_71006b2318& other)
        : field_0x0(other.field_0x0), field_0xc(other.field_0xc), field_0x10(other.field_0x10),
          field_0x18(other.field_0x18) {}
    void* operator new(decltype(sizeof(0)), void* where) { return where; }
};

struct Unk0_71006b2318 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u64 size, u32 align, u32 tag);
    virtual void vf_0x48(void* ptr);
};

struct UnkVector_71006b2318 {
    UnkElement_71006b2318* field_0x0;  // 0x0
    u32 field_0x8;  // 0x8
    u32 field_0xc;  // 0xc
    u8 pad_0x10[8];
    u32 field_0x18;  // 0x18
    Unk0_71006b2318* field_0x20;  // 0x20
};

// Grows the vector's storage to `capacity` elements: allocates, moves the elements over and frees the old block.
void fn_71006b2318(UnkVector_71006b2318* self, u32 capacity) {
    if (self->field_0xc >= capacity)
        return;
    UnkElement_71006b2318* data = static_cast<UnkElement_71006b2318*>(
        self->field_0x20->vf_0x40(static_cast<u64>(capacity) * sizeof(UnkElement_71006b2318), 8, self->field_0x18));
    if (self->field_0x0) {
        UnkElement_71006b2318* src = self->field_0x0;
        UnkElement_71006b2318* dst = data;
        for (u32 i = 0; i < self->field_0x8; ++i, ++src, ++dst) {
            new (dst) UnkElement_71006b2318(*src);
            src->~UnkElement_71006b2318();
        }
        self->field_0x20->vf_0x48(self->field_0x0);
    }
    self->field_0x0 = data;
    self->field_0xc = capacity;
}
