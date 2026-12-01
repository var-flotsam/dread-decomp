// CDoorLifeComponent's unit (tools/tu_map.py unit 1376; the name is a hint): the door's reaction to being
// touched. Unless it is locked, it hands the touch to the component's own handlers; otherwise, for a touch
// from the right side (flag 0x20), plays the door's "cannot" or "blackout off" sound and adjusts the door's
// colours and cue. Names and layouts are placeholders.
#include "../../../src/game/UnkSmRequest_A5_b73.h"
#include "base/UnkAtExit.h"
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CActorComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkTU1376.h"
#include "game/sound/UnkSoundDesc.h"
#include "game/sound/UnkSoundHandle.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;

struct UnkEntityWithSound;
UnkSoundHandle fn_7100d7c2f0(UnkEntityWithSound* self, const u32* params, bool a, bool b, bool c);
struct UnkInterp_7100105d34;
void fn_71001059f0(UnkInterp_7100105d34* self, f32 time);
extern CColor4F g_unk_7172731404[3];

struct UnkDoorTouch_l8d3e44 {
    u8 pad_0x0[0x78];
    f32 direction[3];  // 0x78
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
    UnkSoundHandle sound_a;  // 0xac8
    UnkSoundHandle sound_b;  // 0xad8

    // The component's virtual handlers (vtable slots 0x1d8 to 0x1e8).
    bool vf_0x1d8(UnkDoorTouch_l8d3e44* touch) {
        return reinterpret_cast<bool (*)(UnkDoorLife_l8d3e44*, UnkDoorTouch_l8d3e44*)>(
            (*reinterpret_cast<void***>(this))[0x1d8 / 8])(this, touch);
    }
    u32 vf_0x1e0(UnkDoorTouch_l8d3e44* touch) {
        return reinterpret_cast<u32 (*)(UnkDoorLife_l8d3e44*, UnkDoorTouch_l8d3e44*)>(
            (*reinterpret_cast<void***>(this))[0x1e0 / 8])(this, touch);
    }
    void vf_0x1e8(UnkDoorTouch_l8d3e44* touch) {
        reinterpret_cast<void (*)(UnkDoorLife_l8d3e44*, UnkDoorTouch_l8d3e44*)>(
            (*reinterpret_cast<void***>(this))[0x1e8 / 8])(this, touch);
    }
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d3e44, machine) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d3e44, sound_b) == 0xad8, "layout");


static inline void SetPosition(UnkInlineSoundDesc& desc, const UnkDoorLife_l8d3e44* self) {
    desc.position[0] = self->position[0];
    desc.position[1] = self->position[1];
    desc.position[2] = self->position[2];
}

// Fades the sound the handle refers to when it still plays; starts the description otherwise.
static inline void PlayOrFade(UnkDoorLife_l8d3e44* self, UnkSoundHandle* handle, UnkSoundDesc* desc) {
    UnkDoorSound_l8d3e44* view = reinterpret_cast<UnkDoorSound_l8d3e44*>(handle);
    if (view->Playing()) {
        fn_71001059f0(view->ref->sound, 0.2f);
        return;
    }
    *handle = fn_7100d7c2f0(self->owner, reinterpret_cast<const u32*>(desc), false, true, true);
}

u32 fn_71008d3e44(UnkDoorLife_l8d3e44* self, UnkDoorTouch_l8d3e44* touch) {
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
        s_desc_a.path = s_cannot_a;
        s_desc_a.kind.field_0x4 = 4;
        s_desc_a.field_0x6d = true;
        SetPosition(s_desc_a, self);
        s_desc_a.field_0x38 = 0.7f;
        s_desc_a.field_0x3c = 500.0f;
        s_desc_a.field_0x40 = 2000.0f;
        s_desc_a.field_0x44 = 1.0f;
        PlayOrFade(self, &self->sound_b, &s_desc_a);
        return 8;
    }

    if (self->field_0x41c) {
        f32 x = touch->direction[0];
        f32 y = touch->direction[1];
        f32 z = touch->direction[2];
        if (x * 1.0f + y * 0.0f + z * 0.0f > 0.0f && (self->field_0x64c & touch->field_0xb4)) {
            fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.3f, self->field_0x638);
            static UnkSoundDesc s_desc_b;
            s_desc_b.kind.field_0x0 = 0;
            s_desc_b.path = s_cannot_b;
            s_desc_b.kind.field_0x4 = 4;
            s_desc_b.field_0x6d = true;
            SetPosition(s_desc_b, self);
            s_desc_b.field_0x38 = 0.5f;
            s_desc_b.field_0x3c = 500.0f;
            s_desc_b.field_0x40 = 2000.0f;
            s_desc_b.field_0x44 = 1.0f;
            PlayOrFade(self, &self->sound_a, &s_desc_b);
            return 8;
        }
        if (x * -1.0f + y * 0.0f + z * 0.0f > 0.0f && (self->field_0x650 & touch->field_0xb4)) {
            fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.3f, self->field_0x638);
            static UnkSoundDesc s_desc_d;
            s_desc_d.kind.field_0x0 = 0;
            s_desc_d.path = s_cannot_b;
            s_desc_d.kind.field_0x4 = 4;
            s_desc_d.field_0x6d = true;
            SetPosition(s_desc_d, self);
            s_desc_d.field_0x38 = 0.5f;
            s_desc_d.field_0x3c = 500.0f;
            s_desc_d.field_0x40 = 2000.0f;
            s_desc_d.field_0x44 = 1.0f;
            PlayOrFade(self, &self->sound_a, &s_desc_d);
            return 8;
        }
        return 0;
    }

    self->colours[0] = g_unk_7172731404[0];
    self->colours[1] = g_unk_7172731404[1];
    self->colours[2] = g_unk_7172731404[2];
    fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.3f, self->field_0x638);
    static UnkSoundDesc s_desc_c;
    s_desc_c.kind.field_0x0 = 0;
    s_desc_c.path = s_blackout;
    s_desc_c.kind.field_0x4 = 4;
    s_desc_c.field_0x6d = true;
    SetPosition(s_desc_c, self);
    s_desc_c.field_0x38 = 0.7f;
    s_desc_c.field_0x3c = 500.0f;
    s_desc_c.field_0x40 = 3000.0f;
    s_desc_c.field_0x44 = 1.3f;
    PlayOrFade(self, &self->sound_b, &s_desc_c);
    return 0;
}
