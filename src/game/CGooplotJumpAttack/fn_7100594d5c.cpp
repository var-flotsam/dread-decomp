// CGooplotJumpAttack unit (tools/tu_map.py): sets the jump attack's state (0 to 3) and runs what entering
// it does: plays the state's animation, registers the owner with the manager, or sweeps for a landing hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CGooplotJumpAttack.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU852.h"
#include "types.h"

struct UnkGooplotOwner;
struct UnkTargetRecord_59d000;
struct UnkWeakTarget;

void fn_710059d000(UnkTargetRecord_59d000* self, UnkWeakTarget* actor);

// A landing hit (0x48 bytes): two counted references, an id, three vectors and three words.
struct UnkJumpHit_l594d5c {
    base::UnkRefPtrMember object;
    base::UnkRefPtrMember field_0x8;
    s32 id;
    base::math::CVector3D point;
    base::math::CVector3D field_0x20;
    base::math::CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkJumpHit_l594d5c()
        : object{nullptr}, field_0x8{nullptr}, id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f},
          normal{0.0f, 0.0f, 0.0f}, field_0x38(0), flags(0), field_0x40(0) {}
};

struct UnkJumpAttack_l594d5c;
bool fn_710059562c(UnkJumpAttack_l594d5c* self, UnkJumpHit_l594d5c* hit);
struct UnkGooplotAI_l59a45c;
void fn_710059a45c(UnkGooplotAI_l59a45c* ai, UnkJumpHit_l594d5c* hit);

struct UnkJumpAI_l594d5c {
    u8 pad_0x0[0x14872];
    bool missed;  // 0x14872
};

struct UnkJumpOwner_l594d5c {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkJumpAI_l594d5c* ai;  // 0x240
};

struct UnkJumpAttack_l594d5c {
    virtual void vf_0x0();
    UnkJumpOwner_l594d5c* owner;  // 0x8
    u8 pad_0x10[0x20];
    u32 state;  // 0x30
    u8 pad_0x34[0x24];
    u32 field_0x58;
    u8 pad_0x5c[8];
    base::math::CVector3D dir;  // 0x64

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
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
};

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

// Sends the animation an action request with mode 0 and the full mask.
static inline void Send(void* animation, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                        base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default, &g_anim_time_ref_start, mask);
}

void fn_7100594d5c(UnkGooplotJump_ovb0123* attack, u32 state) {
    auto* self = reinterpret_cast<UnkJumpAttack_l594d5c*>(attack);
    self->state = state;
    self->field_0x58 = 0;
    void* animation = self->owner->animation;
    switch (state) {
        // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
        base::reflection::UnkReflTypeIdArg mode_a, mask_a;
        base::reflection::UnkReflTypeIdArg mode_b, mask_b;
    case 0:
        self->dir.x = g_unk_710164779c.x;
        self->dir.y = g_unk_710164779c.y;
        self->dir.z = g_unk_710164779c.z;
        if (animation)
            Send(animation, 0x05776ec5320d5392ull, &mode_a, &mask_a);
        fn_710059d000(reinterpret_cast<UnkTargetRecord_59d000*>(Manager()->pad_0x0 + 0x138),
                      reinterpret_cast<UnkWeakTarget*>(self->owner));
        fn_710059531c(attack, 0);
        break;
    case 1:
        fn_710059462c(reinterpret_cast<UnkGooplotJumpAttack*>(self), &self->dir);
        if (animation)
            Send(animation, 0x8155acd6ed94bc7aull, &mode_b, &mask_b);
        break;
    case 2: {
        self->vf_0xe8();
        UnkJumpAI_l594d5c* ai = self->owner->ai;
        UnkJumpHit_l594d5c hit;
        base::reflection::UnkReflTypeIdArg mode_c, mask_c;
        if (fn_710059562c(self, &hit)) {
            fn_710059a45c(reinterpret_cast<UnkGooplotAI_l59a45c*>(ai), &hit);
            self->state = 3;
            self->field_0x58 = 0;
            fn_710059d3ec(Manager()->pad_0x0 + 0x138, reinterpret_cast<UnkGooplotOwner*>(self->owner));
        } else {
            ai->missed = true;
            if (animation)
                Send(animation, 0xe2fc8e7f4b5bcc27ull, &mode_c, &mask_c);
        }
        break;
    }
    case 3:
        fn_710059d3ec(Manager()->pad_0x0 + 0x138, reinterpret_cast<UnkGooplotOwner*>(self->owner));
        break;
    }
}
