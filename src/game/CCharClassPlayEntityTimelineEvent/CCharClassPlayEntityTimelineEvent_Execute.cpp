// CCharClassPlayEntityTimelineEvent (unit 1826 of tools/tu_map.py, the name from reflection): when
// both of the event's string ids are set (the entity at +0x10, the timeline at +0x18), finds the
// entity in the game manager by the first id's hash and plays the timeline on it
// (fn_7100d7c828, by the second id's hash).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkWeakTarget;

struct UnkPlayEntityTimelineEvent {
    u8 unk_0x0[0x10];
    base::global::StringPoolEntry* entity;
    base::global::StringPoolEntry* timeline;
};

void CCharClassPlayEntityTimelineEvent_FindEntityAndPlayTimeline(UnkPlayEntityTimelineEvent* self) {
    base::global::StringPoolEntry* entity_name = self->entity;
    base::global::StringPoolEntry* empty = &g_string_pool->empty;
    if (entity_name == empty || self->timeline == empty)
        return;
    UnkGameManager* manager = g_unk_7101d47310;
    u64 key;
    alignas(8) u32 flags;
    u32 flags_value = g_unk_71727bebb8;
    key = entity_name->Key();
    flags = flags_value;
    UnkWeakTarget* target = fn_7100debbc8(manager, &key, &flags);
    if (!target)
        return;
    key = self->timeline->Key();
    fn_7100d7c828(reinterpret_cast<UnkActor*>(target), &key, false);
}
