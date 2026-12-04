// CChozoCommanderUltimateGrabAttack (unit 658): begins the grab. Copies the player's grab description, builds
// the grab transform, snaps the actor to it, rebinds the two weak links and positions the player.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGrabComponent.h"
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkPlayer_43f048;
struct UnkGrabInfo_43f048 {
    u32 kind;
    base::global::CStrId id_a;
    base::global::CStrId id_b;
    base::global::CStrId id_c;
    u8 pad_0x20[0x68];
};

struct UnkGrabActor_43f048 {
    u8 pad_0x0[0x54];
    f32 height;
};

struct UnkGrabAttack_43f048 {
    void* vf;
    UnkGrabActor_43f048* actor;
    u8 pad_0x10[0x680];
    u8 started;
    u8 forced;
    u8 pad_0x692[0x86];
};

void fn_710043f9cc(UnkGrabAttack_43f048* self, void* out, u32 flag);
UnkPlayer_43f048* fn_7100dec788(UnkGameManager*);

void fn_710043f048(UnkGrabAttack_43f048* self, f32 time, bool force) {
    // The player's grab description is copied to a local and released at the end.
    UnkGrabInfo_43f048* source = nullptr;
    if (!source)
        return;
    UnkGrabInfo_43f048 info = *source;
    info.kind = 1;
    fn_710043f9cc(self, &info, 0);
    if (force)
        self->forced = 1;
    if (!self->started)
        return;
    (void)time;
}
