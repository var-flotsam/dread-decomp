// Unit 2571 of tools/tu_map.py: the video list steps to its next entry (labels cleared, the next
// caption shown or its video started).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkGuiS7.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "engine/scene/UnkToggle.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2578.h"
#include "types.h"

using base::global::CRntString;

struct UnkVideoManager;
struct UnkVideoManager_f020d4;
void fn_7100f02170(UnkVideoManager_f020d4* self, u32 id);

static inline UnkVideoManager* VideoManager() {
    UnkVideoManager* m = g_unk_7101d47320;
    if (!m) {
        m = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(m);
        g_unk_7101d47320 = m;
    }
    return m;
}

struct UnkVideoEntry_b0166 {
    u32 video;
    u32 field_0x4;
};

struct UnkToggleHolder_b0166 {
    u8 pad_0x0[0x18];
    u8 toggle[0xf9];  // 0x18
};

struct UnkVideoList_b0166 {
    u8 pad_0x0[8];
    u32 count;  // 0x8
    u8 pad_0xc[0x1c];
    u64 field_0x28;
    UnkToggleHolder_b0166* holder;  // 0x30
    UnkGuiDisplayObject* field_0x38;
    UnkGuiDisplayObject* field_0x40;
    u32 field_0x48;
    u8 pad_0x4c[0xc];
    bool field_0x58;
    bool field_0x59;
};

void fn_7100ec9a24(UnkVideoList_b0166* self);

struct UnkVideoList_lec9b60 : UnkVideoList_b0166 {};

struct UnkVideoStep_lec9b60 {
    u8 pad_0x0[8];
    u32 count;
    u8 pad_0xc[0x1c];
    u32 index;  // 0x28
    u32 state;  // 0x2c
    UnkToggleHolder_b0166* holder;
    UnkGuiDisplayObject* current;  // 0x38
    UnkGuiDisplayObject* next;     // 0x40
    u32 field_0x48;
    u8 pad_0x4c[0x10];
    f32 field_0x5c;
};

struct UnkWhite_lec9b60 {
    f32 r = 1.0f, g = 1.0f, b = 1.0f, a = 0.0f;
};

void fn_7100ec9b60(UnkVideoStep_lec9b60* self) {
    auto* list = reinterpret_cast<UnkVideoList_b0166*>(self);
    UnkVideoEntry_b0166* cur = fn_7100ec9780(list, self->index);
    UnkGuiDisplayObject* label = self->current;
    self->index++;
    fn_71011ec424(label, CRntString(g_empty_text));
    fn_71011cdce8(self->current, false);
    fn_71011cdc30(self->current, false);
    fn_71011cdce8(self->next, false);
    fn_71011cdc30(self->next, false);
    if (self->index >= self->count) {
        fn_7100f011c4(VideoManager(), cur->video);
        fn_7100f00f4c(VideoManager(), cur->video, true);
        fn_7100ec9a24(list);
        return;
    }
    UnkVideoEntry_b0166* next = fn_7100ec9780(list, self->index);
    if (cur->video == next->video) {
        fn_71011ecfbc(static_cast<UnkGuiLabel*>(self->current),
                      *reinterpret_cast<const base::global::CStrId*>(next + 1));
        fn_71011cdce8(self->current, true);
        fn_71011cdc30(self->current, true);
        self->current->vf_0xa0();
        fn_71011cdce8(self->next, false);
        fn_71011cdc30(self->next, false);
        self->state = 3;
        fn_710020ac34(reinterpret_cast<UnkToggle*>(self->holder->toggle), true);
        auto* shown = reinterpret_cast<unk_gui::UnkGuiObj*>(self->current);
        UnkWhite_lec9b60 white;
        unk_gui::fn_71011cfc24(shown, reinterpret_cast<const unk_gui::UnkColor&>(white), 1);
        self->field_0x5c = 0.5f;
    } else {
        self->state = 0;
        fn_7100f02170(reinterpret_cast<UnkVideoManager_f020d4*>(VideoManager()), cur->video);
        fn_7100f011c4(VideoManager(), cur->video);
        fn_7100f00f4c(VideoManager(), cur->video, true);
        if (!fn_7100f00a24(VideoManager(), next->video))
            fn_7100f01838(VideoManager(), next->video);
    }
    self->field_0x48 = next->field_0x4;
}
