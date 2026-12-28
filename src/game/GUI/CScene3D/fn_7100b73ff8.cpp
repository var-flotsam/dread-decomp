// GUI::CScene3D's unit (tools/tu_map.py). fn_7100b73ff8, a GUI handler: after the base handling
// (fn_71011cf75c), an event of kind 2 runs fn_7100b73624 and then fn_7100b72e5c, with the flag at
// 0x468 when the flag at 0x3c of the screen's derived state (fn_71011cde14) and the object at 0x330
// are both set (else false). fn_7100b73624 fits the scene's own viewport into its parent's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiAnchor.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiPos.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "types.h"

struct UnkGuiEvent_b73ff8 {
    u8 unk_0x0[0x20];
    u64 kind;
};

// The screen: a display object (game/UnkGuiDisplayObject.h) with the members read here.
struct UnkGuiScreen : UnkGuiDisplayObject {
    u8 unk_0x198[0x198];
    void* field_0x330;
    u8 unk_0x338[0x130];
    u8 field_0x468;
    u8 unk_0x469[0x9e8];
    bool field_0xe51;  // the scene has a viewport of its own
};
static_assert(__builtin_offsetof(UnkGuiScreen, field_0x330) == 0x330, "UnkGuiScreen placeholder layout");
static_assert(__builtin_offsetof(UnkGuiScreen, field_0x468) == 0x468, "UnkGuiScreen placeholder layout");
static_assert(__builtin_offsetof(UnkGuiScreen, field_0xe51) == 0xe51, "UnkGuiScreen placeholder layout");

// A rectangle in pixels of a render layer, and two floats after it.
struct UnkViewport_b73624 {
    s32 x = 0;
    s32 y = 0;
    s32 width = 0;
    s32 height = 0;
    f32 field_0x10 = 0.0f;
    f32 field_0x14 = 1.0f;
};

void fn_71011cf75c(UnkGuiScreen* self, UnkGuiEvent_b73ff8* event);
void fn_7100b73624(UnkGuiScreen* self);
void fn_7100b72e5c(UnkGuiScreen* self, bool flag);
// The viewport of a render layer: read (fn_7100219bd4) and set (fn_7100219c30).
void fn_7100219bd4(UnkRenderManager* self, UnkViewport_b73624* viewport, u32 layer);
void fn_7100219c30(UnkRenderManager* self, const UnkViewport_b73624* viewport, u32 layer);
UnkLabelVec2 fn_71011b80b8(s32 key, const UnkLabelVec2& v);  // src/game/GUI/CGUIManager/CGUIManager.cpp
UnkGuiPos fn_71011f6344(const UnkGuiAnchor* self);           // src/game/UnkGuiAnchor.cpp

void fn_7100b73624(UnkGuiScreen* self) {
    UnkGuiObjectState* state = fn_71011cde14(self);
    if (!self->field_0xe51)
        return;
    if (!self->field_0x120)
        return;
    if (state->stage_key == 0x7fffffff)
        return;

    // The parent's layer gives the area the scene's own viewport sits in.
    UnkViewport_b73624 parent_viewport;
    UnkGuiObjectState* parent_state = fn_71011cde14(self->field_0x120);
    fn_7100219bd4(g_unk_7101d47300, &parent_viewport, parent_state->stage_key);

    UnkViewport_b73624 viewport;
    UnkLabelVec2 pos = fn_71011b80b8(parent_state->stage_key, fn_71011f6344(&state->field_0x0));
    UnkLabelVec2 size = fn_71011b80b8(parent_state->stage_key,
                                      UnkLabelVec2(state->field_0x14.x * state->field_0x1c.x,
                                                   state->field_0x14.y * state->field_0x1c.y));
    viewport.x = parent_viewport.x + (s32)(pos.x + 0.5f);
    viewport.y = parent_viewport.y + (s32)(pos.y + 0.5f);
    viewport.width = (s32)(size.x + 0.5f);
    viewport.height = (s32)(size.y + 0.5f);
    fn_7100219c30(g_unk_7101d47300, &viewport, state->stage_key);
    fn_7100219da4(g_unk_7101d47300, false, true, state->stage_key);
}

void fn_7100b73ff8(UnkGuiScreen* self, UnkGuiEvent_b73ff8* event) {
    fn_71011cf75c(self, event);
    if (event->kind != 2)
        return;
    fn_7100b73624(self);
    fn_7100b72e5c(self, fn_71011cde14(self)->field_0x3c && self->field_0x330 && self->field_0x468 != 0);
}
