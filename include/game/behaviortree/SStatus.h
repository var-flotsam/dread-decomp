#pragma once

#include "types.h"

// The status a behaviour-tree node reports, the reflected enum "behaviortree::SStatus::Enum" (its type object is
// g_unk_71726bc130, built by CBehaviorTree_InitStatics). Its names and values are the ones its value registration,
// fn_71003a9710, gives the enum type; four bytes, as the reflected members of this type lie (behaviortree::
// CBaseCondition's eReturnStatusSuccess and eReturnStatusFailed are 4 apart). The sources name the type in a
// namespace of SStatus's name with a 32-bit base (src/reflection_types/, tools/gen_types.py), so it is defined so here.
namespace behaviortree::SStatus {
enum class Enum : u32 {
    None = 0,
    Invalid = 1,
    Running = 2,
    Aborting = 3,
    Suspended = 4,
    Success = 5,
    Failed = 6,
    Aborted = 7,
    Count = 8,
};
}  // namespace behaviortree::SStatus
