#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Which base class a behaviour-tree node was built as: the word behaviortree::CBehavior keeps at +0x28 (its
// `kind`). The type and its names are inferred; Mercury's reflection describes neither. Each constructor of the
// node hierarchy stores its own constant there after calling the one below it, so the last store, the most
// derived base's, is the one that stays: CBehavior's constructor (fn_7100394a88) stores 7, then CDecorator's
// (fn_71003a4c38) 2, CBaseCondition's (fn_71003944e8) 3, CBaseAction's (fn_7100393e68) 4 and CComposite's
// (fn_710039618c) 6. No constructor of a concrete node stores another value, nothing else is known to write the
// word, and no reader of it is known; no other value has a known setter, so none has an enumerator. The values
// are not used as behaviortree::SStatus::Enum's (reflected/behaviortree/SStatus/Enum.h): read so, a new condition
// would be Aborting and a new composite Failed; the tree carries a node's status in its arguments and its pending
// entries, never in this word.
namespace behaviortree {
enum class BehaviorKind : u32 {
    Decorator = 2,
    BaseCondition = 3,
    BaseAction = 4,
    Composite = 6,
    Behavior = 7,
};
}  // namespace behaviortree
