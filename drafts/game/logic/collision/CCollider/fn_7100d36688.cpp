#include "types.h"
#include "game/logic/collision/CCollider.h"

struct UnkBroadphaseObject_ld3678c;
void fn_7100d3678c(UnkBroadphaseObject_ld3678c* self, UnkBroadphaseObject_ld3678c* other);

struct Unk0_7100d36688 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u64 size, u32 align, u32 arg);
};

struct Unk3_7100d36688 {
    void* field_0x0;                // 0x0
    Unk3_7100d36688* field_0x8;  // 0x8
};

struct UnkList_7100d36688 {
    char* vtable;                         // 0x0
    u32 field_0x8;                        // 0x8
    Unk3_7100d36688* field_0x10;       // 0x10
    Unk3_7100d36688* field_0x18;       // 0x18
    Unk0_7100d36688* field_0x20;  // 0x20
    u32 field_0x28;                       // 0x28
};

struct Unk1_7100d36688 {
    char* vtable;                    // 0x0
    u8 pad_0x8[0x120];
    UnkList_7100d36688 field_0x128;  // 0x128
    u64 field_0x158;                 // 0x158
    u8 field_0x160;                  // 0x160
    u32 field_0x164;                 // 0x164
    void* field_0x168[];             // 0x168
};

static inline void UnkListPushBack(UnkList_7100d36688* list, void* const& value) {
    Unk3_7100d36688* node =
        static_cast<Unk3_7100d36688*>(list->field_0x20->vf_0x40(sizeof(Unk3_7100d36688), 8, list->field_0x28));
    if (node) {
        node->field_0x0 = value;
        node->field_0x8 = nullptr;
        if (list->field_0x8 == 0) {
            list->field_0x10 = node;
            list->field_0x18 = node;
            list->field_0x8++;
        } else {
            list->field_0x18->field_0x8 = node;
            node->field_0x8 = nullptr;
            list->field_0x18 = node;
            list->field_0x8++;
        }
    }
}

void fn_7100d36688(Unk1_7100d36688* self, Unk1_7100d36688* other) {
    fn_7100d3678c((UnkBroadphaseObject_ld3678c*)self, (UnkBroadphaseObject_ld3678c*)other);
    self->vtable = g_unk_7101aa85b0 + 0x10;

    // The list is copied node by node, not taken over.
    UnkList_7100d36688* list = &self->field_0x128;
    list->field_0x8 = 0;
    list->field_0x10 = nullptr;
    list->field_0x18 = nullptr;
    list->vtable = g_unk_7101aa8660 + 0x10;
    list->field_0x20 = other->field_0x128.field_0x20;
    list->field_0x28 = other->field_0x128.field_0x28;
    for (Unk3_7100d36688* node = other->field_0x128.field_0x10; node; node = node->field_0x8)
        UnkListPushBack(list, node->field_0x0);

    self->field_0x158 = other->field_0x158;
    self->field_0x160 = other->field_0x160;
    __builtin_memcpy(self->field_0x168, other->field_0x168, sizeof(void*) * other->field_0x164);
    self->field_0x164 = other->field_0x164;
    self->field_0x158 = 0;
    self->field_0x160 = 0;
}
