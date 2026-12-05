// Unit 2669 of tools/tu_map.py (0x710109d670-0x710109e534, no class hint): a chained hash map
// (base/UnkChainedMap.h) followed by the block pool its nodes come from (base/UnkCloneHelpers.h).
// The constructor builds both and sizes them to 11 buckets and 256 nodes; the game manager's
// constructors build several. Names are placeholders.
#include <new>

#include "base/UnkChainedMap.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkPooledChainedMap.h"
#include "game/UnkTU2669.h"

void fn_710109d810(UnkPooledChainedMap* self) {
    new (&self->map) UnkChainedMap();
    self->pool.Init();
    self->pool.used_blocks = 0;
    self->pool.ignore_frees = false;
    fn_710109e290(self, 0xb, 0x100);
}
