// A function in the CSceneComponent unit: runs fn_71010c4228 on the object, sets the flag at +0x44, then
// calls virtual slot 45 with the flag at +0x1b3 of the object at +0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CComponent.h"
#include "types.h"

struct UnkParent;

struct UnkSceneOwner {
    u8 unk_0x0[0x1b3];
    bool field_0x1b3;
};
struct UnkSceneComponent {
    virtual void vf_0();
    virtual void vf_1();
    virtual void vf_2();
    virtual void vf_3();
    virtual void vf_4();
    virtual void vf_5();
    virtual void vf_6();
    virtual void vf_7();
    virtual void vf_8();
    virtual void vf_9();
    virtual void vf_10();
    virtual void vf_11();
    virtual void vf_12();
    virtual void vf_13();
    virtual void vf_14();
    virtual void vf_15();
    virtual void vf_16();
    virtual void vf_17();
    virtual void vf_18();
    virtual void vf_19();
    virtual void vf_20();
    virtual void vf_21();
    virtual void vf_22();
    virtual void vf_23();
    virtual void vf_24();
    virtual void vf_25();
    virtual void vf_26();
    virtual void vf_27();
    virtual void vf_28();
    virtual void vf_29();
    virtual void vf_30();
    virtual void vf_31();
    virtual void vf_32();
    virtual void vf_33();
    virtual void vf_34();
    virtual void vf_35();
    virtual void vf_36();
    virtual void vf_37();
    virtual void vf_38();
    virtual void vf_39();
    virtual void vf_40();
    virtual void vf_41();
    virtual void vf_42();
    virtual void vf_43();
    virtual void vf_44();
    virtual void vf_45(bool value);

    u8 pad_0x8[0x10];
    UnkSceneOwner* owner;
    u8 pad_0x20[0x24];
    bool field_0x44;
};

void fn_71009f194c(UnkSceneComponent* self) {
    fn_71010c4228(reinterpret_cast<UnkParent*>(self));
    self->field_0x44 = true;
    self->vf_45(self->owner->field_0x1b3);
}
