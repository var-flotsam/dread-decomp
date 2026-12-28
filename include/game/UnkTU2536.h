#pragma once

// UnkTU2536: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2536,
// 0x7100da56a4-0x7100da5fac). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkReflType;
struct UnkTUHeader;

void fn_7100da56a4();
extern char g_unk_71727bc228;
namespace SLinkType { enum class ELinkType : u32; }
template <> UnkReflType base::reflection::TypeObject<SLinkType::ELinkType, UnkReflType>::object asm("g_type_SLinkType_ELinkType");
extern UnkTUHeader g_unk_71727bc230 __attribute__((visibility("hidden")));
void fn_7100da5c70(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
