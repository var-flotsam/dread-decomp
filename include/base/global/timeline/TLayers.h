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

}  // namespace base::global::timeline
