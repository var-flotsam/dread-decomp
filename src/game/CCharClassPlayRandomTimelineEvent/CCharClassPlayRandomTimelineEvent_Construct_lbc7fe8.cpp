// CCharClassPlayRandomTimelineEvent's unit (tools/tu_map.py, unit 1828): the event's constructor: the
// timeline event base (fn_7100067ea4), the vtable, then each string id empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkPlayRandomTimelineEvent.h"
#include "game/UnkTimelineEventParams_lbc844c.h"
#include "types.h"

using base::global::CStrId;

extern char g_unk_7101aa16a8[];

static_assert(__builtin_offsetof(UnkPlayRandomTimelineEvent, params) == 0xc, "layout");
static_assert(__builtin_offsetof(UnkPlayRandomTimelineEvent, sName0) == 0x20, "layout");

// An empty id, creating the pool first when there is none.
static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

void fn_7100bc7fe8(UnkPlayRandomTimelineEvent* self) {
    fn_7100067ea4(self);
    self->vtable = reinterpret_cast<void**>(g_unk_7101aa16a8 + 0x10);
    MakeEmpty(&self->sName0);
    MakeEmpty(&self->sName1);
    MakeEmpty(&self->sName2);
    MakeEmpty(&self->sName3);
    MakeEmpty(&self->sName4);
    MakeEmpty(&self->sName5);
    MakeEmpty(&self->sName6);
    MakeEmpty(&self->sName7);
}
