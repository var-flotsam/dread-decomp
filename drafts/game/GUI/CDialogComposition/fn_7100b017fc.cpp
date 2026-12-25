// GUI::CDialogComposition's unit: fn_7100b017fc binds input events 0x11 and 0x12 of the composition to the
// handler that passes them to the label or closes the page.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "types.h"

struct UnkGuiEvent;

struct UnkDialogInputs_lb017fc {
    void CDialogComposition_PassEventToLabelOrClosePage(UnkGuiEvent* event);
};

void fn_7100b026cc(UnkDialogInputs_lb017fc* composition, const s32* id,
                   const std::function<void(UnkGuiEvent*)>& f, void* unk, u32 flags);

static inline void BindPassEvent(UnkDialogInputs_lb017fc* self, const s32& id) {
    using std::placeholders::_1;
    if (self)
        fn_7100b026cc(self, &id,
                      std::bind(&UnkDialogInputs_lb017fc::CDialogComposition_PassEventToLabelOrClosePage, self, _1),
                      nullptr, 2);
}

void fn_7100b017fc(UnkDialogInputs_lb017fc* self) {
    s32 id = 0x11;
    BindPassEvent(self, id);
    id = 0x12;
    BindPassEvent(self, id);
}
