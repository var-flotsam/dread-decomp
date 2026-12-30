#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedClass.h"
#include "types.h"

// An object with a reflected object at +0x28 and a string id's pool entry at +0x30: the second argument of
// fn_71008fc748 and fn_71008fc90c, and what their first holds at +0x30.
struct UnkObject_71008fc748 {
    u8 pad_0x0[0x28];
    base::reflection::ReflectedObject* field_0x28;
    base::global::StringPoolEntry* field_0x30;

    // The entry's string, counting the read.
    const base::global::CRntString& String_0x30() {
        ++field_0x30->reads;
        return field_0x30->string;
    }
};
