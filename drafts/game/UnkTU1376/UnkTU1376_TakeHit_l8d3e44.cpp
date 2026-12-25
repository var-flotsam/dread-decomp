// CDoorLifeComponent's unit (tools/tu_map.py unit 1376; the name is a hint): the door's reaction to being
// touched. Unless it is locked, it hands the touch to the component's own handlers; otherwise, for a touch
// from the right side (flag 0x20), plays the door's "cannot" or "blackout off" sound and adjusts the door's
// colours and cue.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game/UnkSmRequest_A5_b73.h"
#include "base/UnkAtExit.h"
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/CActorComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkTU101.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;

struct UnkEntityWithSound;
struct UnkDoorLife_l8ca3f8;
struct UnkDoorHit_l8ca3f8;
struct UnkInterp_7100105d34;

struct UnkDirection_l8d3e44 {
    f32 x;
    f32 y;
    f32 z;

    f32 operator[](u32 i) const { return (&x)[i]; }
};

struct UnkDoorTouch_l8d3e44 {
    u8 pad_0x0[0x78];
    UnkDirection_l8d3e44 direction;  // 0x78
    u8 pad_0x84[0x94 - 0x84];
    u8 field_0x94;
    u8 pad_0x95[0xb4 - 0x95];
    u32 field_0xb4;  // the byte at 0xb6 is bit 16
};

struct UnkDoorSoundRef_l8d3e44 {
    UnkInterp_7100105d34* sound;
    s64 serial;
};

// The handle's view of the reference block.
struct UnkDoorSound_l8d3e44 {
    UnkDoorSoundRef_l8d3e44* ref;
    s64 serial;

    bool Playing() const { return ref && ref->serial == serial && serial != -1 && ref->sound; }
};

struct UnkDoorLife_l8d3e44 {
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
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual bool vf_0x1d8(UnkDoorTouch_l8d3e44* touch);  // whether the door takes the hit itself
    virtual u32 vf_0x1e0(UnkDoorTouch_l8d3e44* touch);   // takes it
    virtual void vf_0x1e8(UnkDoorTouch_l8d3e44* touch);  // lets it pass
    u8 pad_0x8[0x30 - 0x8];
    UnkEntityWithSound* owner;  // 0x30
    u8 pad_0x38[0x41c - 0x38];
    bool field_0x41c;
    u8 pad_0x41d[2];
    bool field_0x41f;
    UnkSmMachine_A5_b73 machine;  // 0x420
    u8 pad_0x4d0[0x638 - 0x4d0];
    f32 field_0x638;
    u8 pad_0x63c[0x64c - 0x63c];
    u32 field_0x64c;
    u32 field_0x650;
    u8 pad_0x654[0x698 - 0x654];
    f32 position[3];  // 0x698
    u8 pad_0x6a4[0x6b8 - 0x6a4];
    CColor4F colours[3];  // 0x6b8
    u8 pad_0x6e8[0xac8 - 0x6e8];
    base::snd::SoundHandle sound_a;  // 0xac8
    base::snd::SoundHandle sound_b;  // 0xad8
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d3e44, machine) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d3e44, sound_b) == 0xad8, "layout");

// Statics of this unit that aren't written: padding that puts the sound descriptions at their original
// offsets in the unit's merged globals.
namespace {
alignas(8) char unk_statics_0[0x30];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 48 bytes of statics between the function's guards and its descriptions
void refl_UnkStaticsUse_71008d3e44(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

static inline f32 Dot_l8d3e44(const UnkDirection_l8d3e44& a, const UnkDirection_l8d3e44& b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static inline bool HasAny_l8d3e44(u32 flags, const u32& mask) { return (mask & flags) != 0; }

static inline void SetPosition_l8d3e44(UnkInlineSoundDesc& desc, const UnkDoorLife_l8d3e44* self) {
    desc.position[0] = self->position[0];
    desc.position[1] = self->position[1];
    desc.position[2] = self->position[2];
}

// Fades the sound the handle refers to when it still plays; starts the description otherwise.
static inline void PlayOrFade_l8d3e44(UnkDoorLife_l8d3e44* self, base::snd::SoundHandle* handle, UnkSoundDesc* desc) {
    UnkDoorSound_l8d3e44* view = reinterpret_cast<UnkDoorSound_l8d3e44*>(handle);
    if (view->Playing()) {
        fn_71001059f0(view->ref->sound, 0.2f);
        return;
    }
    *handle = fn_7100d7c2f0(self->owner, reinterpret_cast<const u32*>(desc), false, true, true);
}

// CLEANUP(steering): padding: the unit's unwritten 48 bytes of statics between the function's guards and its descriptions
u32 fn_71008d3e44(UnkDoorLife_l8ca3f8* self_, UnkDoorHit_l8ca3f8* hit) {
    auto* self = reinterpret_cast<UnkDoorLife_l8d3e44*>(self_);
    auto* touch = reinterpret_cast<UnkDoorTouch_l8d3e44*>(hit);
    if (self->field_0x41f)
        return 0;
    if (fn_7101161088(self))
        return 0;
    if (!fn_710024fbc8(self))
        return 0;
    if (self->vf_0x1d8(touch))
        return self->vf_0x1e0(touch);
    self->vf_0x1e8(touch);

    static CFilePathStrId s_cannot_a("props/genericdoor/mdoor_cannot.wav", true);
    static CFilePathStrId s_cannot_b("props/genericdoor/mdoor_cannot.wav", true);
    static CFilePathStrId s_blackout("props/genericdoor/mdoor_blackout_off.wav", true);
    if (!(touch->field_0x94 & 0x20))
        return 0;

    if (self->machine.current && self->machine.current->id == 3) {
        if (touch->field_0xb4 & 0x10000)
            return 8;
        static UnkSoundDesc s_desc_a;
        s_desc_a.kind.field_0x0 = 0;
        s_desc_a.path = s_cannot_b;
        s_desc_a.kind.field_0x4 = 4;
        s_desc_a.field_0x6d = true;
        SetPosition_l8d3e44(s_desc_a, self);
        s_desc_a.field_0x38 = 0.7f;
        s_desc_a.field_0x3c = 500.0f;
        s_desc_a.field_0x40 = 2000.0f;
        s_desc_a.field_0x44 = 1.0f;
        PlayOrFade_l8d3e44(self, &self->sound_b, &s_desc_a);
        return 8;
    }

    if (!self->field_0x41c) {
        const CColor4F* colours = reinterpret_cast<const CColor4F*>(&g_unk_7172731404);
        self->colours[0] = colours[0];
        self->colours[1] = colours[1];
        self->colours[2] = colours[2];
        fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.3f, self->field_0x638);
        static UnkSoundDesc s_desc_c;
        s_desc_c.kind.field_0x0 = 0;
        s_desc_c.path = s_blackout;
        s_desc_c.kind.field_0x4 = 4;
        s_desc_c.field_0x6d = true;
        SetPosition_l8d3e44(s_desc_c, self);
        s_desc_c.field_0x38 = 0.7f;
        s_desc_c.field_0x3c = 500.0f;
        s_desc_c.field_0x40 = 3000.0f;
        s_desc_c.field_0x44 = 1.3f;
        PlayOrFade_l8d3e44(self, &self->sound_b, &s_desc_c);
        return 0;
    }

    if (Dot_l8d3e44(touch->direction, {1.0f, 0.0f, 0.0f}) > 0.0f && (HasAny_l8d3e44(touch->field_0xb4, self->field_0x64c))) {
        fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.3f, self->field_0x638);
        static UnkSoundDesc s_desc_b;
        s_desc_b.kind.field_0x0 = 0;
        s_desc_b.path = s_cannot_a;
        s_desc_b.kind.field_0x4 = 4;
        s_desc_b.field_0x6d = true;
        SetPosition_l8d3e44(s_desc_b, self);
        s_desc_b.field_0x38 = 0.5f;
        s_desc_b.field_0x3c = 500.0f;
        s_desc_b.field_0x40 = 2000.0f;
        s_desc_b.field_0x44 = 1.0f;
        PlayOrFade_l8d3e44(self, &self->sound_a, &s_desc_b);
        return 8;
    }
    if (Dot_l8d3e44(touch->direction, {-1.0f, 0.0f, 0.0f}) > 0.0f && (HasAny_l8d3e44(touch->field_0xb4, self->field_0x650))) {
        fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.3f, self->field_0x638);
        static UnkSoundDesc s_desc_d;
        s_desc_d.kind.field_0x0 = 0;
        s_desc_d.path = s_cannot_a;
        s_desc_d.kind.field_0x4 = 4;
        s_desc_d.field_0x6d = true;
        SetPosition_l8d3e44(s_desc_d, self);
        s_desc_d.field_0x38 = 0.5f;
        s_desc_d.field_0x3c = 500.0f;
        s_desc_d.field_0x40 = 2000.0f;
        s_desc_d.field_0x44 = 1.0f;
        PlayOrFade_l8d3e44(self, &self->sound_a, &s_desc_d);
        return 8;
    }
    return 0;
}
