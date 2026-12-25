#pragma once

// CBlendSpaceResource: functions and globals of this translation unit that other files use (tools/tu_map.py unit 14,
// 0x710000928c-0x7100011758). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflValue.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkParseContext;
struct UnkVersionRegistry;
struct UnkFileReader;
bool fn_710000ccd8(UnkFileReader* self);
void* fn_710000ffd0();
// base::reflection's registry (0x1a8 bytes): the reflected types by 64-bit id.
extern UnkVersionRegistry* g_unk_7101d4c8d0;
extern char g_unk_7101d4c138[];
// Parses from a root node: fn_710000f850's result (nonzero on success).
s32 fn_710000f750(UnkParseContext* self, void* root);
const base::reflection::AttributeKey& fn_710000d120();
const base::reflection::CType* fn_7100010e58();  // An 8-byte type's getter.
extern const base::reflection::CType g_unk_7101d4cfb0 __attribute__((visibility("hidden")));
base::reflection::UnkReflValue fn_710000cf10(void* field, const base::reflection::AttributeKey& key, bool inherited);
bool fn_710000fbb0(base::global::CRntFile* file, u32 kind, base::reflection::UnkTypedRef* value, const base::global::CStrId* name);
