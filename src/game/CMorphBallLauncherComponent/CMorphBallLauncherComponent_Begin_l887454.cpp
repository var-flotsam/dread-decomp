// CMorphBallLauncherComponent's unit: starts a launch. It copies the linked actor's position, takes over its input
// and an ability, sends the animations their actions and resolves the launched target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CAnimationComponent.h"
#include "game/CInputComponent.h"
#include "game/CMorphBallLauncherComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::UnkReflTypeIdArg;

// The part of the launched actor's target that fn_7100887c30 finds.
struct UnkLauncherPart_l887454 {
    u8 pad_0x0[0x5d];
    bool field_0x5d;
};

__attribute__((visibility("hidden"))) extern char g_unk_717272bec0[];
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164ae88;
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164aea8;
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164aeb0;

struct UnkLauncherFlags_l887454 {
    u8 pad_0x0[0x104];
    bool field_0x104;
};

struct UnkLauncherMovement_l887454 {
    void** vtable;
    void vf_0x208(const u64* key) {
        reinterpret_cast<void (*)(UnkLauncherMovement_l887454*, const u64*)>(vtable[0x208 / 8])(this, key);
    }
};

// The actor the launcher throws.
struct UnkLauncherActor_l887454 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void SetPosition(const Vector3& position, bool notify);  // 0xd0
    virtual void SetAngle(const Vector3& angle, bool notify);        // 0xd8
    u8 pad_0x8[0x3c];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x170];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x10];
    UnkLauncherMovement_l887454* movement;  // 0x1f0
    u8 pad_0x1f8[0x18];
    UnkLauncherFlags_l887454* flags;  // 0x210
    u8 pad_0x218[0x8];
    UnkWeakTarget* animation;  // 0x220
    u8 pad_0x228[0xb8];
    UnkAbilitySet* abilities;  // 0x2e0

    Vector3 GetPosition() const { return Vector3(x, y, z); }
};
static_assert(__builtin_offsetof(UnkLauncherActor_l887454, input) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkLauncherActor_l887454, animation) == 0x220, "layout");
static_assert(__builtin_offsetof(UnkLauncherActor_l887454, abilities) == 0x2e0, "layout");

struct UnkLauncherLink_l887454 {
    u8 pad_0x0[0x10];
    UnkLauncherActor_l887454* actor;  // 0x10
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
    Vector3 position;  // 0x330
    u8 pad_0x33c[0x348 - 0x33c];
    u8 field_0x348[0x20];

    UnkLauncherActor_l887454* LinkedActor() { return link ? link->actor : nullptr; }

    void SetHandle(base::UnkRefPtrMember fresh) {
        fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
    }
    // The launch target, fetched from the source the first time.
    UnkLauncherTarget_l887454* Target() {
        if (state == 1) {
            SetHandle(fn_7100353be8(source));
            state = 2;
        }
        return static_cast<UnkLauncherTarget_l887454*>(handle.ptr);
    }
    UnkActor* TargetActor() {
        UnkLauncherTarget_l887454* target = Target();
        return target ? target->object : nullptr;
    }
};

// The ids of the two actions the target may play (fn_7100d7bea0 picks one).
static inline const CStrId& FirstActionId() {
    return reinterpret_cast<UnkLauncherIds_l887454&>(GameManagerIdTable()).field_0x1b28;
}
static inline const CStrId& SecondActionId() {
    return reinterpret_cast<UnkLauncherIds_l887454&>(GameManagerIdTable()).field_0x1b40;
}

// Sends an action with mode 0 on every layer, through the caller's slots.
static inline void SendAction_l887454(void* animation, u64 action, u64 track, UnkReflTypeIdArg& mode,
                                      UnkReflTypeIdArg& mask) {
    mode.id = 0;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, action, track, &mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &mask);
}

void fn_7100887454(UnkLauncher_l887454* self) {
    UnkReflTypeIdArg start_mode, start_mask;
    UnkReflTypeIdArg follow_mode, follow_mask;
    UnkReflTypeIdArg target_mode, target_mask;
    self->position = self->link->actor->GetPosition();
    self->link->actor->flags->field_0x104 = false;
    if (UnkInputComponent* input = self->link->actor->input)
        fn_7100872460(input, true, true, g_unk_717272bec0);
    UnkAbility* ability = fn_71003012f8(self->link->actor->abilities, fn_7100323590());
    reinterpret_cast<void (***)(UnkAbility*, bool)>(ability)[0][0xa0 / 8](ability, true);

    self->field_0x320 = self->settings->field_0x5c;
    self->field_0x324 = self->settings->field_0x58;
    self->field_0x328 = self->settings->field_0x60;
    self->field_0x32c = 0.9f;
    SendAction_l887454(self->owner->field_0x220, 0x6a17390fc912b900, 0xf4061ff25a2163d6, start_mode, start_mask);

    if (self->field_0x300) {
        SendAction_l887454(self->owner->field_0x220, 0x190088acaa81dde2, 0x71b15e29dc542a11, follow_mode, follow_mask);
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

    if (!fn_7100887b50(self->TargetActor()) &&
        static_cast<UnkLauncherPart_l887454*>(fn_7100887c30(self->TargetActor()))->field_0x5d) {
        void* animation = self->Target()->object->field_0x220;
        const u64 action =
            fn_7100d7bea0(self->TargetActor(), 0) ? FirstActionId().data->Key() : SecondActionId().data->Key();
        SendAction_l887454(animation, action, 0xf4061ff25a2163d6, target_mode, target_mask);
    }

    if (self->id.data != &g_string_pool->empty) {
        self->link->actor->movement->vf_0x208(&g_unk_710164aeb0);
        UnkLauncherActor_l887454* actor = self->LinkedActor();
        const Vector3 angle(0.0f, 1.5707964f, 0.0f);
        UnkReflTypeIdArg launch_mode, launch_mask;
        actor->SetAngle(angle, true);
        SendAction_l887454(self->link->actor->animation, self->id.data->Key(), 0xf4061ff25a2163d6, launch_mode,
                           launch_mask);
        fn_710117b3e8(self->link->actor->animation, self->field_0x348);
    }
}
