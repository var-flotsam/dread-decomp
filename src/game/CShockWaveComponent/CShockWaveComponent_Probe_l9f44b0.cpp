// CShockWaveComponent (unit 1505): takes the wave's direction from a virtual, hands it on for three kinds,
// then casts a ray from just above the owner's position along it and flags +0x292 on a hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "types.h"

struct UnkShockWaveOwner_l9f44b0 {
    u8 pad_0x0[0x44];
    f32 pos_x;
    u8 pad_0x48[0xc];
    f32 pos_y;
    u8 pad_0x58[0xc];
    f32 pos_z;

    base::math::Vector3 GetPosition() const { return base::math::Vector3(pos_x, pos_y, pos_z); }
};

struct UnkShockWaveMaskSource_l9f44b0 {
    u8 pad_0x0[0x3c8];
    u32 mask;
};

struct UnkShockWaveActorData_l9f44b0 {
    u8 pad_0x0[0x218];
    UnkShockWaveMaskSource_l9f44b0* mask_source;
};

struct UnkShockWaveActor_l9f44b0 {
    u8 pad_0x0[0x10];
    UnkShockWaveActorData_l9f44b0* data;
};

struct UnkShockWave_l9f44b0 {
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
    virtual base::math::Vector3 GetDirection();  // 0x170

    u8 pad_0x8[0x28];
    UnkShockWaveOwner_l9f44b0* owner;  // 0x30
    u8 pad_0x38[0x118];
    bool active;  // 0x150
    u8 pad_0x151[0x77];
    UnkShockWaveActor_l9f44b0* actor;  // 0x1c8
    u8 pad_0x1d0[0xb4];
    f32 range;  // 0x284
    u8 pad_0x288[0xa];
    bool hit;  // 0x292
};
static_assert(__builtin_offsetof(UnkShockWave_l9f44b0, active) == 0x150, "active");
static_assert(__builtin_offsetof(UnkShockWave_l9f44b0, actor) == 0x1c8, "actor");
static_assert(__builtin_offsetof(UnkShockWave_l9f44b0, range) == 0x284, "range");
static_assert(__builtin_offsetof(UnkShockWave_l9f44b0, hit) == 0x292, "hit");

void fn_71009f45e4(UnkShockWave_l9f44b0* self, u32 kind, const base::math::Vector3* dir);

// Casts a ray from just above the owner along `dir`, as far as the range; flags a hit.
inline void ProbeAlong(UnkShockWave_l9f44b0* self, const base::math::Vector3& dir) {
    if (!self->active)
        return;
    UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
    if (!scenario)
        return;
    void* tree = scenario->field_0x820;
    if (!tree)
        return;
    UnkShockWaveActor_l9f44b0* actor = self->actor;
    if (!actor || !actor->data)
        return;
    UnkShockWaveMaskSource_l9f44b0* source = actor->data->mask_source;
    u32 mask = source ? source->mask : 1;
    base::math::Vector3 from = self->owner->GetPosition();
    from.y += 1.0f;
    f32 range = self->range;
    base::math::Vector3 to(from.x + range * dir.x, from.y + range * dir.y, from.z + range * dir.z);
    if (fn_7100d5b714(tree, mask, &from, &to, nullptr, true, false, 0.1f))
        self->hit = true;
}

void fn_71009f44b0(UnkShockWave_l9f44b0* self) {
    base::math::Vector3 dir = self->GetDirection();
    fn_71009f45e4(self, 1, &dir);
    fn_71009f45e4(self, 4, &dir);
    fn_71009f45e4(self, 2, &dir);
    ProbeAlong(self, dir);
}
