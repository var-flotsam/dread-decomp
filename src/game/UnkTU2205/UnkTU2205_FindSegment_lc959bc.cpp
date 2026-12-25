// Unit 2205: finds the segment of an action's playback list that covers a given frame.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActionPlayback.h"
#include "types.h"

// A segment by the frames it covers.
struct UnkSegment_lc959bc {
    f32 start;
    f32 end;
    u8 pad_0x8[0x20];
};
static_assert(sizeof(UnkSegment_lc959bc) == 0x28, "UnkSegment_lc959bc layout");

static inline bool Covers(const UnkSegment_lc959bc& segment, f32 frame) {
    const f32 start = segment.start;
    const f32 end = segment.end;
    return start <= frame && end > frame;
}

struct UnkSegmentList_lc959bc {
    u8 pad_0x0[8];
    UnkSegment_lc959bc* entries;
    u32 count;
};

// The last segment that covers the frame; failing that, the last one when the frame is past the first's
// end, else the first one that starts at or after it (the end when none does).
UnkPlaybackSegment* fn_7100c959bc(UnkPlaybackSegmentList* self, f32 frame) {
    const auto* list = reinterpret_cast<const UnkSegmentList_lc959bc*>(self);
    u64 left = list->count;
    if (left == 0)
        return nullptr;
    UnkSegment_lc959bc* first = list->entries;
    UnkSegment_lc959bc* last = first + left;
    do {
        if (Covers(first[left - 1], frame))
            break;
    } while (--left != 0);
    if (&first[left] != first)
        return reinterpret_cast<UnkPlaybackSegment*>(&first[left - 1]);
    if (first->end <= frame)
        return reinterpret_cast<UnkPlaybackSegment*>(last - 1);
    UnkSegment_lc959bc* found = first;
    if (!(first->start >= frame)) {
        UnkSegment_lc959bc* p = first;
        do {
            found = p + 1;
            if (found == last)
                return reinterpret_cast<UnkPlaybackSegment*>(last);
            p = found;
        } while (!(found->start >= frame));
    }
    return reinterpret_cast<UnkPlaybackSegment*>(found);
}
