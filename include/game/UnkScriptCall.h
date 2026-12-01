#pragma once

// The script call helper defined in game_aca57c/fn_7100dfb758.cpp. One declaration: include this instead
// of declaring it. Names and layouts are placeholders.
#include "types.h"

namespace unk_prop_bag {
struct UnkPropBag;  // game_s7/UnkPropBagS7.h
}  // namespace unk_prop_bag

// Calls the script function `name` with the arguments `fmt` describes and reads its results into `results`;
// true when the call ran and returned them.
bool CallScriptFunctionByName(unk_prop_bag::UnkPropBag* results, const char* name, const char* fmt, ...);
