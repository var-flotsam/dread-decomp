// CCharClassSoundProofTriggerComponent's unit (tools/tu_map.py, unit 1544): the trigger's links to actors,
// resolved on first use as src/game/CActor/UnkLinkVectorEqual_b54.cpp does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CGameLink.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct CActor;
// A link resolved on first use, as src/game/CActor/UnkLinkVectorEqual_b54.cpp has it.
struct UnkLink_ovb0130;

static inline CActor* Target(CGameLink<CActor>& link) {
    if (link.state == 1) {
        {
            UnkRefPtr fresh = fn_710023b580(&link.path);
            fn_7100234f78(&link.handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        link.state = 2;
    }
    return link.Target();
}

// fn_7100a30948: whether the list holds a link to the target of `link`.
bool fn_7100a30948(base::global::CRntVector<UnkLink_ovb0130>* self, UnkLink_ovb0130* link) {
    auto* links = reinterpret_cast<base::global::CRntVector<CGameLink<CActor>>*>(self);
    for (u64 i = 0; i < links->count; ++i) {
        CGameLink<CActor>& entry = links->data[i];
        CActor* target = Target(*reinterpret_cast<CGameLink<CActor>*>(link));
        if (Target(entry) == target)
            return true;
    }
    return false;
}

// The link's base: a vtable and a list allocating with flags 0xf.
struct UnkLinkBase_ovb0130 {
    void** vtable;
    void* data;  // 0x8
    u32 count;
    u32 capacity;
    u32 step;  // 0x18
    bool field_0x1c;
    u32 flags;  // 0x20
    base::IAllocator* allocator;  // 0x28
};

struct UnkTargetLink_ovb0130 : UnkLinkBase_ovb0130 {
    u32 state;  // 0x30
    u32 pad_0x34;
    WeakHandle* handle;  // 0x38
};
static_assert(sizeof(UnkTargetLink_ovb0130) == 0x40, "UnkTargetLink_ovb0130 layout");

// fn_7100a30a9c: constructs a link already resolved (state 2) to the weak handle of `target`.
void fn_7100a30a9c(UnkTargetLink_ovb0130* self, UnkWeakTarget* target) {
    self->vtable = &g_unk_7101a20998[2];
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = 10;
    self->field_0x1c = true;
    self->flags = 0xf;
    self->allocator = GetDefaultAllocator();
    self->state = 0;
    self->vtable = &g_unk_7101a20950[2];
    self->handle = nullptr;
    WeakHandle* h = GetWeakHandle(target);
    UnkRefPtr ref;
    if (h) {
        ++h->ref_count;
        ref.ptr = h;
    }
    fn_7100234f78(reinterpret_cast<base::CountedRef*>(&self->handle), reinterpret_cast<const base::CountedRef*>(&ref));
    self->state = 2;
}
