// CMorphBallLauncherComponent's unit: starts a launch. It copies the linked actor's position, takes over its input
// and an ability, sends the animations their actions and resolves the launched target. Names and layouts are
// placeholders.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CAnimationComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CStrId;
using base::global::timeline::AllLayers;

struct UnkLauncherPart_l887454 {
    u8 pad_0x0[0x5d];
    bool field_0x5d;
};

void* fn_7100887b50(UnkActor* object);
UnkLauncherPart_l887454* fn_7100887c30(UnkActor* object);
__attribute__((visibility("hidden"))) extern u8 g_unk_717272bec0[];
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164ae88;
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164aea8;
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164aeb0;

struct UnkLauncherLink_l887454 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkLauncherSettings_l887454 {
    u8 pad_0x0[0x58];
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
};

struct UnkLauncherTarget_l887454 : base::RefCounted {
    UnkActor* object;  // 0x10
};

struct UnkLauncherTrack_l887454 {
    u8 pad_0x0[0x164];
    u32 field_0x164;
    bool field_0x168;
};

struct UnkLauncherIds_l887454 {
    u8 pad_0x0[0x1b28];
    CStrId field_0x1b28;
    u8 pad_0x1b30[0x10];
    CStrId field_0x1b40;
};

struct UnkLauncher_l887454 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x2c0 - 0x38];
    u8 source[0x28];  // 0x2c0
    s32 state;        // 0x2e8
    u8 pad_0x2ec[4];
    base::CountedRef handle;  // 0x2f0
    CStrId id;                // 0x2f8
    bool field_0x300;
    u8 pad_0x301[7];
    UnkLauncherSettings_l887454* settings;  // 0x308
    UnkLauncherLink_l887454* link;          // 0x310
    u8 pad_0x318[8];
    f32 field_0x320;
    f32 field_0x324;
    f32 field_0x328;
    f32 field_0x32c;
    base::math::Vector3 position;  // 0x330
    u8 pad_0x33c[0x348 - 0x33c];
    u8 field_0x348[0x20];

    UnkActor* LinkedActor() { return link ? link->actor : nullptr; }

    // The launched actor, fetched from the source the first time.
    UnkActor* Target() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        auto* target = static_cast<UnkLauncherTarget_l887454*>(handle.ptr);
        return target ? target->object : nullptr;
    }
};

static inline base::math::Vector3 ActorPosition(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

void fn_7100887454(UnkLauncher_l887454* self) {
    self->position = ActorPosition(self->link->actor);
    static_cast<u8*>(self->link->actor->field_0x210)[0x104] = 0;
    if (void* input = self->link->actor->field_0x1d8)
        fn_7100872460(static_cast<UnkInputComponent*>(input), true, true, g_unk_717272bec0);
    UnkAbility* ability =
        fn_71003012f8(static_cast<UnkAbilitySet*>(self->link->actor->field_0x2e0), fn_7100323590());
    reinterpret_cast<void (***)(UnkAbility*, bool)>(ability)[0][0xa0 / 8](ability, true);

    self->field_0x320 = self->settings->field_0x5c;
    self->field_0x324 = self->settings->field_0x58;
    self->field_0x328 = self->settings->field_0x60;
    self->field_0x32c = 0.9f;
    UnkSendAction(self->owner->field_0x220, 0x6a17390fc912b900, 0xf4061ff25a2163d6, 0, AllLayers().bits);

    if (self->field_0x300) {
        UnkSendAction(self->owner->field_0x220, 0x190088acaa81dde2, 0x71b15e29dc542a11, 0, AllLayers().bits);
        auto* track = reinterpret_cast<UnkLauncherTrack_l887454*>(
            CAnimationComponent_FindTrackByNameHash(self->owner->field_0x220, 0x71b15e29dc542a11));
        track->field_0x164 = 0;
        track->field_0x168 = true;
        fn_7100d7c828(self->owner, &g_unk_710164ae88, false);
    } else {
        self->field_0x324 -= self->field_0x32c;
        self->field_0x32c = 0.0f;
        fn_7100d7c828(self->owner, &g_unk_710164aea8, false);
    }

    if (!fn_7100887b50(self->Target()) && fn_7100887c30(self->Target())->field_0x5d) {
        void* animation = self->Target()->field_0x220;
        const CStrId& id = fn_7100d7bea0(self->Target(), 0)
                               ? reinterpret_cast<UnkLauncherIds_l887454&>(GameManagerIdTable()).field_0x1b28
                               : GameManagerIdTable().field_0x1b40;
        UnkSendAction(animation, id.data->Key(), 0xf4061ff25a2163d6, 0, AllLayers().bits);
    }

    if (self->id.data != &g_string_pool->empty) {
        void* object = self->link->actor->field_0x1f0;
        reinterpret_cast<void (***)(void*, const u64*)>(object)[0][0x208 / 8](object, &g_unk_710164aeb0);
        UnkActor* actor = self->LinkedActor();
        reinterpret_cast<void (***)(UnkActor*, const base::math::Vector3&, bool)>(actor)[0][0xd8 / 8](
            actor, base::math::Vector3(0.0f, 1.5707964f, 0.0f), true);
        UnkSendAction(self->link->actor->field_0x220, self->id.data->Key(), 0xf4061ff25a2163d6, 0, AllLayers().bits);
        fn_710117b3e8(static_cast<UnkWeakTarget*>(self->link->actor->field_0x220), self->field_0x348);
    }
}
