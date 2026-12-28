// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/logic/collision/CPolygonCollectionShape.h"

struct Unk4_710066cb5c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 field_0x8; // 0x8
};

struct Unk5_710066cb5c {
    Unk4_710066cb5c* field_0x0; // 0x0

    void Release() {
        if (auto* held = field_0x0; held && --held->field_0x8 == 0)
            held->vf_0x10();
    }

    Unk5_710066cb5c& operator=(const Unk5_710066cb5c& other) {
        Unk4_710066cb5c* obj = other.field_0x0;
        if (obj != field_0x0) {
            if (obj)
                ++obj->field_0x8;
            Release();
            field_0x0 = obj;
        }
        return *this;
    }
};

struct Unk3_710066cb5c {
    Unk5_710066cb5c field_0x0; // 0x0
    Unk3_710066cb5c* field_0x8; // 0x8
};

struct Unk0_710066cb5c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u64 size, u32 align, u32 arg);
    virtual void vf_0x48(void* ptr);
};

struct Unk2_710066cb5c {
    void** vtable; // 0x0
    u32 field_0x8; // 0x8
    Unk3_710066cb5c* field_0x10; // 0x10
    Unk3_710066cb5c* field_0x18; // 0x18
    Unk0_710066cb5c* field_0x20; // 0x20
    u32 field_0x28; // 0x28

    void Clear() {
        for (Unk3_710066cb5c* n = field_0x10; n;) {
            Unk3_710066cb5c* next = n->field_0x8;
            n->field_0x0.Release();
            field_0x20->vf_0x48(n);
            n = next;
        }
        field_0x8 = 0;
        field_0x10 = nullptr;
        field_0x18 = nullptr;
    }

    void PushBack(const Unk5_710066cb5c& value) {
        Unk3_710066cb5c* node = static_cast<Unk3_710066cb5c*>(field_0x20->vf_0x40(sizeof(Unk3_710066cb5c), 8, field_0x28));
        if (!node)
            return;
        node->field_0x0.field_0x0 = nullptr;
        node->field_0x0 = value;
        node->field_0x8 = nullptr;
        if (field_0x8 == 0) {
            field_0x10 = node;
            field_0x18 = node;
        } else {
            field_0x18->field_0x8 = node;
            node->field_0x8 = nullptr;
            field_0x18 = node;
        }
        ++field_0x8;
    }

    Unk2_710066cb5c& operator=(const Unk2_710066cb5c& other) {
        if (this != &other) {
            Clear();
            for (Unk3_710066cb5c* n = other.field_0x10; n; n = n->field_0x8)
                PushBack(n->field_0x0);
        }
        return *this;
    }
};

struct UnkAssigned_710066cb5c {
    void* field_0x0; // 0x0
};

struct UnkRodotukSuckAttack_710066cb5c {
    void** vtable; // 0x0
    u64 field_0x8; // 0x8
    u64 field_0x10; // 0x10
    u64 field_0x18; // 0x18
    u64 field_0x20; // 0x20
    Unk2_710066cb5c field_0x28; // 0x28
    u64 field_0x58; // 0x58
    u64 field_0x60; // 0x60
    u16 field_0x68; // 0x68
    UnkAssigned_710066cb5c field_0x70; // 0x70
};

// Copy assignment: the plain members, the reference list (emptied, then refilled with copies of the
// other list's references) and the object at 0x70. The plain members are read before they are stored
// because the original copies them as two blocks (0x8 to 0x27, 0x58 to 0x69); a struct for each block,
// assigned whole, does not give its code yet, so the blocks' types are still to find.
UnkRodotukSuckAttack_710066cb5c* fn_710066cb5c(UnkRodotukSuckAttack_710066cb5c* self, const UnkRodotukSuckAttack_710066cb5c* other) {
    u64 a = other->field_0x8;
    u64 b = other->field_0x10;
    u64 c = other->field_0x18;
    u64 d = other->field_0x20;
    self->field_0x18 = c;
    self->field_0x20 = d;
    self->field_0x8 = a;
    self->field_0x10 = b;
    self->field_0x28 = other->field_0x28;
    u64 e = other->field_0x58;
    u64 f = other->field_0x60;
    u16 g = other->field_0x68;
    self->field_0x68 = g;
    self->field_0x58 = e;
    self->field_0x60 = f;
    fn_7100d62ca8(&self->field_0x70, &other->field_0x70);
    return self;
}
