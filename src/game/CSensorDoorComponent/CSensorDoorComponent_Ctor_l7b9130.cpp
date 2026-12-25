// CSensorDoorComponent's unit: constructor of the component; base ctor, two vectors, a sub-object, two
// value holders, then the default values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CComponent.h"
#include "game/CSensorDoorComponent.h"
#include "types.h"

using base::math::CVector2D;

extern void* g_unk_7101a70c00[];

struct UnkSensorDoorDelegate_l7b9130 {
    void* object;
    void (*function)();
};

struct UnkSensorDoorHolder_l7b9130 {
    void** vtable;
    void* owner;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkSensorDoorDelegate_l7b9130 field_0x30;
    UnkSensorDoorDelegate_l7b9130 field_0x40;
    UnkSensorDoorDelegate_l7b9130 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkSensorDoorHolder_l7b9130) == 0x70, "holder size");

struct UnkSensorDoor_l7b9130 {
    void** vtable;
    u8 pad_0x8[0x40];
    CVector2D field_0x48;
    CVector2D field_0x50;
    void** field_0x58;
    u64 field_0x60;
    u64 field_0x68;
    u64 field_0x70;
    u32 field_0x78;
    u8 pad_0x7c[0x80];
    u32 field_0xfc;
    bool field_0x100;
    bool field_0x101;
    u8 pad_0x102[6];
    UnkSensorDoorHolder_l7b9130 holders[2];  // 0x108
    bool field_0x1e8;
    bool field_0x1e9;
    u8 pad_0x1ea[2];
    u32 field_0x1ec;
};
static_assert(__builtin_offsetof(UnkSensorDoor_l7b9130, holders) == 0x108, "layout");
static_assert(__builtin_offsetof(UnkSensorDoor_l7b9130, field_0x1ec) == 0x1ec, "layout");

static inline void InitHolder(UnkSensorDoorHolder_l7b9130* holder, u32 id) {
    holder->owner = nullptr;
    holder->id = id;
    holder->field_0x18 = 0;
    holder->field_0x20 = 0;
    holder->field_0x28 = 2;
    holder->field_0x2c = 1;
    holder->vtable = g_unk_7101a70c00 + 2;
    holder->field_0x30 = {nullptr, nullptr};
    holder->field_0x40 = {nullptr, nullptr};
    holder->field_0x50 = {nullptr, nullptr};
    holder->field_0x60 = 0;
    holder->field_0x68 = 0;
}

void fn_71007b9130(UnkStateObject* object) {
    fn_71010c4148(object);
    UnkSensorDoor_l7b9130* self = reinterpret_cast<UnkSensorDoor_l7b9130*>(object);
    self->vtable = reinterpret_cast<void**>(g_unk_7101a70a88 + 0x10);
    self->field_0x48.x = g_unk_7101647778.x;
    self->field_0x48.y = g_unk_7101647778.y;
    self->field_0x50.x = g_unk_7101647778.x;
    self->field_0x50.y = g_unk_7101647778.y;
    self->field_0x58 = reinterpret_cast<void**>(g_unk_7101a70cb0 + 0x10);
    self->field_0x60 = 0;
    self->field_0x68 = 0;
    self->field_0x70 = 0;
    self->field_0x78 = 0;
    self->field_0xfc = 0x7fffffff;
    self->field_0x100 = false;
    self->field_0x101 = false;
    InitHolder(&self->holders[0], 1);
    InitHolder(&self->holders[1], 2);
    self->field_0x1e8 = false;
    self->field_0x1e9 = false;
    self->field_0x1ec = 0;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
