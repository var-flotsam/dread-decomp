#pragma once

// The draw entry lists of the graphics system (unit 259) as fn_71001ce2f0 and fn_71001cf790 fill them: the entries
// kept by value, the list of entries by pointer, the active list both fill, and the pack that makes sort codes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkTU258.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkPackKind_ovb0262k;
struct UnkPackContext_ovb0262k;
struct UnkSortOwner_l1d2984;

// Packs a sort code from the two positions. The radius is not read.
u32 fn_7100168f30(UnkPackKind_ovb0262k* self, u32 argument, u32 value, UnkPackContext_ovb0262k* context, void* unused,
                  const base::math::CVector3D* a, f32 radius, const base::math::CVector3D* b);
char* fn_710016998c(char* p0);
void fn_71001d2984(UnkSortOwner_l1d2984* self, s32 lo, s32 hi);

struct UnkGatherShape259 {
    u8 pad_0x0[0x48];
    base::math::Vector3 pos;  // 0x48
    u8 pad_0x54[0xc];
    f32 radius;  // 0x60
};

struct UnkGatherOwner259 {
    UnkGatherShape259* shape;  // 0x0
    u8 pad_0x8[0x10];
    u32 value;  // 0x18
};

struct UnkGatherEntry259 {
    u8 pad_0x0[0x10];
    u32 mask;  // 0x10
    u8 pad_0x14[4];
    UnkGatherOwner259* owner;          // 0x18
    UnkPackContext_ovb0262k* context;  // 0x20
    u32 code;                          // 0x28
    u8 pad_0x2c[4];
    const UnkMat4f* matrix;  // 0x30
    u8 pad_0x38[0x18];
};
static_assert(sizeof(UnkGatherEntry259) == 0x50, "layout");

struct UnkGatherView259 {
    u8 pad_0x0[0xa0];
    base::math::CVector3D eye;  // 0xa0
};

struct UnkGatherScene259 {
    u8 pad_0x0[0x170];
    UnkGatherView259* view;  // 0x170
};

struct UnkGatherPacker259 {
    u8 pad_0x0[8];
    u32 kind;  // 0x8
    u8 pad_0xc[4];
};

struct UnkGatherPackArgs259 {
    char data[0x28];

    UnkGatherPackArgs259() { fn_710016998c(data); }
};

struct UnkGatherPack259 {
    u32 kind;  // 0x0
    u8 pad_0x4[4];
    UnkGatherPacker259 packer;  // 0x8
    u32 mask;                   // 0x18

    // Makes the entry's sort code from its place, moved by its matrix when it has one.
    void Pack(UnkGatherEntry259* entry, const base::math::CVector3D* eye) {
        const UnkGatherShape259* shape = entry->owner->shape;
        base::math::Vector3 pos = shape->pos;
        const f32 radius = shape->radius;
        if (entry->matrix != nullptr)
            pos = TransformPointByMatrixWithPerspectiveDivide(entry->matrix, &pos);
        UnkGatherPackArgs259 args;
        entry->code = fn_7100168f30(reinterpret_cast<UnkPackKind_ovb0262k*>(&packer), mask, entry->owner->value,
                                    entry->context, &args, reinterpret_cast<const base::math::CVector3D*>(&pos), radius,
                                    eye);
    }
};

struct UnkDrawGather259 {
    u8 pad_0x0[0x30];
    UnkGatherScene259* scene;  // 0x30
    u8 pad_0x38[0xf0];
    UnkGatherEntry259 entries[0x2000];  // 0x128
    u32 entryCount;                     // 0xa0128
    u8 pad_0xa012c[0x1000c];
    UnkGatherEntry259* sources[0x2000];  // 0xb0138
    u32 sourceCount;                     // 0xc0138
    u8 pad_0xc013c[4];
    UnkGatherEntry259* active[0x2000];  // 0xc0140
    u32 activeCount;                    // 0xd0140
    u8 pad_0xd0144[0x30aa83c];
    UnkGatherPack259 pack;  // 0x317a980
};
static_assert(__builtin_offsetof(UnkDrawGather259, entryCount) == 0xa0128, "layout");
static_assert(__builtin_offsetof(UnkDrawGather259, sourceCount) == 0xc0138, "layout");
static_assert(__builtin_offsetof(UnkDrawGather259, activeCount) == 0xd0140, "layout");
static_assert(__builtin_offsetof(UnkDrawGather259, pack) == 0x317a980, "layout");
