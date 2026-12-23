// CChozoRobotSoldierCannonShotAttack's unit: picks the next shot's value from the current entry by the
// shot count, or falls back to a global default when the target is not ready.
// Names and layouts are placeholders.
#include "types.h"
#include "game/UnkActor.h"

struct UnkShotEntry {
    u8 pad_0x0[0x8];
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
};

struct UnkShotTable {
    u8 pad_0x0[0xf0];
    UnkShotEntry** field_0xf0;

    UnkShotEntry* At(u32 index) const { return field_0xf0[index]; }
};

struct UnkShotTarget {
    u8 pad_0x0[0x200];
    f32 field_0x200;
};

struct UnkShotDefaults {
    u8 pad_0x0[0x2c];
    u32 field_0x2c;
};

struct UnkCannonShotAttack {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x18];
    UnkShotTable* table;
    u8 pad_0x30[0x8];
    u32 field_0x38;
    u8 pad_0x3c[0x4];
    s32 field_0x40;
    u8 pad_0x44[0x4];
    u32 field_0x48;
    u8 pad_0x4c[0x10];
    bool field_0x5c;
    bool field_0x5d;
    u8 pad_0x5e[0xe];
    u32 field_0x6c;
};
static_assert(__builtin_offsetof(UnkCannonShotAttack, field_0x6c) == 0x6c, "layout");

bool fn_71009e8524(void* component);
extern UnkShotDefaults g_tunable_char_class_chozo_robot_soldier_cannon_shot_attack;

void fn_7100466b80(UnkCannonShotAttack* self) {
    if (self->field_0x5c) {
        goto fallback;
    }
    {
        s32 count = self->field_0x40;
        if (count >= 3) {
            UnkActor* target = fn_7100d7c990(self->owner);
            if (target == nullptr || target->field_0x208 == nullptr || !fn_71009e8524(target->field_0x208) ||
                !(static_cast<UnkShotTarget*>(target->field_0x208)->field_0x200 > 2.0f)) {
                goto fallback;
            }
            count = self->field_0x40 % 2;
            if (count == 0) {
                self->field_0x38 = self->table->At(self->field_0x6c)->field_0x8;
                self->field_0x5d = false;
                return;
            }
        } else if (count == 2) {
            goto third;
        }
        if (count == 1) {
            self->field_0x38 = self->table->At(self->field_0x6c)->field_0xc;
        }
        self->field_0x5d = false;
        return;
    third:
        self->field_0x38 = self->table->At(self->field_0x6c)->field_0x10;
        self->field_0x5d = false;
        return;
    }
fallback:
    self->field_0x48 = g_tunable_char_class_chozo_robot_soldier_cannon_shot_attack.field_0x2c;
    self->field_0x5d = false;
}
