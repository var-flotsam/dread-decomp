// GUI::CDialogComposition's unit: fn_7100b017fc binds input events 0x11 and 0x12 of the composition to the
// handler that passes them to the label or closes the page.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "game/UnkBoundFunction.h"
#include "types.h"

struct UnkGuiDisplayObject;
struct UnkGuiEvent;

struct UnkDialogInputs_lb017fc {
    void CDialogComposition_PassEventToLabelOrClosePage(UnkGuiEvent* event);
};

void fn_7100b026cc(UnkDialogInputs_lb017fc* composition, const s32* id,
                   const std::function<void(UnkGuiEvent*)>& f, void* unk, u32 flags);

extern char g_unk_7101a9a1b8[];  // the vtable of a bound handler's callable

static inline void BindPassEvent(UnkDialogInputs_lb017fc* self, const s32& id) {
    if (self)
        fn_7100b026cc(self, &id,
                      UnkBoundFunction<g_unk_7101a9a1b8, void (UnkDialogInputs_lb017fc::*)(UnkGuiEvent*),
                                       UnkDialogInputs_lb017fc>(
                          &UnkDialogInputs_lb017fc::CDialogComposition_PassEventToLabelOrClosePage, self)
                          .As<std::function<void(UnkGuiEvent*)>>(),
                      nullptr, 2);
}

void fn_7100b017fc(UnkGuiDisplayObject* dialog) {
    auto* self = reinterpret_cast<UnkDialogInputs_lb017fc*>(dialog);
    s32 id = 0x11;
    BindPassEvent(self, id);
    id = 0x12;
    BindPassEvent(self, id);
}
