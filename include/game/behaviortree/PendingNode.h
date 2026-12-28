#pragma once

// behaviortree::PendingNode (inferred name; no reflection type, RTTI or string names it): an entry of a behaviour
// tree's list of nodes to be run (behaviortree::CBehaviorTree's `pending_nodes`): 0x18 bytes, then the list's own
// link. Running a node (fn_71003aab64) adds one, a node's report (fn_71003aac0c) replaces its entry, an abort
// (fn_71003aad48) takes it out when the node has not started and replaces it with an Aborting one when it has, and
// the tree's step (fn_71003aa8e0) takes the first off, advances its node and puts it back last if it goes on.
// Also what spells the lists of nodes, base::global::CPooledList<...>, as members.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CPooledList.h"
#include "types.h"

namespace behaviortree {

class CBehavior;

struct PendingNode {
    virtual ~PendingNode();
    u32 status;       // 0x8: the status the node is stepped from, a behaviortree::SStatus::Enum
    CBehavior* node;  // 0x10
};
static_assert(sizeof(PendingNode) == 0x18, "behaviortree::PendingNode layout");

}  // namespace behaviortree
