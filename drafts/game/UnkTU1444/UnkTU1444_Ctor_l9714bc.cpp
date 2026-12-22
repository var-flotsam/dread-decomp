// UnkTU1444: constructor of a class built on the fn_7100969000 base, with a member at +0x90 that
// holds a 0x100-byte payload, cleared state and an empty array at +0x208. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU1130.h"
#include "game/UnkTU1440.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU376.h"
#include "types.h"

namespace {

struct UnkPayloadMember_l9714bc {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc = 0;
    u8 pad_0xd[7];
    u8 field_0x14 = 0;
    u8 pad_0x15[3];
    u8 field_0x18[13] = {};
    u8 pad_0x25[3];
    u8 field_0x28[13] = {};
    u8 pad_0x35[3];
    u32 field_0x38 = 0;
    u8 pad_0x3c[4];
    u8 payload[0x100];

    UnkPayloadMember_l9714bc() : vtable(g_unk_7101a6bff8 + 2) {
        fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(payload));
        field_0x38 = 4;
    }
};

struct UnkCtorObject_l9714bc {
    void** vtable;
    u8 pad_0x8[0x88];
    UnkPayloadMember_l9714bc field_0x90;
    u8 field_0x1d0;
    u8 pad_0x1d1;
    u8 field_0x1d2;
    u8 pad_0x1d3;
    u8 field_0x1d4;
    u8 pad_0x1d5[3];
    u8 field_0x1d8[46];
    u8 pad_0x206[2];
    base::global::CRntVector<u64> field_0x208;
};
static_assert(__builtin_offsetof(UnkCtorObject_l9714bc, field_0x208) == 0x208, "layout");
static_assert(__builtin_offsetof(UnkCtorObject_l9714bc, field_0x1d0) == 0x1d0, "layout");

}  // namespace

void fn_71009714bc(void* object, u32 kind) {
    auto* self = static_cast<UnkCtorObject_l9714bc*>(object);
    fn_7100969000(static_cast<char*>(object), kind);
    self->vtable = g_unk_7101a853b8 + 2;
    new (&self->field_0x90) UnkPayloadMember_l9714bc();
    self->field_0x1d0 = 0;
    self->field_0x1d2 = 0;
    self->field_0x1d4 = 0;
    __builtin_memset(self->field_0x1d8, 0, sizeof(self->field_0x1d8));
    new (&self->field_0x208) base::global::CRntVector<u64>(0xf);
}
