// A message handler: for a message that carries a non-empty string id (the one in the message's
// payload, or the default id), switches the handler's state word at +0x30 to 3 (kind-3 message,
// id of the first known hash) or to 5 (kind-1 message, id of the second known hash).
// Always returns 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkMessage.h"
#include "game/UnkPayload.h"
#include "types.h"

using base::global::CStrId;

struct UnkHashedString {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkHandler_390860 {
    u8 pad_0x0[0x2c];
    u32 field_0x2c;
    // Union members: the original reloads the message kind after the stores.
    union {
        u32 field_0x30;
    };
    union {
        u32 field_0x34;
    };
};

u32 CScaredAction_SetStateFromMessageId(UnkHandler_390860* self, UnkMessage* message) {
    const CStrId* id = &base::global::CStrId::Empty();
    if (message->field_0x8) {
        UnkPayload* inner = message->field_0x8->field_0x10;
        id = inner ? &inner->field_0x38 : id;
    }
    base::global::StringPoolEntry* data = id->data;
    if (data == &g_string_pool->empty)
        return 1;
    u32 kind = message->field_0x0;
    if (kind == 3) {
        if (reinterpret_cast<UnkHashedString*>(data)->field_0x30 != 0x14d8371df8520610ull)
            return 1;
        self->field_0x30 = 3;
        u32 old = self->field_0x2c;
        self->field_0x34 = old;
        kind = message->field_0x0;
    }
    if (kind == 1) {
        if (reinterpret_cast<UnkHashedString*>(id->data)->field_0x30 != 0x40cef973c887bdc4ull)
            return 1;
        self->field_0x30 = 5;
    }
    return 1;
}
