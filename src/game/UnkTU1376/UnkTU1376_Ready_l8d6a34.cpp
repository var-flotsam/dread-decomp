// UnkTU1376 (CDoorLifeComponent's unit): whether the door is ready: both linked lights (when present)
// report their flag at +0x490, and the value fn_71008d1b4c reads equals the door's non-zero id at +0xa14.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "game/CElectricReactionComponent.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkDoorLife_l8d1604;
void fn_71008d1b4c(UnkDoorLife_l8d1604* self, void* data);

struct UnkDoorLight_l8d6a34 {
    u8 pad_0x0[0x490];
    u8 field_0x490;
};

struct UnkDoorLinkHandle_l8d6a34 {
    u8 pad_0x0[0x10];
    void* target;  // 0x10
};

// A linked light: resolved from its source once (state 1 to 2), then reached through the handle.
struct UnkDoorLink_l8d6a34 {
    u8 source[0x28];
    s32 state;                  // 0x28
    u8 pad_0x2c[4];
    base::CountedRef handle;    // 0x30
    u8 pad_0x38[8];

    void Resolve() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
    }

    // The linked entity, or null.
    void* Target() {
        Resolve();
        auto* link = reinterpret_cast<UnkDoorLinkHandle_l8d6a34*>(handle.ptr);
        return link ? link->target : nullptr;
    }
};

struct UnkDoorLife_l8d6a34 {
    u8 pad_0x0[0x390];
    UnkDoorLink_l8d6a34 links[2];  // 0x390
    u8 pad_0x410[0xa14 - 0x410];
    u32 id;                        // 0xa14
};

// The light of an entity.
static inline UnkDoorLight_l8d6a34* LightOf(void* target) {
    return reinterpret_cast<UnkDoorLight_l8d6a34*>(fn_71007cfcb0(target));
}

bool fn_71008d6a34(UnkDoorLife_l8d6a34* self) {
    u32 value = 0;
    fn_71008d1b4c(reinterpret_cast<UnkDoorLife_l8d1604*>(self), &value);
    bool lit = true;
    if (self->links[0].Target()) {
        if (UnkDoorLight_l8d6a34* light = LightOf(self->links[0].Target()))
            lit = light->field_0x490 != 0;
    }
    if (self->links[1].Target()) {
        if (UnkDoorLight_l8d6a34* light = LightOf(self->links[1].Target()))
            lit &= light->field_0x490 != 0;
    }
    if (!lit)
        return false;
    bool same = value == self->id;
    return (self->id != 0) & same;
}
