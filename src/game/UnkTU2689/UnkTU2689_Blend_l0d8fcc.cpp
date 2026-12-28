// Unit 2689 (CPlayerMovement): when the movement's checks at vf_0x3e8 and fn_71010d9058 pass, runs
// vf_0x3f0 and moves the pose's second position halfway towards its first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMovement_l0d8fcc {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18();
    virtual void vf_0x20(); virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38();
    virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58();
    virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78();
    virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98();
    virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8();
    virtual void vf_0xc0(); virtual void vf_0xc8(); virtual void vf_0xd0(); virtual void vf_0xd8();
    virtual void vf_0xe0(); virtual void vf_0xe8(); virtual void vf_0xf0(); virtual void vf_0xf8();
    virtual void vf_0x100(); virtual void vf_0x108(); virtual void vf_0x110(); virtual void vf_0x118();
    virtual void vf_0x120(); virtual void vf_0x128(); virtual void vf_0x130(); virtual void vf_0x138();
    virtual void vf_0x140(); virtual void vf_0x148(); virtual void vf_0x150(); virtual void vf_0x158();
    virtual void vf_0x160(); virtual void vf_0x168(); virtual void vf_0x170(); virtual void vf_0x178();
    virtual void vf_0x180(); virtual void vf_0x188(); virtual void vf_0x190(); virtual void vf_0x198();
    virtual void vf_0x1a0(); virtual void vf_0x1a8(); virtual void vf_0x1b0(); virtual void vf_0x1b8();
    virtual void vf_0x1c0(); virtual void vf_0x1c8(); virtual void vf_0x1d0(); virtual void vf_0x1d8();
    virtual void vf_0x1e0(); virtual void vf_0x1e8(); virtual void vf_0x1f0(); virtual void vf_0x1f8();
    virtual void vf_0x200(); virtual void vf_0x208(); virtual void vf_0x210(); virtual void vf_0x218();
    virtual void vf_0x220(); virtual void vf_0x228(); virtual void vf_0x230(); virtual void vf_0x238();
    virtual void vf_0x240(); virtual void vf_0x248(); virtual void vf_0x250(); virtual void vf_0x258();
    virtual void vf_0x260(); virtual void vf_0x268(); virtual void vf_0x270(); virtual void vf_0x278();
    virtual void vf_0x280(); virtual void vf_0x288(); virtual void vf_0x290(); virtual void vf_0x298();
    virtual void vf_0x2a0(); virtual void vf_0x2a8(); virtual void vf_0x2b0(); virtual void vf_0x2b8();
    virtual void vf_0x2c0(); virtual void vf_0x2c8(); virtual void vf_0x2d0(); virtual void vf_0x2d8();
    virtual void vf_0x2e0(); virtual void vf_0x2e8(); virtual void vf_0x2f0(); virtual void vf_0x2f8();
    virtual void vf_0x300(); virtual void vf_0x308(); virtual void vf_0x310(); virtual void vf_0x318();
    virtual void vf_0x320(); virtual void vf_0x328(); virtual void vf_0x330(); virtual void vf_0x338();
    virtual void vf_0x340(); virtual void vf_0x348(); virtual void vf_0x350(); virtual void vf_0x358();
    virtual void vf_0x360(); virtual void vf_0x368(); virtual void vf_0x370(); virtual void vf_0x378();
    virtual void vf_0x380(); virtual void vf_0x388(); virtual void vf_0x390(); virtual void vf_0x398();
    virtual void vf_0x3a0(); virtual void vf_0x3a8(); virtual void vf_0x3b0(); virtual void vf_0x3b8();
    virtual void vf_0x3c0(); virtual void vf_0x3c8(); virtual void vf_0x3d0(); virtual void vf_0x3d8();
    virtual void vf_0x3e0();
    virtual bool vf_0x3e8();
    virtual void vf_0x3f0();
};

struct UnkVec_l0d8fcc {
    f32 x, y, z;
    UnkVec_l0d8fcc(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
    UnkVec_l0d8fcc operator+(const UnkVec_l0d8fcc& o) const {
        return UnkVec_l0d8fcc(x + o.x, y + o.y, z + o.z);
    }
    UnkVec_l0d8fcc operator*(f32 s) const { return UnkVec_l0d8fcc(x * s, y * s, z * s); }
};

struct UnkPose_l0d8fcc {
    UnkVec_l0d8fcc Pos() const { return UnkVec_l0d8fcc(x, y, z); }
    UnkVec_l0d8fcc Blend() const { return UnkVec_l0d8fcc(blend_x, blend_y, blend_z); }

    u8 pad_0x0[0x10];
    f32 x;  // 0x10
    u8 pad_0x14[0xc];
    f32 y;  // 0x20
    u8 pad_0x24[0xc];
    f32 z;  // 0x30
    u8 pad_0x34[0x90];
    f32 blend_x;  // 0xc4
    u8 pad_0xc8[0xc];
    f32 blend_y;  // 0xd4
    u8 pad_0xd8[0xc];
    f32 blend_z;  // 0xe4
};

bool fn_71010d9058(UnkMovement_l0d8fcc* self);

void fn_71010d8fcc(UnkMovement_l0d8fcc* self, UnkPose_l0d8fcc* pose) {
    if (!self->vf_0x3e8() || !fn_71010d9058(self))
        return;
    self->vf_0x3f0();
    UnkVec_l0d8fcc mid = (pose->Blend() + pose->Pos()) * 0.5f;
    pose->blend_x = mid.x;
    pose->blend_y = mid.y;
    pose->blend_z = mid.z;
}
