// Two identical constructors in the CChozoRobotSoldierCannonShotAttack unit (fn_7100464980,
// fn_7100467890): CAttack's constructor fn_710036069c, two angles at +0x30 (-pi), a scale at +0x38
// (1.0), the vtable, then cleared fields up to +0x70.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/CAttack.h"
#include "types.h"


struct UnkCannonShotAttack {
    void** vtable;
    u8 base_0x8[0x28];
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    s32 field_0x40;
    u32 field_0x44;
    f32 field_0x48;
    bool field_0x4c;
    base::math::CVector3D field_0x50;
    bool field_0x5c;
    u8 pad_0x5d[2];
    u8 field_0x5f;
    void* field_0x60;
    u8 field_0x68;
    u8 pad_0x69[3];
    u32 field_0x6c;
};

static inline void ConstructCannonShotAttack(UnkCannonShotAttack* self) {
    fn_710036069c(self);
    self->vtable = g_unk_7101a383a0 + 2;
    self->field_0x30 = -3.14159274f;
    self->field_0x34 = -3.14159274f;
    self->field_0x38 = 1.0f;
    self->field_0x5f = 0;
    self->field_0x60 = nullptr;
    self->field_0x68 = 0;
    self->field_0x6c = 0;
    self->field_0x3c = 0.0f;
    self->field_0x40 = 0;
    self->field_0x44 = 0;
    self->field_0x48 = 0.0f;
    self->field_0x4c = false;
    self->field_0x50 = {};
    self->field_0x5c = false;
}

void CChozoRobotSoldierCannonShotAttack_Construct(UnkCannonShotAttack* self) {
    ConstructCannonShotAttack(self);
}

void fn_7100467890(UnkCannonShotAttack* self) {
    ConstructCannonShotAttack(self);
}
