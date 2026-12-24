#pragma once

// UnkTU36: functions and globals of this translation unit that other files use (tools/tu_map.py unit 36,
// 0x710002a028-0x710002d964). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

namespace nn { class Result; }
struct UnkUnit36Static;
struct UnkStateMachine_710002c1b0;
extern UnkStateMachine_710002c1b0 g_unk_7101a19948;
UnkUnit36Static* fn_710002cc34();
nn::Result fn_710002d320(UnkUnit36Static* self);  // the last call's result
void fn_710002ccfc(UnkUnit36Static* self, void* slot);
namespace nn::os {
struct EventType;
}
struct UnkUnit36Object;
void fn_710002d3e0(UnkUnit36Object* self, nn::os::EventType* done);  // src/base/UnkUnit36.cpp
namespace gameeditor { enum class EEditorModeDataFlow : s32; }
template <> base::reflection::CType base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object asm("g_type_gameeditor_EEditorModeDataFlow");
