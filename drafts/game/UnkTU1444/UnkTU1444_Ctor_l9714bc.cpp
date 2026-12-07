// UnkTU1444: constructor of a class built on the fn_7100969000 base, with a 0x100-byte payload
// at +0xd0, cleared state and an empty array at +0x208. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU1130.h"
#include "game/UnkTU1440.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU376.h"
#include "types.h"

namespace {

template <u32 N>
struct UnkZeroBytes_l9714bc {
    u8 bytes[N];
    UnkZeroBytes_l9714bc() : bytes() {}
};

struct UnkCtorObject_l9714bc {
    void** vtable;
    u8 pad_0x8[0x88];
    void** field_0x90;
    u8 pad_0x98[4];
    u8 field_0x9c;
    u8 pad_0x9d[7];
    u8 field_0xa4;
    u8 pad_0xa5[3];
    UnkZeroBytes_l9714bc<13> field_0xa8;
    u8 pad_0xb5[3];
    UnkZeroBytes_l9714bc<13> field_0xb8;
    u8 pad_0xc5[3];
    u32 field_0xc8;
    u8 pad_0xcc[4];
    u8 payload[0x100];
    u8 field_0x1d0;
    u8 pad_0x1d1;
    u8 field_0x1d2;
    u8 pad_0x1d3;
    u8 field_0x1d4;
    u8 pad_0x1d5[3];
    UnkZeroBytes_l9714bc<46> field_0x1d8;
    u8 pad_0x206[2];
    base::global::CRntVector<u64> field_0x208;
};
static_assert(__builtin_offsetof(UnkCtorObject_l9714bc, field_0x208) == 0x208, "layout");
static_assert(__builtin_offsetof(UnkCtorObject_l9714bc, field_0xb8) == 0xb8, "layout");

}  // namespace

void fn_71009714bc(char* object, u32 arg) {
    auto* self = reinterpret_cast<UnkCtorObject_l9714bc*>(object);
    fn_7100969000(object, arg);
    self->field_0x9c = 0;
    self->field_0xa4 = 0;
    self->field_0xc8 = 0;
    new (&self->field_0xa8) UnkZeroBytes_l9714bc<13>();
    new (&self->field_0xb8) UnkZeroBytes_l9714bc<13>();
    self->vtable = g_unk_7101a853b8 + 2;
    self->field_0x90 = g_unk_7101a6bff8 + 2;
    fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(self->payload));
    self->field_0xc8 = 4;
    self->field_0x1d0 = 0;
    self->field_0x1d2 = 0;
    self->field_0x1d4 = 0;
    new (&self->field_0x1d8) UnkZeroBytes_l9714bc<46>();
    new (&self->field_0x208) base::global::CRntVector<u64>(0xf);
}
