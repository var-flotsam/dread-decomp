#pragma once

// UnkTU85: functions of this translation unit that other files call (tools/tu_map.py unit 85,
// 0x71000e6ce0-0x71000e8728). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkClassEntry;
struct UnkClassEntryContext;
struct UnkElem_0xb0;
struct UnkRecordB0_b44a1;
struct UnkReflField;
struct UnkReflFieldObject;
struct UnkReflValueArg;
struct UnkTunableFieldHandle;
struct UnkTunableReflValue;
struct UnkVersionEntry;

namespace base::reflection {
struct UnkReflTypedPtr;
}

// Whether the holder's bool attribute under the key fn_7100090910 is set; false for a null holder.
bool IsLinkAttributeSet(UnkVersionEntry* self);

// Gets the field's value.
bool ReadReflectedFieldIntoTypedRef(UnkReflField* field, const UnkReflFieldObject* obj, UnkReflValueArg* value);

// Sets the field's value.
bool SetReflectedFieldValue(UnkReflField* field, const UnkReflFieldObject* obj, UnkReflValueArg* value);

// Reads the field of `obj` into a value: through its accessor, or by converting the value at its offset.
UnkTunableReflValue fn_71000e76dc(UnkTunableFieldHandle* field, const base::reflection::UnkReflTypedPtr* obj);

void fn_71000e70c4(UnkRecordB0_b44a1* self);
bool fn_71000e6ce0(UnkVersionEntry* self, u16* major, u16* minor);
void fn_71000e6fd8(void* self, void* other);
bool fn_71000e7b5c(UnkClassEntry* entry, UnkClassEntryContext* context);
void fn_71000e82a8(UnkElem_0xb0*, void*);
