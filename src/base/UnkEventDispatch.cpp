// An event dispatch of unit 42 (tools/tu_map.py; no class hint, the unit's initialiser registers the
// enums EEventProps and TEventPropsFlags): sends an event's data to the listeners of a set whose flags
// the event's mask allows (fn_7100068bec).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkWalkVisit.h"
#include "types.h"

struct UnkEventListener;

// A run of listeners: the first and the number of them.
struct UnkEventRange {
    UnkWalkObject_ovb0274** first;
    s64 count;

    UnkEventRange(const UnkEventRange& other) : first(other.first), count(other.count) {}
};

struct UnkEventSet {
    UnkWalkObject_ovb0274** listeners;  // the listeners an event can start part-way through
    u8 pad_0x8[0x8];
    u32 count;
    u8 pad_0x14[0x64];
    UnkWalkObject_ovb0274** global;  // +0x78: listeners every event reaches
    u32 global_count;
};

// The listeners of `set` from `first` to the end (fn_7100069a04).
UnkEventRange MakeEntryRangeFromPositionToTableEnd(UnkEventSet* set, UnkEventListener** first);

struct UnkEventDispatch {
    UnkEventSet* set;
    UnkWalkCallArgs_ovb0274 data;   // the event's data
    UnkWalkObject_ovb0274** first;  // where the set's own listeners start
    u8 flags;  // 1: reach the set's listeners; 8: the global ones
    u8 pad_0x21[0x3];
    u8 mask;  // the kinds the event is for
    u8 pad_0x25[0x3];
    bool enabled;
};

// The low byte of a listener's flags is the kinds of event it listens to; its vtable slot 0x18 receives the event.
static inline void Send(UnkEventDispatch* self, UnkWalkObject_ovb0274* listener, u8 pass) {
    if (self->enabled && (self->flags & pass) && (reinterpret_cast<const u8&>(listener->flags) & (u8)~self->mask) == 0)
        listener->vf_0x18(self->data);
}

// Sends the event to the set's listeners from `first` on (those without 0x100) and to the global ones;
// with `exclusive`, listeners with 0x200 are skipped in both passes.
void fn_7100068bec(UnkEventDispatch* self, bool exclusive) {
    UnkEventSet* set = self->set;
    if (!set)
        return;
    if (set->count) {
        UnkEventRange range =
            MakeEntryRangeFromPositionToTableEnd(set, reinterpret_cast<UnkEventListener**>(self->first));
        for (UnkWalkObject_ovb0274 **it = range.first, **end = range.first + range.count; it != end; ++it) {
            UnkWalkObject_ovb0274* listener = *it;
            if (listener->flags & 0x100)
                continue;
            if (exclusive && (listener->flags & 0x200))
                continue;
            Send(self, listener, 1);
        }
        set = self->set;
        if (!set)
            return;
    }
    for (UnkWalkObject_ovb0274 **it = set->global, **end = set->global + set->global_count; it != end; ++it) {
        if (exclusive && ((*it)->flags & 0x200))
            continue;
        Send(self, *it, 8);
    }
}
