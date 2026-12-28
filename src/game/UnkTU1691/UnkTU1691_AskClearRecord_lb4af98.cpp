// Unit 1691: the boss rush menu button's prompt asking, on the main menu's pop-up composition, whether to
// clear the record of the button's mode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkMapCallback_ovb0090;
struct UnkGuiComposition_ovb0090;

char* fn_7100b4cbb4(char* p0);
char* fn_7100b4cc3c(char* p0);

struct UnkClearRecordButton_lb4af98 {
    u8 pad_0x0[0x10];
    s32 mode;  // 0x10
    u8 pad_0x14[0xbd];
    bool field_0xd1;
    bool field_0xd2;
};

// A callback: an object and a function to call on it.
struct UnkClearRecordCallback_lb4af98 {
    UnkClearRecordButton_lb4af98* object;
    char* (*function)(char*);

    UnkClearRecordCallback_lb4af98(UnkClearRecordButton_lb4af98* o, char* (*f)(char*)) : object(o), function(f) {}
    UnkClearRecordCallback_lb4af98(const UnkClearRecordCallback_lb4af98& other)
        : object(other.object), function(other.function) {}
};

struct UnkMainMenu_lb4af98 {
    u8 pad_0x0[0x540];
    ReflectedObject* popup;  // 0x540
};

// Puts a question up on the pop-up composition, with a callback for each answer.
static inline void ShowPrompt(ReflectedObject* popup, const CStrId& text, const CStrId& accept, const CStrId& back,
                              UnkClearRecordCallback_lb4af98 on_accept, UnkClearRecordCallback_lb4af98 on_back) {
    CPopUpComposition_ShowAcceptBackPrompt(reinterpret_cast<UnkGuiComposition_ovb0090*>(popup), &text, &accept, &back,
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&on_accept),
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&on_back), 0, -1.0f);
}

void fn_7100b4af98(UnkClearRecordButton_lb4af98* self) {
    if (!self->field_0xd1 && !self->field_0xd2)
        return;
    ReflectedObject* object = fn_7100e033a8(g_unk_7101d47310);
    UnkMainMenu_lb4af98* menu = fn_710009d50c(object->refl_GetDynamicClass(), fn_7100b34230())
                                    ? reinterpret_cast<UnkMainMenu_lb4af98*>(object)
                                    : nullptr;
    ReflectedObject* popup = menu->popup;
    if (!popup || !fn_710009d50c(popup->refl_GetDynamicClass(), fn_7100b5e368()))
        return;
    CStrId back("#GUI_B_BACK", true);
    CStrId accept("#GUI_A_ACCEPT", true);
    CStrId text;
    switch (self->mode) {
    case 0:
        text.ReleaseAndTake(CStrId("#GUI_BOSSRUSH_PROMPT_CLEAR_RECORD_BOSSRUSH", true));
        break;
    case 1:
        text.ReleaseAndTake(CStrId("#GUI_BOSSRUSH_PROMPT_CLEAR_RECORD_SURVIVAL", true));
        break;
    case 2:
        text.ReleaseAndTake(CStrId("#GUI_BOSSRUSH_PROMPT_CLEAR_RECORD_DREADRUSH", true));
        break;
    }
    ShowPrompt(popup, text, accept, back, UnkClearRecordCallback_lb4af98(self, fn_7100b4cbb4),
               UnkClearRecordCallback_lb4af98(self, fn_7100b4cc3c));
}
