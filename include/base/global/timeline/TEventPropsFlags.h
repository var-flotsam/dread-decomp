// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// TEventPropsFlags: the flag set of a timeline event's properties (base::global::timeline::CEvent's `props`).
// The engine reflects it under this name, with no namespace, as a flag set over a u32
// (RegisterEEventPropsAndTEventPropsFlagsTypes, 0x710006a210: its two converters pair it with the reflected u32).
// It keeps one bit per value of the reflected enum EEventProps, whose names fn_7100069a34 registers: Layer_0 to
// Layer_7 (values 0 to 7, the low byte), Discardable (8, bit 0x100) and DiscardableOnSync (9, bit 0x200).
//
// src/reflection_types/ builds the flag set's descriptor and value operations from this definition
// (tools/gen_types.py, FLAGSET_HEADERS).
#include "types.h"

struct TEventPropsFlags {
    u32 bits = 0;
    bool operator==(const TEventPropsFlags& other) const { return bits == other.bits; }
};
