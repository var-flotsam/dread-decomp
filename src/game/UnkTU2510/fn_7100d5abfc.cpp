// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkIter.h"
#include "game/UnkTU2510.h"
#include "game/UnkTrackedEntry.h"
#include "types.h"

struct UnkSet {
    void* vt;
    UnkTrackedEntry** slots;
    u32 count;

    UnkIter<UnkTrackedEntry*> begin() { return {slots}; }
    UnkIter<UnkTrackedEntry*> end() { return {slots + count}; }
    UnkIter<UnkTrackedEntry*> Find(const void* key) {
        for (UnkIter<UnkTrackedEntry*> it = begin(); it != end(); ++it)
            if (*it && (*it)->key == key)
                return it;
        return end();
    }
};
void fn_7100d5a9e4(UnkSet* self, UnkTrackedEntry** it);

void fn_7100d5abfc(void* owner, UnkStruct_7100861148_Collider* collider) {
    UnkSet* self = static_cast<UnkSet*>(owner);
    fn_7100d5a9e4(self, self->Find(collider).p);
}
