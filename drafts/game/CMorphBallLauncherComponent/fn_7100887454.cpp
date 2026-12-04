// CMorphBallLauncherComponent's unit: starts the launcher. It copies the linked actor's position, clears
// a flag, enables its input and an ability, sends the owner animations their start requests and then, when
// the launched target is not yet usable, sends more. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/UnkRefHandle.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAnimationComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkLauncherLink_l887454 {
    u8 pad_0x0[0x10];
    UnkActor* actor;
};

struct UnkLauncherSettings_l887454 {
    u8 pad_0x0[0x58];
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
};

struct UnkLauncherTarget_l887454 : base::UnkRefCounted {
    UnkActor* object;  // 0x10
};

struct UnkLauncher_l887454 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x2c0 - 0x38];
    u8 source[0x28];  // 0x2c0
    s32 state;        // 0x2e8
    u8 pad_0x2ec[4];
    base::UnkRefHandle handle;  // 0x2f0
    base::global::StringPoolEntry* id;  // 0x2f8
    bool field_0x300;
    u8 pad_0x301[7];
    UnkLauncherSettings_l887454* settings;  // 0x308
    UnkLauncherLink_l887454* link;          // 0x310
    u8 pad_0x318[8];
    f32 field_0x320;
    f32 field_0x324;
    f32 field_0x328;
    f32 field_0x32c;
    f32 pos[3];  // 0x330
    u8 pad_0x33c[0x348 - 0x33c];
    u8 field_0x348[0x20];
};

struct UnkLauncherVirtual_l887454 {
    void** vtable;
};

struct UnkLauncherTrack_l887454 {
    u8 pad_0x0[0x164];
    u32 field_0x164;
    bool field_0x168;
};

struct UnkLauncherIdTable_l887454 {
    u8 pad_0x0[0x1b28];
    base::global::StringPoolEntry* field_0x1b28;
    u8 pad_0x1b30[0x10];
    base::global::StringPoolEntry* field_0x1b40;
};

struct UnkLauncherVec_l887454 {
    f32 x, y, z;
};

u64 fn_7100323590();
UnkLauncherTrack_l887454* CAnimationComponent_FindTrackByNameHash(void* animation, u64 hash);
void* fn_7100887b50(UnkActor* object);
struct UnkLauncherPart_l887454 {
    u8 pad_0x0[0x5d];
    bool field_0x5d;
};
UnkLauncherPart_l887454* fn_7100887c30(UnkActor* object);
__attribute__((visibility("hidden"))) extern u8 g_unk_717272bec0[];
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164ae88;
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164aea8;
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164aeb0;

using base::reflection::UnkReflTypeIdArg;

// Sends a request with mode 0 and the all-bits mask through the caller's slots.
static inline void Send(void* animation, u64 hash, u64 kind, UnkReflTypeIdArg* mode, UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = UnkAll_SpitSend().value;
    CAnimationComponent_SendActionToTrack(animation, hash, kind, mode, &g_unk_710164b958, &g_unk_7172769740, mask);
}

static void Refresh(UnkLauncher_l887454* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->source);
            fn_710031d208(&self->handle, reinterpret_cast<const base::UnkRefHandle*>(&fresh));
        }
        self->state = 2;
    }
}

void fn_7100887454(UnkLauncher_l887454* self) {
    UnkReflTypeIdArg mode1, mask1, mode2, mask2, mode3, mask3, mode4, mask4;
    UnkActor* actor = self->link->actor;
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    self->pos[0] = x;
    self->pos[1] = y;
    self->pos[2] = z;
    static_cast<u8*>(self->link->actor->field_0x210)[0x104] = 0;
    actor = self->link->actor;
    if (actor->field_0x1d8) {
        fn_7100872460(static_cast<UnkInputComponent*>(actor->field_0x1d8), true, true, g_unk_717272bec0);
        actor = self->link->actor;
    }
    auto* ability = reinterpret_cast<UnkLauncherVirtual_l887454*>(
        fn_71003012f8(static_cast<UnkAbilitySet*>(actor->field_0x2e0), fn_7100323590()));
    reinterpret_cast<void (*)(UnkLauncherVirtual_l887454*, bool)>(ability->vtable[0xa0 / 8])(ability, true);

    UnkLauncherSettings_l887454* settings = self->settings;
    self->field_0x320 = settings->field_0x5c;
    self->field_0x324 = settings->field_0x58;
    self->field_0x328 = settings->field_0x60;
    self->field_0x32c = 0.9f;
    Send(self->owner->field_0x220, 0x6a17390fc912b900ull, 0xf4061ff25a2163d6ull, &mode1, &mask1);

    const u64* key;
    if (!self->field_0x300) {
        self->field_0x324 = self->field_0x324 - self->field_0x32c;
        self->field_0x32c = 0.0f;
        key = &g_unk_710164aea8;
    } else {
        Send(self->owner->field_0x220, 0x190088acaa81dde2ull, 0x71b15e29dc542a11ull, &mode2, &mask2);
        UnkLauncherTrack_l887454* track = CAnimationComponent_FindTrackByNameHash(self->owner->field_0x220, 0x71b15e29dc542a11ull);
        track->field_0x164 = 0;
        track->field_0x168 = true;
        key = &g_unk_710164ae88;
    }
    fn_7100d7c828(self->owner, key, false);

    Refresh(self);
    auto* target = static_cast<UnkLauncherTarget_l887454*>(self->handle.ptr);
    if (!fn_7100887b50(target ? target->object : nullptr)) {
        Refresh(self);
        target = static_cast<UnkLauncherTarget_l887454*>(self->handle.ptr);
        if (fn_7100887c30(target ? target->object : nullptr)->field_0x5d) {
            Refresh(self);
            target = static_cast<UnkLauncherTarget_l887454*>(self->handle.ptr);
            void* animation = target->object->field_0x220;
            auto& table = reinterpret_cast<UnkLauncherIdTable_l887454&>(GameManagerIdTable());
            base::global::StringPoolEntry* send_id;
            if (fn_7100d7bea0(target ? target->object : nullptr, 0))
                send_id = reinterpret_cast<UnkLauncherIdTable_l887454&>(GameManagerIdTable()).field_0x1b28;
            else
                send_id = table.field_0x1b40;
            Send(animation, send_id->Key(), 0xf4061ff25a2163d6ull, &mode3, &mask3);
        }
    }

    if (self->id != &g_string_pool->empty) {
        auto* gun = reinterpret_cast<UnkLauncherVirtual_l887454*>(self->link->actor->field_0x1f0);
        reinterpret_cast<void (*)(UnkLauncherVirtual_l887454*, const u64*)>(gun->vtable[0x208 / 8])(gun, &g_unk_710164aeb0);
        auto* mover = reinterpret_cast<UnkLauncherVirtual_l887454*>(self->link ? self->link->actor : nullptr);
        UnkLauncherVec_l887454 rotation = {0.0f, 1.5707964f, 0.0f};
        reinterpret_cast<void (*)(UnkLauncherVirtual_l887454*, UnkLauncherVec_l887454*, bool)>(mover->vtable[0xd8 / 8])(
            mover, &rotation, true);
        Send(self->link->actor->field_0x220, self->id->Key(), 0xf4061ff25a2163d6ull, &mode4, &mask4);
        fn_710117b3e8(static_cast<UnkWeakTarget*>(self->link->actor->field_0x220), self->field_0x348);
    }
}
