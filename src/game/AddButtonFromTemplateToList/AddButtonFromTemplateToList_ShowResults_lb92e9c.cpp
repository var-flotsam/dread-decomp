// AddButtonFromTemplateToList's unit (1734): sets up the boss rush results screen. It looks up the
// "bossrushresults" composition, finds its labels and lists, shows the total time and its difference from the
// record, and adds one button per boss with its split time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_aca57c/UnkBufferString.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "base/UnkCollectionIter.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CList.h"
#include "game/UnkButtonList_ovb0108.h"
#include "game/UnkButtonTemplate_ovb0108.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU57.h"
#include "game/UnkBoundFunction.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::CClass;
using unk_gui::UnkColor;

const CStrId& fn_7100af550c(s32 level);  // The picture of a level's boss.
void fn_71011cfa34(UnkGuiDisplayObject* self, f32 red);
void fn_71011cfab0(UnkGuiDisplayObject* self, f32 green);
void fn_71011cfb2c(UnkGuiDisplayObject* self, f32 blue);
UnkGuiDisplayObject* AddButtonFromTemplateToList(void* unused, UnkButtonList_ovb0108* list, UnkButtonTemplate_ovb0108* def);

namespace unk_gui {
void fn_7100b954b0(UnkGuiObj* button, const s32* id, const std::function<void()>& f, void* unk, u32 flags);
}

// The name hashes of a boss button's children.
static const u64 kBackground = 0x071ad4b08737f289;
static const u64 kNumberLabel = 0xddd09e3d6b488a5c;
static const u64 kNameLabel = 0x171879eb226445a8;
static const u64 kTimeLabel = 0xe5069010dec17b68;
static const u64 kTimeDiffLabel = 0xffe2900367c5fa16;
static const u64 kPicture = 0xdb72222dbce61335;

// Times by boss.
struct UnkTimes_lb92e9c {
    // At a boss and its time.
    struct Iterator {
        base::UnkIterValue<f32, u32> current;

        Iterator(const u32* boss, f32* time) { current.SetRef(boss, time); }
        bool operator!=(const Iterator& other) const { return current.ref.index != other.current.ref.index; }
        Iterator& operator++() {
            ++current.ref.index;
            ++current.ref.element;
            return *this;
        }
        u32 Boss() const { return current.Index(); }
        f32 Time() const { return current.Element(); }
    };

    f32* times;
    u32* bosses;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    void* allocator;

    Iterator Begin() const { return Iterator(bosses, times); }
    Iterator End() const { return Iterator(bosses + count, times + count); }
    const f32* EndTime() const { return times + count; }
    // The time added last (the first slot when there is none).
    const f32& Last() const { return count == 0 ? *times : *(times + count - 1); }
};
static_assert(sizeof(UnkTimes_lb92e9c) == 0x28, "layout");

// The record of a rush.
struct UnkRushRecord_lb92e9c {
    UnkTimes_lb92e9c times;       // 0x0
    UnkTimes_lb92e9c best_times;  // 0x28
    u8 pad_0x50[0x50];
    u32 times_defeated;  // 0xa0
    s32 field_0xa4;
};
static_assert(sizeof(UnkRushRecord_lb92e9c) == 0xa8, "layout");

// The boss rush's state (what g_unk_71726bc570 points at).
struct UnkRush_lb92e9c {
    u8 pad_0x0[0xa68];
    UnkRushRecord_lb92e9c boss_rush_record;   // 0xa68
    UnkRushRecord_lb92e9c dread_rush_record;  // 0xb10
    u8 pad_0xbb8[0x28];
    UnkTimes_lb92e9c previous_times;  // 0xbe0
    u8 pad_0xc08[0x60];
    bool is_record;  // 0xc68
    u8 pad_0xc69[0xb];
    u32 times_defeated;  // 0xc74
};
static_assert(__builtin_offsetof(UnkRush_lb92e9c, previous_times) == 0xbe0, "layout");
static_assert(__builtin_offsetof(UnkRush_lb92e9c, times_defeated) == 0xc74, "layout");

struct UnkDefinition_lb92e9c {
    u8 pad_0x0[0x550];
    bool finished;    // 0x550: the screen closes a run, rather than showing the record
    bool dread_rush;  // 0x551
};

struct UnkOwner_lb92e9c {
    u8 pad_0x0[0x8];
    UnkDefinition_lb92e9c* definition;  // 0x8
};

struct UnkResultsList_lb92e9c {
    void** vtable;
    u8 pad_0x8[0x228];
    f32 width_margin;  // 0x230
    f32 item_spacing;  // 0x234
    s32 page_size;     // 0x238

    void SetSpacing(f32 margin, f32 spacing) {
        width_margin = margin;
        item_spacing = spacing;
    }
    void vf_0x230() { reinterpret_cast<void (*)(UnkResultsList_lb92e9c*)>(vtable[0x230 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkResultsList_lb92e9c, page_size) == 0x238, "layout");

struct UnkResults_lb92e9c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    UnkOwner_lb92e9c* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkGuiDisplayObjectContainer* composition;  // 0x30
    UnkGuiDisplayObject* title;                 // 0x38
    UnkGuiDisplayObject* accept;                // 0x40
    UnkGuiDisplayObject* time;                  // 0x48
    UnkGuiDisplayObject* time_diff;             // 0x50
    UnkGuiDisplayObject* new_record;            // 0x58
    UnkGuiDisplayObject* times_defeated;        // 0x60
    UnkButtonList_ovb0108* list_right;          // 0x68
    UnkButtonList_ovb0108* list_left;           // 0x70
    UnkButtonTemplate_ovb0108* slot;            // 0x78
    bool is_record;                             // 0x80
    s32 step;                                   // 0x84
    f32 timer;                                  // 0x88

    UnkResultsList_lb92e9c* Left() { return reinterpret_cast<UnkResultsList_lb92e9c*>(list_left); }
    UnkResultsList_lb92e9c* Right() { return reinterpret_cast<UnkResultsList_lb92e9c*>(list_right); }
};
static_assert(__builtin_offsetof(UnkResults_lb92e9c, step) == 0x84, "layout");

// The container's child with this name hash when it is of the class `get_class` returns, else null.
static inline UnkGuiDisplayObject* FindPart(UnkGuiDisplayObjectContainer* container, u64 id,
                                            const CClass* (*get_class)()) {
    UnkGuiDisplayObject* child = fn_71011d98ec(container, id);
    return child && fn_710009d50c(child->GetClass(), get_class()) ? child : nullptr;
}

static inline UnkGuiDisplayObject* FindNamed(UnkGuiDisplayObjectContainer* container, const char* name,
                                             const CClass* (*get_class)()) {
    return FindPart(container, StringCrc64(name, __builtin_strlen(name)), get_class);
}

// The child the composition names as the one that takes its buttons.
static inline UnkGuiDisplayObject* FindButton(UnkGuiDisplayObjectContainer* container) {
    return fn_71011d9508(container, &container->field_0x190);
}

// Colours a label by the difference it shows: even, ahead or behind.
static inline void SetDiffColor(UnkGuiDisplayObject* object, s32 diff) {
    UnkColor color = [diff]() -> UnkColor {
        if (diff == 0)
            return unk_gui::g_unk_7101aa00b8;
        return diff < 0 ? unk_gui::g_unk_7101aa00a8 : unk_gui::g_unk_7101aa00c8;
    }();
    unk_gui::fn_71011cfc24(object, UnkColor(color), 1);
}

extern char g_unk_7101aa0358[];  // the vtable of a bound handler's callable

// Has `button` call the screen's vf_0x48 for the input `id`, when there is a button.
static inline void BindInput(UnkGuiDisplayObject* button, const s32& id, UnkResults_lb92e9c* screen) {
    if (button)
        unk_gui::fn_7100b954b0(button, &id,
                               UnkBoundFunction<g_unk_7101aa0358, void (UnkResults_lb92e9c::*)(), UnkResults_lb92e9c>(
                                   &UnkResults_lb92e9c::vf_0x48, screen)
                                   .As<std::function<void()>>(),
                               nullptr, 2);
}

using UnkAddButtonFn_lb92e9c = UnkGuiDisplayObject* (*)(UnkNoArg, UnkButtonList_ovb0108*, UnkButtonTemplate_ovb0108*);

void fn_7100b92e9c(UnkResults_lb92e9c* self) {
    UnkGuiRoot* root = g_unk_717271e8f8;
    self->composition = fn_71011b69d8(root, CRntString("bossrushresults")).Get();
    fn_71011d968c(g_unk_717271e8f8->root_object, self->composition);
    fn_71011cdce8(self->composition, true);
    fn_71011cf2a4(self->composition, true);
    fn_71011cde44(self->composition, 2);
    fn_71011b6bbc(g_unk_717271e8f8, self->composition, false);

    bool finished = self->owner->definition->finished;
    self->title = FindNamed(self->composition, "RushTittle", fn_71011e8dfc);
    self->accept = FindNamed(self->composition, "Accept", fn_71011e8dfc);
    self->time = FindNamed(self->composition, "RushTime", fn_71011e8dfc);
    self->time_diff = FindNamed(self->composition, "RushTimeDiff", fn_71011e8dfc);
    self->new_record = FindNamed(self->composition, "NewRecordLabel", fn_71011e8dfc);
    self->times_defeated = FindNamed(self->composition, "TimesDefeated", fn_71011e8dfc);
    self->list_right =
        reinterpret_cast<UnkButtonList_ovb0108*>(FindNamed(self->composition, "ListRight", fn_71011fe904));
    self->list_left = reinterpret_cast<UnkButtonList_ovb0108*>(FindNamed(self->composition, "ListLeft", fn_71011fe904));
    self->slot =
        reinterpret_cast<UnkButtonTemplate_ovb0108*>(FindNamed(self->composition, "_BossResultsSlot", fn_71011be400));
    self->Left()->page_size = 6;
    self->Right()->page_size = 6;
    self->Right()->SetSpacing(0.007f, 0.01f);
    self->Left()->SetSpacing(0.007f, 0.01f);

    UnkRush_lb92e9c* rush = reinterpret_cast<UnkRush_lb92e9c*>(g_unk_71726bc570);
    bool dread = self->owner->definition->dread_rush;
    UnkRushRecord_lb92e9c* record = dread ? &rush->dread_rush_record : &rush->boss_rush_record;
    UnkGuiDisplayObject* background = FindNamed(self->composition, "Background", fn_71011f6890);
    fn_71011f8bdc(static_cast<UnkGuiSprite*>(background),
                  dread ? unk_gui::g_unk_7172769ca0[1] : unk_gui::g_unk_7172769ca0[0]);
    if (finished)
        fn_71011ec424(self->title,
                      CRntString(dread ? "#GUI_BOSSRUSH_END_TITLE_DREADRUSH" : "#GUI_BOSSRUSH_END_TITLE_BOSSRUSH"));
    else
        fn_71011ec424(self->title, CRntString(dread ? "#GUI_BOSSRUSH_LABEL_DREADRUSH" : "#GUI_BOSSRUSH_LABEL_BOSSRUSH"));
    f32 alpha = finished ? 0.0f : 1.0f;
    fn_71011cfba8(self->accept, alpha);
    fn_71011ec468(static_cast<UnkGuiLabel*>(self->time),
                  unk_gui::fn_7100af45b0((s32)(finished ? record->times.Last() : record->best_times.Last()), false), false);
    fn_71011cfba8(self->time, alpha);

    if (finished && rush->previous_times.count) {
        s32 diff = (s32)record->times.Last() - (s32)rush->previous_times.Last();
        fn_71011ec468(static_cast<UnkGuiLabel*>(self->time_diff), unk_gui::fn_7100af45b0(diff, true), false);
        SetDiffColor(self->time_diff, diff);
        fn_71011cfba8(self->time_diff, alpha);
    } else {
        unk_gui::fn_71011cc844(self->new_record, 0.037f);
        fn_71011cdc30(self->time_diff, false);
    }

    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> defeated("{c2}#GUI_BOSSRUSH_END_TIMES_DEFEATED# ");
    fn_710007f634(defeated.Str(), finished ? rush->times_defeated : record->times_defeated);
    fn_71011ec424(self->times_defeated, *defeated.Str());
    fn_71011cfba8(self->times_defeated, alpha);

    if (finished) {
        self->is_record = rush->is_record;
        fn_71011cdc30(self->new_record, self->is_record);
        fn_71011cfba8(self->new_record, alpha);
    } else {
        self->is_record = false;
        fn_71011cdc30(self->new_record, false);
        fn_71011cfba8(self->new_record, alpha);
    }

    UnkTimes_lb92e9c::Iterator it = finished ? record->times.Begin() : record->best_times.Begin();
    UnkTimes_lb92e9c::Iterator end = finished ? record->times.End() : record->best_times.End();

    const f32* previous = rush->previous_times.times;
    const f32* previous_end = rush->previous_times.EndTime();
    f32 last_time = 0.0f;
    f32 last_previous = 0.0f;
    for (u32 number = 1; it != end; ++it, ++number) {
        UnkGuiDisplayObject* button = reinterpret_cast<UnkAddButtonFn_lb92e9c>(&AddButtonFromTemplateToList)(
            UnkNoArg(), number < 7 ? self->list_left : self->list_right, self->slot);
        if (button) {
            UnkGuiDisplayObjectContainer* parts = static_cast<UnkGuiDisplayObjectContainer*>(button);
            fn_71011cdce8(button, !finished);
            s32 boss = (s32)it.Boss();
            if (UnkGuiDisplayObject* sprite = FindPart(parts, kBackground, fn_71011f6890)) {
                if (dread) {
                    fn_71011cfa34(background, 0.8f);
                    fn_71011cfa34(sprite, 0.3f);
                } else {
                    fn_71011cfab0(sprite, 0.09f);
                    fn_71011cfb2c(sprite, 0.25f);
                }
            }
            if (UnkGuiDisplayObject* label = FindPart(parts, kNumberLabel, fn_71011e8dfc))
                unk_gui::fn_71011ed0f0(label, number);
            if (UnkGuiDisplayObject* label = FindPart(parts, kNameLabel, fn_71011e8dfc))
                fn_71011ecfbc(static_cast<UnkGuiLabel*>(label),
                              unk_gui::fn_7100af4650(boss, false));
            s32 split = (s32)(it.Time() - last_time);
            if (UnkGuiDisplayObject* label = FindPart(parts, kTimeLabel, fn_71011e8dfc)) {
                fn_71011ec468(static_cast<UnkGuiLabel*>(label), unk_gui::fn_7100af45b0(split, false), false);
                last_time = it.Time();
                if (!finished || previous == rush->previous_times.EndTime())
                    fn_71011ccd20(label, 0.0f);
            }
            if (UnkGuiDisplayObject* label = FindPart(parts, kTimeDiffLabel, fn_71011e8dfc)) {
                if (finished && previous != rush->previous_times.EndTime()) {
                    s32 diff = split - (s32)(*previous - last_previous);
                    fn_71011ec468(static_cast<UnkGuiLabel*>(label), unk_gui::fn_7100af45b0(diff, true), false);
                    SetDiffColor(label, diff);
                    last_previous = *previous;
                } else {
                    fn_71011cdc30(label, false);
                }
            }
            if (UnkGuiDisplayObject* picture = FindPart(parts, kPicture, fn_71011f6890))
                fn_71011f8bdc(static_cast<UnkGuiSprite*>(picture), fn_7100af550c(boss));
        }
        if (previous != previous_end)
            ++previous;
    }

    self->Left()->vf_0x230();
    self->Right()->vf_0x230();
    fn_71012004ac(reinterpret_cast<UnkList_ovb0059*>(self->list_left));
    fn_71012004ac(reinterpret_cast<UnkList_ovb0059*>(self->list_right));
    fn_7101201658(reinterpret_cast<char*>(self->list_left));
    fn_7101201658(reinterpret_cast<char*>(self->list_right));

    if (finished) {
        self->step = 0;
        self->timer = -0.5f;
        BindInput(FindButton(self->composition), 0x11, self);
    } else {
        self->step = -1;
        fn_71011cdc30(self->accept, false);
        UnkGuiDisplayObject* quit = FindNamed(self->composition, "Quit", fn_71011e8dfc);
        fn_71011ec424(quit, CRntString("#GUI_GENERAL_LABEL_BACK"));
        fn_71011cdce8(quit, true);
        BindInput(FindButton(self->composition), 0x12, self);
    }
}
