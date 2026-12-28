// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGrabComponent.h"
#include "reflected/CCharClassEmmyAIComponent.h"
#include "base/reflection/CClass.h"

struct UnkEmmyAI2_b62a3;
bool fn_710054aa5c(UnkEmmyAI2_b62a3* self);
bool fn_710054cfa4(UnkEmmyAI2_b62a3* self);

struct UnkCharClass_7100513174 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x5fb];
    bool field_0x603;  // 0x603
};

struct UnkEmmyAI_7100513174 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x8];
    UnkCharClass_7100513174* field_0x10;  // 0x10
};

struct UnkOwner_7100513174 {
    u8 pad_0x0[0x240];
    UnkEmmyAI_7100513174* field_0x240;  // 0x240
    u8 pad_0x248[0x18];
    void* field_0x260;  // 0x260
};

struct UnkEmmyChaseAction_7100513174 {
    u8 pad_0x0[0x18];
    UnkOwner_7100513174* field_0x18;  // 0x18
    u8 pad_0x20[0xc];
    float field_0x2c;  // 0x2c
    u8 pad_0x30[0x2c];
    float field_0x5c;  // 0x5c
};

bool fn_7100513174(UnkEmmyChaseAction_7100513174* self) {
    bool result = true;
    UnkEmmyAI_7100513174* ai = self->field_0x18->field_0x240;
    if (ai && !fn_710009d50c(ai->vf_0x0(), fn_710053b934()))
        ai = nullptr;
    if (ai) {
        UnkCharClass_7100513174* charClass = ai->field_0x10;
        if (charClass && !fn_710009d50c(charClass->vf_0x0(), fn_710051e010()))
            charClass = nullptr;
        if (fn_710054aa5c(reinterpret_cast<UnkEmmyAI2_b62a3*>(ai))) {
            float dist = self->field_0x2c;
            result = dist > 5.0f;
            if (charClass && result && charClass->field_0x603 && self->field_0x5c == 0.0f)
                result = dist > 7.5f;
        }
        if (result) {
            result = false;
            if (!fn_710054cfa4(reinterpret_cast<UnkEmmyAI2_b62a3*>(ai))) {
                void* grab = self->field_0x18->field_0x260;
                if (grab)
                    result = !fn_710113d83c(grab);
            }
        }
    }
    return result;
}
