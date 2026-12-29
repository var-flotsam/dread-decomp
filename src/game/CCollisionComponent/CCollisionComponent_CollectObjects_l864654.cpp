// CCollisionComponent unit (tools/tu_map.py unit 1319): appends to `out` every object whose mask
// (vf_0x58) shares a bit with `mask`, skipping disabled objects unless `all` is set, and refreshing
// each flagged record through the container's vf_0x170 first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkCollisionContainer_l864374.h"
#include "types.h"

struct UnkCollisionContainer_l864654;
struct UnkCollisionShape_l864654;

void CCollisionComponent_CollectObjectsByMask(UnkCollisionContainer_l864654* container, u32 mask,
                   base::global::CRntVector<UnkCollisionShape_l864654*>* out, bool all) {
    auto* self = reinterpret_cast<UnkCollisionContainer_l864374*>(container);
    out->Reserve(self->recordCount);
    for (u64 i = 0; i < self->recordCount; ++i) {
        UnkCollisionRecord_l864374* record = &self->records[i];
        if (!all && !record->object->enabled)
            continue;
        if (!(record->object->vf_0x58() & mask))
            continue;
        if (record->dirty)
            self->vf_0x170(record, 0);
        UnkCollisionShape_l864654* object = reinterpret_cast<UnkCollisionShape_l864654*>(record->object);
        out->PushBack(object);
    }
}
