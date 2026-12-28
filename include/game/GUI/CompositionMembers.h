#pragma once

// What some of the GUI's compositions hold by value. No reflection type, RTTI or string names these classes or their
// members: the names are inferred from what the functions named below do with them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace GUI {

class CDisplayObject;
class CIngameMenu;

// A function to call with the object given beside it, or none (GUI::CPopUpComposition's, GUI::CDialogComposition's and
// GUI::CBossRushReport's).
struct ObjectCallback {
    void* object;                // Untyped by design: whatever the caller gave with the function
    void (*function)(void* object);
};
static_assert(sizeof(ObjectCallback) == 0x10, "GUI::ObjectCallback layout");

// An entry of a menu (GUI::CMenuEntryDataSet's entries). GUI::CScrollMenuEntryItemRenderer writes the value, or each of
// the pieces its separator splits it into, on its value labels (fn_7100b75894).
struct MenuEntry {
    base::global::CRntString text;   // 0x0: slot 0x40 of the set (fn_7101202164) returns it
    base::global::CRntString value;  // 0x30
    bool enabled;                    // 0x60: slot 0x48 of the set (fn_7101202190) returns it
};
static_assert(sizeof(MenuEntry) == 0x68, "GUI::MenuEntry layout");

// An entry of a legend (GUI::CLegendMenuEntryDataSet's entries): GUI::CLegendMenuEntryItemRenderer writes the text on its
// label and shows the image of that name (fn_7100b33578).
struct LegendEntry {
    base::global::CRntString text;   // 0x0
    base::global::CRntString image;  // 0x30
};
static_assert(sizeof(LegendEntry) == 0x60, "GUI::LegendEntry layout");

// A memory of a gallery (GUI::CChozoGalleryBase's items).
struct GalleryItem {
    CDisplayObject* object;  // 0x0: its button in the gallery
    bool hidden;             // 0x8: not revealed yet; it plays Memory_Hidden where another plays OnMemorySelected
};
static_assert(sizeof(GalleryItem) == 0x10, "GUI::GalleryItem layout");

// Which memories or archives are hidden, by index, the secret one last (GUI::CEndingRewardsComposition and
// GUI::CChozoArchivesComposition, which keep it in the profile).
using HiddenFlags = base::global::CRntVector<bool>;

// A pop-up that waits for the one shown to close (GUI::CPopUpComposition's queue; fn_7100b6032c shows the first).
struct QueuedPopUp {
    base::global::CStrId text;           // 0x0
    base::global::CStrId close_script;  // 0x8: becomes the pop-up's close_script
    ObjectCallback on_message_accept;  // 0x10: becomes the pop-up's on_message_accept
};
static_assert(sizeof(QueuedPopUp) == 0x20, "GUI::QueuedPopUp layout");

// What the in-game menu does in one of its ten states (GUI::CIngameMenu's states, filled by fn_7100b2f6b0).
struct IngameMenuState {
    void (CIngameMenu::*enter)();           // 0x0: called when the state becomes the menu's (fn_7100b2eaac)
    void (CIngameMenu::*exit)();            // 0x10: called before another state does (fn_7100b2eaac)
    void (CIngameMenu::*update)(f32 time);  // 0x20: called by the menu's update (fn_7100b2ef8c)
};
static_assert(sizeof(IngameMenuState) == 0x30, "GUI::IngameMenuState layout");

}  // namespace GUI
