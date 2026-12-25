// Unit 2702 (hint CAIComponent): resets an AI component's whole state: its base, its pending lists, its
// request and its owner's flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/UnkEmptyDtorElem.h"
#include "game/CComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkTU108.h"
#include "types.h"

struct UnkResetEntry_l0ff3c8 {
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
};

struct UnkResetFlag_l0ff3c8 {
    u8 pad_0x0[0x35c];
    bool field_0x35c;
};

struct UnkResetPart_l0ff3c8 {
    u8 pad_0x0[0x138];
    UnkResetFlag_l0ff3c8* field_0x138;
};

struct UnkResetSlot_l0ff3c8 {
    u8 pad_0x0[0x50];
    UnkResetPart_l0ff3c8* field_0x50;
};

struct UnkResetOwner_l0ff3c8 {
    u8 pad_0x0[0x228];
    UnkResetSlot_l0ff3c8* field_0x228;
};

struct UnkResetPath_l0ff3c8 {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
    u8 pad_0xc[0x1c];
    u32 field_0x28;
    bool field_0x2c;
    bool field_0x2d;
};

struct UnkResetRequest_l0ff3c8 {
    bool pending;  // 0x0
    u32 field_0x4;
    u8 pad_0x8[0x10];
    u32 field_0x18;
    u8 pad_0x1c[0x24];
    u32 field_0x40;
};

struct UnkResetAI_l0ff3c8 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkResetOwner_l0ff3c8* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkResetPath_l0ff3c8 path;  // 0x68
    u8 pad_0x98[0x20];
    u32 field_0xb8;
    u8 pad_0xbc[0x1c];
    u32* field_0xd8;
    u32 field_0xe0;
    u8 pad_0xe4[0x1c];
    u32 field_0x100;
    u8 pad_0x104[0x1004];
    u64 field_0x1108;
    u8 pad_0x1110[0x508];
    base::UnkCountedArray<UnkResetEntry_l0ff3c8*, 25> entries;  // 0x1618
    u8 pad_0x16e4[0x4];
    UnkResetPath_l0ff3c8 otherPath;  // 0x16e8
    u8 pad_0x1718[0x190];
    u8 field_0x18a8[8];
    u8 pad_0x18b0[0x12c60];
    UnkResetRequest_l0ff3c8 request;  // 0x14510

    void vf_0x2f0() { reinterpret_cast<void (*)(UnkResetAI_l0ff3c8*)>(vtable[0x2f0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkResetAI_l0ff3c8, otherPath) == 0x16e8, "layout");
static_assert(__builtin_offsetof(UnkResetAI_l0ff3c8, request) == 0x14510, "layout");

void fn_71010ff3c8(UnkResetAI_l0ff3c8* self) {
    fn_71010c4230(reinterpret_cast<UnkHandleOwner_71010c4230*>(self));
    self->path.count = 0;
    self->path.field_0x28 = 0;
    self->path.field_0x2c = false;
    self->path.field_0x2d = true;
    self->field_0xb8 = 0;
    for (u64 i = 0; i < self->field_0xe0; i++)
        fn_71002874dc(&self->field_0xd8[i]);
    self->field_0xe0 = 0;
    self->field_0x100 = 0;
    fn_7100119f98(reinterpret_cast<UnkTileOutline*>(&self->path), false);
    UnkWeakTarget** item = reinterpret_cast<UnkWeakTarget**>(&self->owner);
    self->field_0x1108 = 0;
    fn_7100874460(self->field_0x18a8, item);
    self->otherPath.count = 0;
    self->otherPath.field_0x28 = 0;
    self->otherPath.field_0x2c = false;
    self->otherPath.field_0x2d = true;
    bool pending = self->request.pending;
    self->request.field_0x18 = 0;
    self->request.field_0x40 = 0;
    if (pending) {
        self->request.pending = false;
        self->request.field_0x4 = 0;
        self->vf_0x2f0();
    }
    for (UnkResetEntry_l0ff3c8** it = self->entries.begin(); it != self->entries.end(); ++it)
        (*it)->vf_0x50();
    UnkResetSlot_l0ff3c8* slot = self->owner->field_0x228;
    if (slot && slot->field_0x50)
        slot->field_0x50->field_0x138->field_0x35c = true;
}
