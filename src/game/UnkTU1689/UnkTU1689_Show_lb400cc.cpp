// Unit 1689 (GUI::CMapMenuController area): shows the map menu panel, with the remaining-emmis counter
// ("left/7") when the game's blackboard asks for it, highlights the background and plays the open sound.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkItemProperties.h"
#include "game/UnkSoundHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU46.h"
#include "game/UnkTU57.h"
#include "game/nn/time.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapMenuPanel;
void fn_7100b40434(UnkMapMenuPanel* self, bool instant, f32 dt);

struct UnkGuiObjectRef {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* object;
};

struct UnkMapMenu_lb400cc {
    void** vtable;
    u8 pad_0x8[0x234 - 0x8];
    s32 state;                       // +0x234
    UnkGuiObjectRef* background_ref;  // +0x238
    u8 pad_0x240[0x360 - 0x240];
    UnkGuiObjectRef* counter_ref;     // +0x360
    UnkGuiObjectRef* counter_label_ref;  // +0x368

    UnkGuiDisplayObject* Background() const { return background_ref ? background_ref->object : nullptr; }
    UnkGuiDisplayObject* Counter() const { return counter_ref ? counter_ref->object : nullptr; }
    UnkGuiDisplayObject* CounterLabel() const { return counter_label_ref ? counter_label_ref->object : nullptr; }
};
static_assert(__builtin_offsetof(UnkMapMenu_lb400cc, counter_label_ref) == 0x368, "layout");

// A runtime string built empty out of line.
struct UnkText_lb400cc {
    char* data;
    u8 pad_0x8[0x28];

    UnkText_lb400cc() { fn_710007e6c4(this); }
    ~UnkText_lb400cc() { CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(this)); }
    UnkMissionLogName_ovb0079* Name() { return reinterpret_cast<UnkMissionLogName_ovb0079*>(this); }
};

// Reads the flag `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadFlag_lb400cc(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                    bool* out) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &qid.id, out);
}

// Reads the int `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadInt_lb400cc(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                   s32* out) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395a30(s, &qid.id, out);
}

static inline UnkSoundHolder* SoundHolder_lb400cc() {
    UnkSoundHolder* holder = g_unk_7101d47340;
    if (!holder) {
        holder = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    return holder;
}

void fn_7100b400cc(UnkMapMenu_lb400cc* self) {
    fn_71011cdce8(self->Background(), true);
    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;

    u8 show_remaining = 0;
    ReadFlag_lb400cc(blackboard, GameManagerIdTable().field_0x1150, g_unk_71727593b8,
                     reinterpret_cast<bool*>(&show_remaining));

    if (UnkGuiDisplayObject* counter = self->Counter()) {
        const s32 state = self->state;
        const bool shown = show_remaining != 0;
        fn_71011cdc30(counter, shown && state != 2);
        if (show_remaining) {
            const u32 total = 7;
            s32 defeated = 0;
            ReadInt_lb400cc(blackboard, GameManagerIdTable().field_0x1150, g_unk_71727593f8, &defeated);
            defeated = static_cast<u32>(defeated) < total ? defeated : total;

            UnkText_lb400cc text;
            fn_710007f688(text.Name(), total - defeated);
            CRntString_AppendCString(&text, "/");
            fn_710007f688(text.Name(), total);
            {
                UnkGuiDisplayObject* label = self->CounterLabel();
                CStrId id(text.data ? text.data : g_empty_text, true);
                fn_71011ecfbc(static_cast<UnkGuiLabel*>(label), reinterpret_cast<const char32_t*>(&id));
            }
            fn_71011cd5a0(self->CounterLabel());
        }
    }

    fn_7100b40434(reinterpret_cast<UnkMapMenuPanel*>(self), true, 0.0f);
    reinterpret_cast<void (*)(UnkMapMenu_lb400cc*, const char*, bool)>(self->vtable[0x1e8 / 8])(
        self, "Background_Highlight_MapMenu", false);

    UnkSoundHolder* holder = SoundHolder_lb400cc();
    if (holder->group)
        fn_710006d2a0(holder->group, 0xfd);
    fn_71011b6bbc(g_unk_717271e8f8, self->Background(), false);
}
