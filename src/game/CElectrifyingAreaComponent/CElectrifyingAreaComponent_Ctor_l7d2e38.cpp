// CElectrifyingAreaComponent unit: constructor; component base constructor, vtable, identity matrix,
// two empty containers, then the post-construction virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "game/CComponent.h"
#include "types.h"

struct UnkStateObject;
extern void* g_unk_7101a72010[];

struct UnkElectrifyingAreaBounds {
    f32 minX = 3.4028234664e+38f;
    f32 minY = 3.4028234664e+38f;
    f32 maxX = -3.4028234664e+38f;
    f32 maxY = -3.4028234664e+38f;
};

struct UnkElectrifyingAreaContainer {
    UnkElectrifyingAreaContainer() {}

    void* data = nullptr;
    u64 size = 0;
    u32 step = 10;
    bool field_0x14 = true;
    u32 flags = 7;
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 field_0x28 = 0;
    u16 field_0x2c = 0x100;
    UnkElectrifyingAreaBounds bounds;
    u32 field_0x40 = 0;
};

struct UnkElectrifyingAreaComponent {
    void** vtable;
    u8 pad_0x8[0x35];
    bool field_0x3d;
    base::math::Matrix44 transform;
    UnkElectrifyingAreaContainer field_0x80;
    UnkElectrifyingAreaContainer field_0xc8;
    u32 field_0x110;
};

static inline void SetIdentity(base::math::Matrix44* matrix) {
    *matrix = base::math::Matrix44{};
    matrix->m[15] = 1.0f;
    matrix->m[10] = 1.0f;
    matrix->m[5] = 1.0f;
    matrix->m[0] = 1.0f;
}

void fn_71007d2e38(UnkElectrifyingAreaComponent* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->field_0x3d = false;
    self->vtable = g_unk_7101a72010 + 2;
    SetIdentity(&self->transform);
    new (&self->field_0x80) UnkElectrifyingAreaContainer();
    new (&self->field_0xc8) UnkElectrifyingAreaContainer();
    self->field_0x110 = 0;
    reinterpret_cast<void (*)(UnkElectrifyingAreaComponent*)>(self->vtable[3])(self);
}
