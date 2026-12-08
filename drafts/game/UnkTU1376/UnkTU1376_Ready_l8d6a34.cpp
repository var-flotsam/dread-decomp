// UnkTU1376 (CDoorLifeComponent's unit): whether the door is ready: both linked lights (when present)
// report their flag at +0x490, and the value fn_71008d1b4c reads equals the door's non-zero id at +0xa14.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "game/CElectricReactionComponent.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkDoorLife_l8d1604;
void fn_71008d1b4c(UnkDoorLife_l8d1604* self, void* data);

struct UnkDoorLinkTarget_l8d6a34 {
    u8 pad_0x0[0x10];
    void* target;  // 0x10, set from other threads

    void* Target() const { return __atomic_load_n(&target, __ATOMIC_RELAXED); }
};

struct UnkDoorLight_l8d6a34 {
    u8 pad_0x0[0x490];
    bool field_0x490;
};

// A linked light: resolved from its source once (state 1 to 2), then reached through the handle.
struct UnkDoorLink_l8d6a34 {
    u8 source[0x28];
    s32 state;                  // 0x28
    u8 pad_0x2c[4];
    base::CountedRef handle;    // 0x30
    u8 pad_0x38[8];

    UnkDoorLinkTarget_l8d6a34* Get() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return reinterpret_cast<UnkDoorLinkTarget_l8d6a34*>(handle.ptr);
    }

    // True unless a linked light exists and its flag is clear.
    bool IsLit() {
        UnkDoorLinkTarget_l8d6a34* link = Get();
        if (link && link->Target()) {
            if (UnkElectricLight_ovb0130* light = fn_71007cfcb0(link->Target()))
                return reinterpret_cast<UnkDoorLight_l8d6a34*>(light)->field_0x490;
        }
        return true;
    }
};

struct UnkDoorLife_l8d6a34 {
    u8 pad_0x0[0x390];
    UnkDoorLink_l8d6a34 links[2];  // 0x390
    u8 pad_0x410[0xa14 - 0x410];
    u32 id;                        // 0xa14
};

bool fn_71008d6a34(UnkDoorLife_l8d6a34* self) {
    u32 value = 0;
    fn_71008d1b4c(reinterpret_cast<UnkDoorLife_l8d1604*>(self), &value);
    bool first = self->links[0].IsLit();
    bool second = self->links[1].IsLit();
    return (first & second) && self->id != 0 && value == self->id;
}
