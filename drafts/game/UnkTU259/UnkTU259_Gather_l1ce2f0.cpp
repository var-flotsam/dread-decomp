// Unit 259: gathers the inline draw entries whose mask bits overlap the current mask into the active
// list, optionally repacking each visible entry's code from its (transformed) position first.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkTU258.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkPackKind_ovb0262k {
    u8 pad_0x0[8];
    u32 kind;  // 0x8
};

struct UnkPackSource_ovb0262k {
    u8 pad_0x0[0x40];
    u32 bits;  // 0x40
};

struct UnkPackContext_ovb0262k {
    u8 pad_0x0[0x1c];
    u32 count;  // 0x1c
    u8 pad_0x20[0x370];
    UnkPackSource_ovb0262k* source;  // 0x390
    u8 pad_0x398[0xc];
    u16 field_0x3a4;
};

u32 fn_7100168f30(UnkPackKind_ovb0262k* self, u32 argument, u32 value, UnkPackContext_ovb0262k* context,
                  void* unused, const CVector3D* a, const CVector3D* b, f32 scale);  // the definition lacks the float the caller passes in s0
char* fn_710016998c(char* p0);

struct UnkGatherShape_l1ce2f0 {
    u8 pad_0x0[0x48];
    Vector3 pos;  // 0x48
    u8 pad_0x54[0xc];
    f32 radius;  // 0x60
};

struct UnkGatherOwner_l1ce2f0 {
    UnkGatherShape_l1ce2f0* shape;  // 0x0
    u8 pad_0x8[0x10];
    u32 value;  // 0x18
};

struct UnkGatherEntry_l1ce2f0 {
    u8 pad_0x0[0x10];
    u32 mask;  // 0x10
    u8 pad_0x14[4];
    UnkGatherOwner_l1ce2f0* owner;     // 0x18
    UnkPackContext_ovb0262k* context;  // 0x20
    u32 code;                          // 0x28
    u8 pad_0x2c[4];
    const UnkMat4f* matrix;  // 0x30
    u8 pad_0x38[0x18];
};
static_assert(sizeof(UnkGatherEntry_l1ce2f0) == 0x50, "layout");

struct UnkGatherView_l1ce2f0 {
    u8 pad_0x0[0xa0];
    CVector3D eye;  // 0xa0
};

struct UnkGatherScene_l1ce2f0 {
    u8 pad_0x0[0x170];
    UnkGatherView_l1ce2f0* view;  // 0x170
};

struct UnkGatherArgs_l1ce2f0 {
    char data[0x28];
};

struct UnkGatherPack_l1ce2f0 {
    u32 kind;  // 0x0
    u8 pad_0x4[4];
    UnkPackKind_ovb0262k packer;  // 0x8
    u8 pad_0x14[4];
    u32 mask;  // 0x18
};

struct UnkGatherer_l1ce2f0 {
    u8 pad_0x0[0x30];
    UnkGatherScene_l1ce2f0* scene;  // 0x30
    u8 pad_0x38[0xf0];
    UnkGatherEntry_l1ce2f0 entries[0x2000];  // 0x128
    u32 entryCount;                          // 0xa0128
    u8 pad_0xa012c[0x20014];
    UnkGatherEntry_l1ce2f0* active[0x2000];  // 0xc0140
    u32 activeCount;                          // 0xd0140
    u8 pad_0xd0144[0x30aa83c];
    UnkGatherPack_l1ce2f0 pack;  // 0x317a980
};
static_assert(__builtin_offsetof(UnkGatherer_l1ce2f0, entryCount) == 0xa0128, "layout");
static_assert(__builtin_offsetof(UnkGatherer_l1ce2f0, activeCount) == 0xd0140, "layout");
static_assert(__builtin_offsetof(UnkGatherer_l1ce2f0, pack) == 0x317a980, "layout");

void fn_71001d2984(UnkGatherer_l1ce2f0* self, u32 first, s32 last);

struct UnkRenderTargetA1;

// The caller (fn_71001cde84.cpp) declares the flag as s32; the code tests only bit 0 (a bool).
void fn_71001ce2f0(UnkRenderTargetA1* target, bool repack) {
    UnkGatherer_l1ce2f0* self = reinterpret_cast<UnkGatherer_l1ce2f0*>(target);
    UnkGatherPack_l1ce2f0* pack = &self->pack;
    self->activeCount = 0;
    if (!repack) {
        for (u32 i = 0; i < self->entryCount; ++i) {
            UnkGatherEntry_l1ce2f0* entry = &self->entries[i];
            if (entry->mask & pack->mask) {
                self->active[self->activeCount] = entry;
                self->activeCount++;
            }
        }
        return;
    }

    const CVector3D* eye = &self->scene->view->eye;
    pack->packer.kind = pack->kind;
    for (u32 i = 0; i < self->entryCount; ++i) {
        UnkGatherEntry_l1ce2f0* entry = &self->entries[i];
        if (!(entry->mask & pack->mask))
            continue;
        if (entry->owner != nullptr) {
            if (!fn_7100196e80(reinterpret_cast<UnkRenderCmd_b0247*>(entry->owner)))
                continue;
            if (entry->code != 0) {
                UnkGatherShape_l1ce2f0* shape = entry->owner->shape;
                Vector3 pos = shape->pos;
                f32 radius = shape->radius;
                if (entry->matrix != nullptr)
                    pos = TransformPointByMatrixWithPerspectiveDivide(entry->matrix, &pos);
                UnkGatherArgs_l1ce2f0 args;
                fn_710016998c(args.data);
                entry->code = fn_7100168f30(&pack->packer, pack->mask, entry->owner->value, entry->context, &args,
                                            reinterpret_cast<const CVector3D*>(&pos), eye, radius);
            }
        }
        self->active[self->activeCount] = entry;
        self->activeCount++;
    }
    fn_71001d2984(self, 0, self->activeCount - 1);
}
