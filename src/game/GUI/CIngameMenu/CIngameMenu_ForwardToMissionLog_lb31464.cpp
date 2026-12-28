// Unit 1681 (GUI::CIngameMenu): passes a copy of a message (a word, a string id and a list of string
// ids) on to fn_7100b30fa0, which hands it to the mission log.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkPooledStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkHandleMenu.h"
#include "game/UnkIngameMenuMsg.h"
#include "types.h"

using base::global::CStrId;

struct UnkObject_lb30fa0 {
    void** vtable;

    const base::reflection::CClass* Type() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkObject_lb30fa0*)>(vtable[0])(this);
    }
};
struct UnkObjRef_lb30fa0 {
    u8 unk_0x0[0x10];
    UnkObject_lb30fa0* obj;
};
struct UnkIngameMenu_lb30fa0 {
    u8 unk_0x0[0x490];
    UnkObjRef_lb30fa0* field_0x490;
};

void fn_7100b58f24(UnkObject_lb30fa0* log, UnkMsg_lb30fa0 msg);

static inline UnkObject_lb30fa0* MissionMenu(UnkIngameMenu_lb30fa0* self) {
    UnkObjRef_lb30fa0* ref = self->field_0x490;
    return ref ? ref->obj : nullptr;
}

bool fn_7100b30fa0(UnkIngameMenu_lb30fa0* self, UnkMsg_lb30fa0 msg) {
    UnkObject_lb30fa0* menu = MissionMenu(self);
    if (!menu) {
        CIngameMenu_SetUpMissionMenuComposition(reinterpret_cast<UnkHandleMenu<0x490>*>(self));
        menu = MissionMenu(self);
    }
    UnkObject_lb30fa0* log = nullptr;
    if (menu && fn_710009d50c(menu->Type(), fn_7100b54a10()))
        log = menu;
    fn_7100b58f24(log, msg);
    return false;
}

bool fn_7100b31464(UnkIngameMenu_lb30fa0* self, UnkMsg_lb30fa0 msg) {
    fn_7100b30fa0(self, msg);
    return false;
}
