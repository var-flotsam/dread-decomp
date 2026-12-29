// Unit 1691: the boss rush screen's set-up. Looks the "bossrushmain" composition up through the GUI registry
// (false when there is none), adds it, hidden, to the main menu, finds its widgets by name and registers the
// screen's three input handlers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2747.h"
#include "game_s2/WeakHandle.h"
#include "game/UnkBoundFunction.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkBossRushMain_lb49c88 {
    u8 pad_0x0[8];
    UnkGuiDisplayObjectContainer* composition;  // 0x8
    u8 pad_0x10[0x10];
    UnkGuiDisplayObject* list;                // 0x20
    UnkGuiDisplayObject* boss_rush_button;    // 0x28
    UnkGuiDisplayObject* dread_rush_button;   // 0x30
    UnkGuiDisplayObject* time_attack_button;  // 0x38
    UnkGuiDisplayObject* locked_icon;         // 0x40
    UnkGuiDisplayObject* description;         // 0x48
    UnkGuiDisplayObject* practice_label;      // 0x50
    UnkGuiDisplayObject* best_results_label;  // 0x58
    UnkGuiDisplayObject* clear_record_label;  // 0x60
    UnkGuiDisplayObject* accept_label;        // 0x68
    WeakHandle* header_center_label;          // 0x70
    WeakHandle* record_label;                 // 0x78
    WeakHandle* time_label;                   // 0x80
    WeakHandle* header_right_background;      // 0x88
    WeakHandle* header_right_icon;            // 0x90
    WeakHandle* header_right_label;           // 0x98
    WeakHandle* header_left_background;       // 0xa0
    WeakHandle* header_left_icon;             // 0xa8
    WeakHandle* header_left_label;            // 0xb0
    UnkGuiDisplayObject* selector_glow;       // 0xb8
    UnkGuiDisplayObject* frame;               // 0xc0
    UnkGuiDisplayObject* profile_background;  // 0xc8

    // The input handlers.
    void fn_7100b4af98();
    void fn_7100b4b26c();
    void fn_7100b4b434();
};
static_assert(__builtin_offsetof(UnkBossRushMain_lb49c88, profile_background) == 0xc8, "layout");

// Adds `handler` for `event` to the object's input handlers.
void fn_7100b4c8f0(void* object, const u32* event, const std::function<void()>& handler, void* a3, u32 a4);
void fn_7100b913b0(void* object);
extern char g_unk_7172764008[] __attribute__((visibility("hidden")));

// The composition as its depth setter sees it.
struct UnkBossRushDepth_lb49c88 : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78(s32 depth, bool set);
};

// The id of a child's name: the CRC64 of the literal.
template <u64 N>
static inline u64 ChildId(const char (&name)[N]) {
    return StringCrc64(name, N - 1);
}

// `object` when it is of the class `type`, else null.
static inline UnkGuiDisplayObject* Cast(UnkGuiDisplayObject* object, const base::reflection::CClass* (*type)()) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->GetClass(), type()) ? object : nullptr;
}

// Gives the object its own colour again.
static inline void ResetColor(UnkGuiDisplayObject* object) {
    fn_71011ce488(object, reinterpret_cast<const unk_gui::UnkColor*>(object->field_0xa0));
}

static inline UnkWeakTarget* Find(UnkGuiDisplayObjectContainer* container, const CStrId& name) {
    return reinterpret_cast<UnkWeakTarget*>(fn_71011d98ec(container, name.data->Key()));
}

extern char g_unk_7101a9ce30[];  // the vtable of a bound handler's callable

static inline void Listen(UnkGuiDisplayObject* object, const u32& event, void (UnkBossRushMain_lb49c88::*handler)(),
                          UnkBossRushMain_lb49c88* self) {
    if (object)
        fn_7100b4c8f0(object, &event,
                      UnkBoundFunction<g_unk_7101a9ce30, void (UnkBossRushMain_lb49c88::*)(), UnkBossRushMain_lb49c88>(
                          handler, self)
                          .As<std::function<void()>>(),
                      nullptr, 2);
}

bool fn_7100b49c88(UnkBossRushMain_lb49c88* self) {
    self->composition = fn_71011b69d8(g_unk_717271e8f8, CRntString("bossrushmain")).Get();
    if (!self->composition)
        return false;

    fn_71011cdce8(self->composition, false);
    fn_71011cf2a4(self->composition, false);
    fn_71011cf364(self->composition, -1);
    reinterpret_cast<UnkBossRushDepth_lb49c88*>(self->composition)->vf_0x78(-1500, true);
    fn_71011cde44(self->composition, 2);
    ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    UnkGuiDisplayObject* container = nullptr;
    if (menu)
        container = fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230())
                        ? reinterpret_cast<UnkGuiDisplayObject*>(menu)
                        : nullptr;
    fn_71011d968c(container, self->composition);

    self->list = Cast(fn_71011d98ec(self->composition, ChildId("ListComposition")), fn_71011fe904);
    self->boss_rush_button = Cast(fn_71011d98ec(self->composition, ChildId("BossRush")), fn_71011be400);
    self->dread_rush_button = Cast(fn_71011d98ec(self->composition, ChildId("DreadRush")), fn_71011be400);
    self->time_attack_button = Cast(fn_71011d98ec(self->composition, ChildId("TimeAttack")), fn_71011be400);
    self->frame = Cast(fn_71011d98ec(self->composition, ChildId("Frame")), fn_71011d7b84);
    ResetColor(self->frame);
    self->profile_background =
        Cast(fn_71011d98ec(self->composition, ChildId("ProfileBackground")), fn_71011f6890);
    ResetColor(self->profile_background);
    self->selector_glow = Cast(fn_71011d98ec(self->composition, ChildId("Selector-glow")), fn_71011f6890);
    self->description = Cast(fn_71011d98ec(self->composition, ChildId("Description")), fn_71011e8dfc);
    self->locked_icon = Cast(fn_71011d98ec(self->composition, ChildId("LockedIcon")), fn_71011f6890);
    self->accept_label = Cast(fn_71011d98ec(self->composition, ChildId("Accept")), fn_71011e8dfc);
    ResetColor(self->accept_label);
    self->clear_record_label =
        Cast(fn_71011d98ec(self->composition, ChildId("ClearRecordLabel")), fn_71011e8dfc);
    ResetColor(self->clear_record_label);
    self->practice_label = Cast(fn_71011d98ec(self->composition, ChildId("PracticeLabel")), fn_71011e8dfc);
    ResetColor(self->practice_label);
    self->best_results_label =
        Cast(fn_71011d98ec(self->composition, ChildId("BestResultsLabel")), fn_71011e8dfc);
    ResetColor(self->best_results_label);

    UnkWeakTarget* child = Find(self->composition, CStrId("Header-C-Label", true));
    if (child)
        AssignRef(&self->header_center_label, GetWeakHandle(child));
    child = Find(self->composition, CStrId("Header-R-Bg", true));
    if (child)
        AssignRef(&self->header_right_background, GetWeakHandle(child));
    child = Find(self->composition, CStrId("Header-R-Icon", true));
    if (child)
        AssignRef(&self->header_right_icon, GetWeakHandle(child));
    child = Find(self->composition, CStrId("Header-R-Label", true));
    if (child)
        AssignRef(&self->header_right_label, GetWeakHandle(child));
    child = Find(self->composition, CStrId("Header-L-Bg", true));
    if (child)
        AssignRef(&self->header_left_background, GetWeakHandle(child));
    child = Find(self->composition, CStrId("Header-L-Icon", true));
    if (child)
        AssignRef(&self->header_left_icon, GetWeakHandle(child));
    child = Find(self->composition, CStrId("Header-L-Label", true));
    if (child)
        AssignRef(&self->header_left_label, GetWeakHandle(child));
    child = Find(self->composition, CStrId("RecordLabel", true));
    if (child)
        AssignRef(&self->record_label, GetWeakHandle(child));
    child = Find(self->composition, CStrId("TimeLabel", true));
    if (child)
        AssignRef(&self->time_label, GetWeakHandle(child));

    Listen(fn_71011d9508(self->composition, &self->composition->field_0x190), 0x22,
           &UnkBossRushMain_lb49c88::fn_7100b4af98, self);
    Listen(fn_71011d9508(self->composition, &self->composition->field_0x190), 0x17,
           &UnkBossRushMain_lb49c88::fn_7100b4b26c, self);
    Listen(fn_71011d9508(self->composition, &self->composition->field_0x190), 0x18,
           &UnkBossRushMain_lb49c88::fn_7100b4b434, self);
    fn_7100b913b0(g_unk_7172764008);
    return true;
}
