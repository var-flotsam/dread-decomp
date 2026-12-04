// behaviortree::CShakernautChaseTargetAction: per-frame chase update (partial).
// Names and layouts are placeholders.
#include "types.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2702.h"

struct UnkChaseOwner {
    u8 pad_0x00[0x44];
    f32 posX;
    u8 pad_0x48[0x1f0 - 0x48];
    void* movement;
    u8 pad_0x1f8[0x240 - 0x1f8];
    u8* ai;
};

struct UnkChaseAction {
    u8 pad_0x00[0x18];
    UnkChaseOwner* owner;
    u8 pad_0x20[0x4c - 0x20];
    f32 timer;
    u32 state;
    f32 tolerance;
    f32 rangeMin;
    f32 rangeMax;
    u8 pad_0x60[0x6c - 0x60];
    f32 hintA;
    f32 hintB;
};

u32 fn_71006aab74(UnkChaseAction* self, f32 dt) {
    self->timer = self->timer + dt;
    UnkChaseOwner* owner = self->owner;
    if (owner == nullptr)
        return 2;
    UnkAIComponent* ai = reinterpret_cast<UnkAIComponent*>(owner->ai);
    if (ai != nullptr) {
        fn_71010fccf8(ai);
    }
    return 2;
}
