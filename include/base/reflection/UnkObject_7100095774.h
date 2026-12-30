#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkReflValueElem_7100095acc.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflArgs_l095774.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

namespace base::reflection {
struct TypedValueRef;
}  // namespace base::reflection

// What the pointer at +0xb8 of UnkObject_7100095774 points to; fn_7100095774 calls its slot 0x10.
struct UnkObject_7100095774_0xb8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual base::reflection::UnkReflValue vf_0x10(const base::reflection::TypedValueRef* a,
                                                   const UnkReflArgs_l095774& args, u32 flags);
};

// The object fn_7100095774 and fn_71000958c8 take.
struct UnkObject_7100095774 {
    u8 pad_0x0[0xb8];
    UnkObject_7100095774_0xb8* field_0xb8;
    base::global::CRntVector<UnkReflValueElem_7100095acc> field_0xc0;
    base::reflection::UnkReflValue field_0xe8;
    base::global::CRntVector<void*> field_0x100;
};
static_assert(__builtin_offsetof(UnkObject_7100095774, field_0x100) == 0x100, "");
