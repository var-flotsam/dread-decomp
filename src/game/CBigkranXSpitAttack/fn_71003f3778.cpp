// CBigkranXSpitAttack's event handler: always reports the event handled. When it is a type-1
// event named like the first id of the unit initialiser (fn_71003f4220), and the attack's owner has
// the sub-object at +0x220, forwards a request to that.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CBigkranXSpitAttack.h"

using base::global::StrIdBase;

struct UnkEventSource_3f3778 {
    u8 pad_0x0[0x10];
    UnkEventSource_3f3778* field_0x10;
    u8 pad_0x18[0x20];
    StrIdBase field_0x38;
};

struct UnkSpitEvent {
    s32 field_0x0;
    u8 pad_0x4[4];
    UnkEventSource_3f3778* field_0x8;
};

struct UnkSpitOwnerObject {
    u8 pad_0x0[0x220];
    void* field_0x220;
};

struct UnkSpitHandler {
    u8 pad_0x0[0x8];
    UnkSpitOwnerObject* field_0x8;
};

bool fn_71003f3778(UnkSpitHandler* self, UnkSpitEvent* event) {
    const StrIdBase* name = &base::global::CStrId::Empty();
    if (event->field_0x8) {
        UnkEventSource_3f3778* source = event->field_0x8->field_0x10;
        name = source ? &source->field_0x38 : name;
    }
    base::global::StringPoolEntry* id = name->data;
    if (id != &g_string_pool->empty && event->field_0x0 == 1 && id == g_unk_71726c2888[0].data) {
        if (self->field_0x8) {
            if (void* target = self->field_0x8->field_0x220)
                UnkSpitSend(target, 0x457b169dc49ad046, 0xf4061ff25a2163d6);
        }
    }
    return true;
}
