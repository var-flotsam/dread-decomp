#pragma once

// base::global::timeline::TLayers: a set of timeline layers. The engine reflects it as a flag set over a u32 with a
// bit per value of the reflected enum base::global::timeline::ELayer; InitStatics_TimelineLayerEnums (fn_710006ab40)
// registers the two. CCharClassGrabComponent's oAnimationLayers and CCharClassTimelineComponent's
// eLayerInFrustumToLaunchInRandomDelayPolicy hold one.
//
// src/reflection_types/ builds the flag set's descriptor and value operations from this definition
// (tools/gen_types.py, FLAGSET_HEADERS).
#include "types.h"

namespace base::global::timeline {

// Its constructors are not constexpr: the engine's own statics of it are guarded (NoLayers, AllLayers).
struct TLayers {
    u32 bits;
    TLayers() : bits(0) {}
    explicit TLayers(u32 bits) : bits(bits) {}
    bool operator==(const TLayers& other) const { return bits == other.bits; }
};

// The empty set and the set of all eight layers (ELayer has eight values, so the low byte of the empty set's bits,
// inverted), one guarded function-local static each. They are the reflected default values of
// CCharClassTimelineComponent's and CCharClassGrabComponent's TLayers fields (refl_GetEnumZero and refl_GetEnumNot8
// in base/reflection/ReflectedAttributes.h), and animation requests (CAnimationComponent_SendActionToTrack) take
// AllLayers() as their layer mask.
inline const TLayers& NoLayers() {
    static TLayers s_none asm("g_unk_7101d57cc8");
    return s_none;
}

inline const TLayers& AllLayers() {
    static TLayers s_all asm("g_unk_7101d57cb8") = TLayers(u8(~NoLayers().bits));
    return s_all;
}

}  // namespace base::global::timeline
