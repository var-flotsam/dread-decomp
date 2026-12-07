// Unit 221: sets the billboard drawable up from its description (a transform, a size, a direction and a
// list of sources, one per entry), then builds each entry's buffers.
// Names and layouts are placeholders.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU221.h"
#include "types.h"

struct UnkBillboardSourceData {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 count;  // 0xc
};

struct UnkBillboardSourceNode {
    const UnkBillboardSourceData* data;  // 0x0
    UnkBillboardSourceNode* next;  // 0x8
};

struct UnkBillboardDesc {
    base::math::Matrix44 transform;  // 0x0
    base::math::Vector3 size;  // 0x40
    u8 pad_0x4c[4];
    const u64* field_0x50;
    const u64* field_0x58;
    u32 count;  // 0x60
    u8 pad_0x64[4];
    UnkBillboardSourceNode* sources;  // 0x68
    base::math::Vector3 direction;  // 0x70
};
static_assert(__builtin_offsetof(UnkBillboardDesc, direction) == 0x70, "UnkBillboardDesc layout");

struct UnkBillboardSetupEntry {
    void* buffer;  // 0x0
    u32 field_0x8;
    s32 field_0xc;
    u32 count;  // 0x10
    u8 pad_0x14[4];
    u64* slots;  // 0x18
    u32 field_0x20;
    u8 pad_0x24[4];

    UnkBillboardSetupEntry() : buffer(nullptr), field_0x8(0), field_0xc(-1), count(0), slots(nullptr), field_0x20(0) {}
};
static_assert(sizeof(UnkBillboardSetupEntry) == 0x28, "UnkBillboardSetupEntry layout");

struct UnkBillboardSetup {
    u64 field_0x0;
    u64 field_0x8;
    u8 pad_0x10[4];
    u32 count;  // 0x14
    UnkBillboardSetupEntry* entries;  // 0x18
    base::math::Vector3 direction;  // 0x20
    f32 length;  // 0x2c
    f32 position[3];  // 0x30
    base::math::Vector3 size;  // 0x3c
    f32 field_0x48[3];
    f32 halfSize[3];  // 0x54
    f32 field_0x60;
    base::math::Matrix44 transform;  // 0x64
    f32 field_0xa4[24];
    f32 color[4];  // 0x104
    u32 field_0x114[4];
    u32 flags;  // 0x124
};
static_assert(__builtin_offsetof(UnkBillboardSetup, transform) == 0x64, "UnkBillboardSetup layout");
static_assert(__builtin_offsetof(UnkBillboardSetup, flags) == 0x124, "UnkBillboardSetup layout");

static inline bool IsAwayFromZero(f32 v) {
    return v - 0.001f > 0.0f || v + 0.001f < 0.0f;
}

void fn_710019a684(UnkBillboardSetup* self, const UnkBillboardDesc* desc) {
    self->field_0x0 = 0;
    self->field_0x8 = 0;
    u32 count = desc->count;
    self->count = count;
    UnkBillboardSetupEntry* entries =
        static_cast<UnkBillboardSetupEntry*>(AllocateArray(count * sizeof(UnkBillboardSetupEntry), 0x1e));
    if (count != 0) {
        UnkBillboardSetupEntry* end = entries + count;
        for (UnkBillboardSetupEntry* e = entries; e != end; ++e) {
            new (e) UnkBillboardSetupEntry();
        }
    }
    self->entries = entries;

    self->direction = desc->direction;
    self->length = sqrtf(self->direction.x * self->direction.x + self->direction.y * self->direction.y +
                         self->direction.z * self->direction.z);
    self->position[0] = 0.0f;
    self->position[1] = 0.0f;
    self->position[2] = 0.0f;
    self->size.x = 0.0f;
    self->size.y = 0.0f;
    self->size.z = 0.0f;
    self->field_0x48[0] = 0.0f;
    self->field_0x48[1] = 0.0f;
    self->field_0x48[2] = 0.0f;
    self->halfSize[0] = 0.0f;
    self->halfSize[1] = 0.0f;
    self->halfSize[2] = 0.0f;
    self->field_0x60 = 0.0f;
    for (int i = 0; i < 16; i++) {
        self->transform.m[i] = 0.0f;
    }
    self->transform.m[0] = 1.0f;
    self->transform.m[5] = 1.0f;
    self->transform.m[10] = 1.0f;
    self->transform.m[15] = 1.0f;
    for (int i = 0; i < 24; i++) {
        self->field_0xa4[i] = 0.0f;
    }
    self->color[0] = 0.25f;
    self->color[1] = 0.25f;
    self->color[2] = 0.25f;
    self->color[3] = 1.0f;
    for (int i = 0; i < 4; i++) {
        self->field_0x114[i] = 0;
    }
    self->flags = 0;

    if (IsAwayFromZero(self->direction.x) || IsAwayFromZero(self->direction.y) ||
        IsAwayFromZero(self->direction.z)) {
        self->flags |= 4;
    } else {
        self->flags &= ~4u;
    }
    if (desc->field_0x50 != nullptr) {
        self->field_0x0 = *desc->field_0x50;
    }
    if (desc->field_0x58 != nullptr) {
        self->field_0x8 = *desc->field_0x58;
    }
    fn_710019ab0c(reinterpret_cast<UnkStruct_710019ab0c*>(self));

    UnkBillboardSourceNode* node = desc->sources;
    for (u64 i = 0; i < self->count; i++) {
        if (node == nullptr) {
            continue;
        }
        self->entries[i].field_0x20 = node->data->field_0x0;
        self->entries[i].field_0x8 = node->data->field_0x4;
        self->entries[i].field_0xc = node->data->field_0x8;
        u32 slotCount = node->data->count;
        self->entries[i].count = slotCount;
        self->entries[i].slots = static_cast<u64*>(AllocateArray(slotCount * sizeof(u64), 0x1e));
        self->entries[i].buffer = GetDefaultAllocator()->Allocate(slotCount * 12 * sizeof(f32), 8, 0x32);
        for (u64 j = 0; j < slotCount; j++) {
            self->entries[i].slots[j] = 0;
        }
        node = node->next;
    }

    self->position[0] = desc->transform.m[3];
    self->position[1] = desc->transform.m[7];
    self->position[2] = desc->transform.m[11];
    base::math::CopyMatrix(&self->transform, desc->transform);
    self->size = desc->size;
    self->halfSize[0] = self->size.x * 0.5f;
    self->halfSize[1] = self->size.y * 0.5f;
    self->halfSize[2] = self->size.z * 0.5f;
}
