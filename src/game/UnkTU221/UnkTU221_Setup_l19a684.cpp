// Unit 221: sets the billboard drawable up from its description (a transform, a size, a direction and a
// list of sources, one per entry), then builds each entry's buffers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU221.h"
#include "game/UnkXformNode.h"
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
    base::math::Vector3 position;  // 0x30
    base::math::Vector3 size;  // 0x3c
    f32 field_0x48[3];
    base::math::Vector3 halfSize;  // 0x54
    f32 field_0x60;
    base::math::Matrix44 transform;  // 0x64
    f32 field_0xa4[24];
    f32 color[4];  // 0x104
    u32 field_0x114[4];
    u32 flags;  // 0x124
};
static_assert(__builtin_offsetof(UnkBillboardSetup, transform) == 0x64, "UnkBillboardSetup layout");
static_assert(__builtin_offsetof(UnkBillboardSetup, flags) == 0x124, "UnkBillboardSetup layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710019a684(UnkBillboardSetup* self, const UnkBillboardDesc* desc) {
    self->field_0x0 = 0;
    self->field_0x8 = 0;
    u32 count = desc->count;
    self->count = count;
    self->entries =
        new (AllocateArray(count * sizeof(UnkBillboardSetupEntry), 0x1e)) UnkBillboardSetupEntry[count];

    self->direction = desc->direction;
    self->length = sqrtf(self->direction.x * self->direction.x + self->direction.y * self->direction.y +
                         self->direction.z * self->direction.z);
    self->field_0x60 = 0.0f;
    for (int i = 0; i < 16; i++) {
        self->transform.m[i] = 0.0f;
    }
    self->transform.m[0] = 1.0f;
    self->transform.m[5] = 1.0f;
    self->transform.m[10] = 1.0f;
    self->transform.m[15] = 1.0f;
    self->position.x = 0.0f;
    self->position.y = 0.0f;
    self->position.z = 0.0f;
    self->size.x = 0.0f;
    self->size.y = 0.0f;
    self->size.z = 0.0f;
    self->field_0x48[0] = 0.0f;
    self->field_0x48[1] = 0.0f;
    self->field_0x48[2] = 0.0f;
    self->halfSize.x = 0.0f;
    self->halfSize.y = 0.0f;
    self->halfSize.z = 0.0f;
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

    if (UNK_CHANGED(self->direction.x, 0.0f) || UNK_CHANGED(self->direction.y, 0.0f) ||
        UNK_CHANGED(self->direction.z, 0.0f)) {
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

    self->position = base::math::Vector3(desc->transform.m[3], desc->transform.m[7], desc->transform.m[11]);
    base::math::CopyMatrix(&self->transform, desc->transform);
    self->size = desc->size;
    self->halfSize = base::math::Vector3(self->size.x * 0.5f, self->size.y * 0.5f, self->size.z * 0.5f);
}
