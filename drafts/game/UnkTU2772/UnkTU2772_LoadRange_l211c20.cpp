// nn::atk unit 2772: loads every item of the id range a set id names, by the archive's kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkLoader.h"
#include "types.h"

struct UnkAtkIdRange {
    u32 first;
    u32 last;
    u64 field_0x8;

    UnkAtkIdRange() : first(0xffffffff), last(0xffffffff), field_0x8(0) {}
};

bool fn_7101206f40(UnkAtkArchive* archive, u32 id, UnkAtkIdRange* out);
s32 fn_7101206a60(UnkAtkArchive* archive);
bool fn_710121166c(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
bool fn_7101211880(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg, u32 set_id);

bool fn_7101211c20(UnkAtkLoader* self, u32 set_id, void* heap, u32 flags, void* arg) {
    UnkAtkIdRange range;
    if (!fn_7101206f40(self->archive, set_id, &range))
        return false;
    if (range.first != 0xffffffff) {
        switch (fn_7101206a60(self->archive)) {
        case 1:
            for (u32 id = range.first; id <= range.last; id++) {
                if (!fn_710121166c(self, id, heap, flags, arg))
                    return false;
            }
            break;
        case 3:
            for (u32 id = range.first; id <= range.last; id++) {
                if (!fn_7101211880(self, id, heap, flags, arg, set_id))
                    return false;
            }
            break;
        }
    }
    return true;
}
