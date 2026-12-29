// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

void fn_7100919a04();

struct UnkKraidLink_ovb0126 {
    void** vtable;
    void* context;
    void (*callback)();
};

struct UnkKraidOwner_ovb0126 {
    u8 pad_0x0[0x220];
    UnkWeakTarget* field_0x220;
};

struct UnkKraidLinked_ovb0126 {
    u8 pad_0x0[0x30];
    UnkKraidOwner_ovb0126* owner;
    u8 pad_0x38[0x2b8 - 0x38];
    UnkKraidLink_ovb0126 link;
    UnkWeakRef handle;  // 0x2d0
};

static inline void Unhook(UnkKraidLinked_ovb0126* self, UnkKraidLink_ovb0126* link) {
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

static inline __attribute__((always_inline)) void SendAndLink(UnkKraidLinked_ovb0126* self, u64 hash,
                                                                void (*callback)()) {
    {
        using namespace base::reflection;
        UnkWeakTarget* actions = self->owner->field_0x220;
        UnkReflTypeIdArg value;
        value.id = 0;
        UnkReflTypeIdArg arg;
        arg.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(actions, hash, 0xf4061ff25a2163d6, &value, &g_action_blend_time_default, &g_anim_time_ref_start, &arg);
    }
    UnkWeakTarget* track = self->owner->field_0x220;
    if (!track)
        return;
    UnkKraidLink_ovb0126* link = &self->link;
    link->context = self;
    link->callback = callback;
    Unhook(self, link);
    fn_7100316018(track, &self->handle);
    fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
}

void fn_7100918f1c(UnkKraidLinked_ovb0126* self) {
    SendAndLink(self, 0x318b46a4b09e64bd, fn_7100919a04);
}

void fn_71009190b8(UnkKraidLinked_ovb0126* self) {
    SendAndLink(self, 0x638b792fde3aff23, fn_7100919a04);
}
