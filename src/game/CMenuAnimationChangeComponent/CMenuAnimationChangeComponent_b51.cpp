// CMenuAnimationChangeComponent (unit 1423): hooking the component up to the object its owner tracks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game_s2/WeakHandle.h"

struct UnkMenuAnimOwner {
    u8 pad_0x0[0x220];
    UnkWeakTarget* field_0x220;
};

struct UnkMenuAnimLink {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkMenuAnimChange {
    u8 pad_0x0[0x30];
    UnkMenuAnimOwner* owner;
    u8 pad_0x38[0x8];
    UnkMenuAnimLink link;    // 0x40
    UnkWeakRef handle;   // 0x58
};

void fn_7100932ed0();

static inline void Unhook(UnkMenuAnimChange* self, UnkMenuAnimLink* link) {
    WeakHandle* handle = self->handle.handle;
    if (!handle)
        return;
    if (UnkWeakTarget* target = handle->target)
        fn_710117b3f0(target, link);
    if (WeakHandle* p = self->handle.handle) {
        if (--p->ref_count == 0)
            p->vf_0x10();
        self->handle.handle = nullptr;
    }
}

// Registers the change callback with the object the owner tracks (nothing when there is none).
void fn_7100932b48(UnkMenuAnimChange* self) {
    UnkWeakTarget* track = self->owner->field_0x220;
    if (!track)
        return;
    UnkMenuAnimLink* link = &self->link;
    link->context = self;
    link->callback = fn_7100932ed0;
    Unhook(self, link);
    fn_7100316018(track, &self->handle);
    fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
}
