#include "types.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "reflected/CActorDef.h"
#include "base/reflection/CClass.h"

struct Unk0_710119dc88 {
    u8 pad_0x0[0x30];
    u32 field_0x30;  // 0x30
    u32 field_0x34;  // 0x34
};

struct Unk1_710119dc88 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x90];
    Unk0_710119dc88* field_0x98;  // 0x98
};

struct Unk5_710119dc88 {
    u8 pad_0x0[0x28];
    Unk1_710119dc88* field_0x28;  // 0x28
};

struct Unk2_710119dc88 {
    Unk5_710119dc88* field_0x0;  // 0x0
    u8 pad_0x8[4];
    u8 field_0xc;  // 0xc
    u8 pad_0xd[0xb];
};

struct Unk3_710119dc88 {
    Unk0_710119dc88* field_0x0;  // 0x0
    u8 pad_0x8[8];
    Unk2_710119dc88* field_0x10;  // 0x10
    u32 field_0x18;  // 0x18
    u8 pad_0x1c[0x34];
    Unk3_710119dc88* field_0x50;  // 0x50
};

struct Unk4_710119dc88 {
    u8 pad_0x0[0x10];
    Unk3_710119dc88** field_0x10;  // 0x10
    u32 field_0x18;  // 0x18
    u32 field_0x1c;  // 0x1c
};

static inline Unk2_710119dc88* FindEntry_710119dc88(Unk3_710119dc88* node, Unk5_710119dc88* actor) {
    Unk2_710119dc88* it = node->field_0x10;
    Unk2_710119dc88* end = it + node->field_0x18;
    for (; it != end; ++it) {
        if (it->field_0x0 == actor)
            return it;
    }
    return nullptr;
}

bool fn_710119dc88(Unk4_710119dc88* self, Unk5_710119dc88* actor, bool flag) {
    Unk1_710119dc88* def = actor->field_0x28;
    if (!def)
        return false;
    if (!fn_710009d50c(def->vf_0x0(), fn_7100254b14()))
        return false;
    if (self->field_0x18 == 0)
        return false;
    Unk0_710119dc88* key = def->field_0x98;
    u32 hash = key->field_0x30 ^ key->field_0x34;
    u32 index = hash % self->field_0x1c;
    Unk3_710119dc88** bucket = self->field_0x10 + index;
    if (!bucket)
        return false;
    Unk3_710119dc88* node = *bucket;
    for (;; node = node->field_0x50) {
        if (!node)
            return false;
        if (node->field_0x0 == key)
            break;
    }
    Unk2_710119dc88* e = FindEntry_710119dc88(node, actor);
    if (!e)
        return false;
    if (!flag)
        return true;
    return e->field_0xc != 0;
}
