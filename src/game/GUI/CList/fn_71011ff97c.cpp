// Applies a list selection change: sends "deselected" to the previously selected item and
// "selected" to the new one, optionally plays the selection sound, and scrolls to the new item.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkTU2747.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

struct UnkItem_71011ff97c : UnkGuiDisplayObject {};

struct UnkItemVt_71011ff97c {
    void* slots[0xd0 / 8];
    void (*vf_0xd0)(UnkItem_71011ff97c*, UnkGuiEvent*);
    void (*vf_0xd8)(UnkItem_71011ff97c*, UnkGuiEvent*);
    void* slots2[(0x1e0 - 0xe0) / 8];
    void (*vf_0x1e0)(UnkItem_71011ff97c*, bool);
};

static inline UnkItemVt_71011ff97c* Vt(UnkItem_71011ff97c* it) {
    return *reinterpret_cast<UnkItemVt_71011ff97c**>(it);
}

struct UnkNode_71011ff97c {
    UnkItem_71011ff97c* item;
    UnkNode_71011ff97c* next;
};

struct UnkStruct_71011ff97c {
    u8 unk_0x0[0x1c8];
    s32 count;
    u8 unk_0x1cc[0x4];
    UnkNode_71011ff97c* head;
    u8 unk_0x1d8[0x6c];
    s32 selected;
    s32 previous;
    u8 unk_0x24c[0xc];
    void* field_0x258;
    bool field_0x260;
    u8 unk_0x261[0x2];
    bool field_0x263;

    UnkItem_71011ff97c* At(s32 index) {
        UnkNode_71011ff97c* n = head;
        for (u32 i = 0; i < (u32)index; ++i)
            n = n->next;
        return n->item;
    }
};

struct UnkEnumType;
extern UnkEnumType g_unk_71729f0220;
extern char g_unk_7172a10de8[] __attribute__((visibility("hidden")));

void fn_71011ff97c(UnkStruct_71011ff97c* self, bool quiet) {
    if (self->count == 0)
        return;
    if (self->previous >= 0 && self->previous < self->count) {
        UnkItem_71011ff97c* it = self->At(self->previous);
        s32 type = 3;
        UnkGuiEvent ev;
        fn_710120235c(&ev, it, &type, nullptr);
        Vt(it)->vf_0xd8(it, &ev);
        if (!quiet && self->field_0x263)
            Vt(it)->vf_0x1e0(it, false);
        fn_7101202488(&ev);
    }
    if (self->selected >= 0 && self->selected < self->count) {
        UnkItem_71011ff97c* it = self->At(self->selected);
        s32 type = 2;
        UnkGuiEvent ev;
        fn_710120235c(&ev, it, &type, nullptr);
        Vt(it)->vf_0xd0(it, &ev);
        if (!quiet && self->field_0x263)
            Vt(it)->vf_0x1e0(it, false);
        fn_7101202488(&ev);
    }
    if (!self->field_0x260 && quiet && self->selected != -1)
        fn_7100fc9d78(reinterpret_cast<UnkStateSink*>(g_unk_717275c380),
                      reinterpret_cast<UnkStateKey*>(&g_unk_71729f0220), self);
    if (!self->field_0x258)
        return;
    UnkGuiDisplayObject* target = fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(self->field_0x258),
                                                   *reinterpret_cast<const base::global::CStrId*>(g_unk_7172a10de8));
    if (!target)
        return;
    UnkGuiObjectState* s = fn_71011cde14(target);
    fn_71011cca3c(target, s->field_0x14.y * s->field_0x1c.y * (f32)self->selected);
}
