// CMorphBallLauncherComponent unit: fn_71008881dc flags the linked actor, disables its input, resolves the
// lazily resolved handle at +0x2f0, notifies it and sends the launch request.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "game/CInputComponent.h"
#include "game/CMorphBallLauncherComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

extern __attribute__((visibility("hidden"))) char g_unk_717272bec0[];
extern __attribute__((visibility("hidden"))) u64 g_unk_710164aec8;

struct UnkLauncherActor_l8881dc {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;
    u8 pad_0x1e0[0x210 - 0x1e0];
    u8* field_0x210;  // a flag at +0x104
    u8 pad_0x218[8];
    void* field_0x220;
};

struct UnkLauncherLink_l8881dc {
    u8 pad_0x0[0x10];
    UnkLauncherActor_l8881dc* actor;
};

struct UnkLauncherTarget_l8881dc {
    u8 pad_0x0[0x10];
    UnkLauncherActor_l8881dc* field_0x10;
};

struct UnkLauncher_l8881dc {
    u8 pad_0x0[0x2c0];
    u8 source[0x28];
    u32 state;
    u32 pad_0x2ec;
    base::CountedRef handle;
    u8 pad_0x2f8[0x310 - 0x2f8];
    UnkLauncherLink_l8881dc* link;
};

void* fn_7100889c54(void* self, UnkLauncherActor_l8881dc* actor);

static inline void StoreHandle(UnkLauncher_l8881dc* self, base::UnkRefPtrMember fresh) {
    fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
}

static inline UnkLauncherTarget_l8881dc* ResolveHandle(UnkLauncher_l8881dc* self) {
    if (self->state == 1) {
        StoreHandle(self, fn_7100353be8(self->source));
        self->state = 2;
    }
    return reinterpret_cast<UnkLauncherTarget_l8881dc*>(self->handle.ptr);
}

void fn_71008881dc(UnkLauncher_l8881dc* self) {
    if (!self->link || !self->link->actor)
        return;
    self->link->actor->field_0x210[0x104] = 1;
    if (UnkInputComponent* input = self->link->actor->input)
        fn_7100872460(input, false, false, g_unk_717272bec0);
    UnkLauncherTarget_l8881dc* target = ResolveHandle(self);
    void* r = fn_7100887c30(target ? target->field_0x10 : nullptr);
    fn_7100889c54(r, self->link ? self->link->actor : nullptr);
    target = ResolveHandle(self);
    if (!fn_7100887b50(target ? target->field_0x10 : nullptr)) {
        target = ResolveHandle(self);
        UnkSendAction(target->field_0x10->field_0x220, GameManagerIdTable().field_0xb08.data->Key(), 0xf4061ff25a2163d6, 0,
                      base::global::timeline::AllLayers().bits);
    }
    if (self->link && self->link->actor)
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->link->actor), &g_unk_710164aec8, false);
}
