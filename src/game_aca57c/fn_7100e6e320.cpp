// Move-assignment of a 0xc8-byte record: releases and takes over each string id (leaving the
// pool's empty string), assigns its string with its own storage out of line (fn_710007eaa0)
// and copies the plain values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

static inline void MoveId(UnkStrIdTwoStep* self, UnkStrIdTwoStep* other) {
    self->~UnkStrIdTwoStep();
    self->data = other->data;
    other->data = &g_string_pool->empty;
}

// A string (base::global::CRntString) with its own inline storage behind it.
struct UnkStrBuffer_e6e320 {
    u8 unk_0x0[0x88];
};

// Plain values copied as a whole.
struct UnkWords5_e6e320 {
    u32 field_0x0[5];
};

struct UnkRecordC8 {
    UnkStrIdTwoStep id_0x0;
    u64 field_0x8;
    UnkStrIdTwoStep id_0x10;
    UnkStrIdTwoStep id_0x18;
    UnkStrBuffer_e6e320 field_0x20;
    u32 field_0xa8;
    u32 field_0xac;
    UnkWords5_e6e320 field_0xb0;
};
static_assert(sizeof(UnkRecordC8) == 0xc8, "UnkRecordC8 layout");

UnkRecordC8* fn_7100e6e320(UnkRecordC8* self, UnkRecordC8* other) {
    MoveId(&self->id_0x0, &other->id_0x0);
    self->field_0x8 = other->field_0x8;
    MoveId(&self->id_0x10, &other->id_0x10);
    MoveId(&self->id_0x18, &other->id_0x18);
    CRntString_Assign(reinterpret_cast<base::global::CRntString*>(&self->field_0x20),
                  reinterpret_cast<const base::global::CRntString*>(&other->field_0x20));
    self->field_0xa8 = other->field_0xa8;
    self->field_0xac = other->field_0xac;
    self->field_0xb0 = other->field_0xb0;
    return self;
}
