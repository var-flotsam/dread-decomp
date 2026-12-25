// Unit 259: gathers the draw entries whose mask meets the current one into the active list; when asked to, makes the
// sort code of each visible one anew first and sorts the list by it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkDrawGather259.h"
#include "game/UnkTU259.h"

void fn_71001ce2f0(UnkDrawGather259* self, bool repack) {
    self->activeCount = 0;
    if (repack) {
        const base::math::CVector3D* eye = &self->scene->view->eye;
        self->pack.packer.kind = self->pack.kind;
        for (u32 i = 0; i < self->entryCount; ++i) {
            UnkGatherEntry259* entry = &self->entries[i];
            if ((entry->mask & self->pack.mask) == 0)
                continue;
            if (entry->owner != nullptr) {
                if (!fn_7100196e80(reinterpret_cast<UnkRenderCmd_b0247*>(entry->owner)))
                    continue;
                if (entry->code != 0)
                    self->pack.Pack(entry, eye);
            }
            self->active[self->activeCount] = entry;
            ++self->activeCount;
        }
        fn_71001d2984(reinterpret_cast<UnkSortOwner_l1d2984*>(self), 0, self->activeCount - 1);
    } else {
        for (u32 i = 0; i < self->entryCount; ++i) {
            UnkGatherEntry259* entry = &self->entries[i];
            if ((entry->mask & self->pack.mask) != 0) {
                self->active[self->activeCount] = entry;
                ++self->activeCount;
            }
        }
    }
}
