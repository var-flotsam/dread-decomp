// Unit 259: fills the active list of draw entries, either from the list of entries by pointer, making each one's sort
// code anew and sorting the list by it, or from every entry kept by value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkDrawGather259.h"
#include "game/UnkTU259.h"

void fn_71001cf790(UnkDrawGather259* self, bool fromSources) {
    self->activeCount = 0;
    if (fromSources) {
        const base::math::CVector3D* eye = &self->scene->view->eye;
        self->pack.kind = 2;
        self->pack.packer.kind = 2;
        for (u32 i = 0; i < self->sourceCount; ++i) {
            UnkGatherEntry259* entry = self->sources[i];
            if (entry->owner != nullptr && entry->code != 0)
                self->pack.Pack(entry, eye);
            self->active[self->activeCount++] = entry;
        }
        fn_71001d2984(reinterpret_cast<UnkSortOwner_l1d2984*>(self), 0, self->activeCount - 1);
    } else {
        for (u32 i = 0; i < self->entryCount; ++i)
            self->active[self->activeCount++] = &self->entries[i];
    }
}
