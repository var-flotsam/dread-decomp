// Inferred names, layouts and comments are unchecked unless marked.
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

struct TLayers {
    u32 bits = 0;
    bool operator==(const TLayers& other) const { return bits == other.bits; }
};

// A set holding `bits`. Not constexpr: the engine's own statics of the type are initialised at run time, so guarded
// (NoLayers, AllLayers).
inline TLayers MakeLayers(u32 bits) {
    TLayers layers;
    layers.bits = bits;
    return layers;
}

// The empty set and the set of all eight layers (ELayer has eight values, so the low byte of the empty set's bits,
// inverted), one guarded function-local static each. The type comes from reflection: these are the two reflected
// TLayers defaults, of CCharClassTimelineComponent's and CCharClassGrabComponent's fields (their refl_AddFields in
// src/reflection/, tools/refl_attrs.py's KNOWN_ENUM_STATICS). The names NoLayers and AllLayers (and MakeLayers) are
// inferred. Animation requests (CAnimationComponent_SendActionToTrack) take AllLayers() as their layer mask.
inline const TLayers& NoLayers() {
    static TLayers s_none asm("g_unk_7101d57cc8") = MakeLayers(0);
    return s_none;
}

inline const TLayers& AllLayers() {
    static TLayers s_all asm("g_unk_7101d57cb8") = MakeLayers(u8(~NoLayers().bits));
    return s_all;
}

}  // namespace base::global::timeline
