// CGrabComponent unit (unit 2709): sends the grab action to the animation components of the grabber
// (with the link flags both character classes allow) and of the grabbed actor, then marks them "Grab".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStatics_710113f730.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CGrabComponent.h"
#include "game/UnkActionSend.h"
#include "types.h"

using base::global::CStrId;

// A grab character class: the link flags at +0x90 (eight of them).
struct UnkGrabCharClass_l13c060 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x88];
    u32 link_flags;  // 0x90
};

struct UnkGrabOtherComponent_l13c060 {
    u8 pad_0x0[0x10];
    UnkGrabCharClass_l13c060* char_class;  // 0x10
};

struct UnkGrabActor_l13c060 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x38];
    UnkGrabOtherComponent_l13c060* grab;  // 0x260
};

struct UnkGrabHandle_l13c060 {
    u8 pad_0x0[0x10];
    UnkGrabActor_l13c060* target;  // 0x10
};

struct UnkGrabComponent_l13c060 {
    u8 pad_0x0[0x30];
    UnkGrabActor_l13c060* owner;  // 0x30
    u8 pad_0x38[0xb8];
    UnkGrabHandle_l13c060* grabbed;  // 0xf0
    u8 pad_0xf8[0x10];
    CStrId action;        // 0x108
    CStrId other_action;  // 0x110
    u8 pad_0x118[0xb0];
    UnkGrabCharClass_l13c060* char_class;  // 0x1c8
};

static inline UnkGrabCharClass_l13c060* AsGrabCharClass(UnkGrabCharClass_l13c060* obj) {
    if (!obj)
        return nullptr;
    return fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100790104()) ? obj : nullptr;
}

// Eight link flags as bits.
struct UnkLinkFlags_l13c060 {
    u32 bits;

    bool Test(u32 i) const { return (bits >> i) & 1; }
    void Set(u32 i, bool value) {
        bits &= ~(1u << i);
        if (value)
            bits |= 1u << i;
    }
};

// As its caller (src/game/CGrabComponent/CGrabComponent_Grab_ovb0057.cpp) declares it.
struct UnkGrabComponent_ovb0057;

void fn_710113c060(UnkGrabComponent_ovb0057* component) {
    UnkGrabComponent_l13c060* self = reinterpret_cast<UnkGrabComponent_l13c060*>(component);
    UnkAnimationComponent* animation = self->owner->animation;
    UnkGrabCharClass_l13c060* other_class = nullptr;
    UnkAnimationComponent* other_animation = nullptr;
    if (self->grabbed && self->grabbed->target) {
        UnkGrabActor_l13c060* other = self->grabbed->target;
        other_animation = other->animation;
        if (other->grab)
            other_class = AsGrabCharClass(other->grab->char_class);
    }

    if (animation) {
        if (self->action.data != &g_string_pool->empty) {
            UnkLinkFlags_l13c060 flags = {self->char_class->link_flags};
            if (other_class) {
                // Keep only the flags the grabbed actor's class allows too.
                const UnkLinkFlags_l13c060 allowed = {other_class->link_flags};
                for (u32 i = 0; i < 8; ++i) {
                    flags.Set(i, flags.Test(i) && allowed.Test(i));
                }
            }
            UnkSendAction(animation, self->action.data->Key(), 0xf4061ff25a2163d6ull, 10, flags.bits);
        }
        fn_710117ab64(animation, true, &g_unk_7172a090e8.field_0x20);
    }

    if (other_animation && other_class) {
        const CStrId& id = self->other_action.data != &g_string_pool->empty ? self->other_action : self->action;
        if (id.data != &g_string_pool->empty)
            UnkSendAction(other_animation, id.data->Key(), 0xf4061ff25a2163d6ull, 10, other_class->link_flags);
        fn_710117ab64(other_animation, true, &g_unk_7172a090e8.field_0x20);
    }
}
