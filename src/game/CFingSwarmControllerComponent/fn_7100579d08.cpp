// Handler for a message: unless fn_710074ddd8 already handles it, accepts only the one whose type
// (the value at +0x30 of the message's first field) is the expected hash, then flips the sign of the
// float at +0x6c, clears the byte at +0x180, finds the billboard component under the owner's +0xe8
// and starts the effect keyed by the value at +0x30 of its +0xd0 (creating the global manager on first
// use), and sets the float at +0x64 to 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU2560.h"
#include "types.h"
#include "game/UnkTarget.h"

using base::reflection::CClass;

struct UnkKeyHolder {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkBillboard_579d08 {
    void** vtable;
    u8 pad_0x8[0xc8];
    UnkKeyHolder* field_0xd0;
};

struct UnkChain2 {
    u8 pad_0x0[0x10];
    UnkBillboard_579d08* field_0x10;
};

struct UnkChain1 {
    u8 pad_0x0[0x10];
    UnkChain2* field_0x10;
};

struct UnkSelf_7100579d08 {
    u8 pad_0x0[0xe8];
    UnkChain1* field_0xe8;
};

struct UnkTypeRef {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkMessage_579d08 {
    UnkTypeRef* field_0x0;
};


extern u8 g_unk_7101649f60[];

bool fn_7100579d08(UnkSelf_7100579d08* self, UnkTarget* target, UnkMessage_579d08* message) {
    if (fn_710074ddd8(self, target, message))
        return true;
    if (message->field_0x0->field_0x30 != 0xfab221522cf4e099ull)
        return false;
    target->field_0x6c = -target->field_0x6c;
    target->field_0x180 = 0;
    UnkBillboard_579d08* obj = self->field_0xe8->field_0x10->field_0x10;
    UnkBillboard_579d08* billboard =
        obj && fn_710009d50c(reinterpret_cast<const CClass* (*)(UnkBillboard_579d08*)>(obj->vtable[0])(obj), fn_710072be34()) ? obj
                                                                                                          : nullptr;
    void* manager = g_unk_71726da048;
    if (!manager) {
        manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    u64 key = billboard->field_0xd0->field_0x30;
    fn_7100745440(reinterpret_cast<UnkUnit2560Element*>(target), fn_7100e1cb50(manager, &key, g_unk_7101649f60), 0);
    target->field_0x64 = 1.0f;
    return true;
}
