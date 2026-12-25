// Unit 1694 (tools/tu_map.py): builds the difficulty selector's composition: adds rookie and dread buttons to
// its skin's definition as copies of the normal one, lays out the modal panel, the window and the content,
// creates the two new buttons and fills the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkGuiS7.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "reflected/GUI/CDifficultyButton.h"
#include "reflected/GUI/CDisplayObjectDef.h"
#include "reflected/GUI/CList.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkPtrList_A6;
struct UnkUnit1717Vector_A5_b69;
struct UnkDisplayObjectDef_ovb0108;
struct UnkDisplayItem_ovb0108;
UnkPtrList_A6* fn_71011b90a8(UnkGuiRoot* root, const CStrId* name);  // the skin named `name`
void* fn_7100b77554(UnkUnit1717Vector_A5_b69* self, void* key);      // the skin's definition of a name
UnkDisplayObjectDef_ovb0108* fn_7100b06708(ReflectedObject* source);  // a copy of a definition
bool CDisplayObjectDef_AddChildIfNameUnique(UnkDisplayObjectDef_ovb0108* self, UnkDisplayItem_ovb0108* item);
void* CDisplayObjectDef_FindDescendantByIdIgnoreCase(void* element, void* key);
void fn_71011cc65c(f32 x, UnkGuiDisplayObject* self);
void fn_71011ccc24(f32 y, UnkGuiDisplayObject* self);
void fn_71011cf960(UnkGuiDisplayObject* self, f32 value);

// The names of the difficulty list and of its normal, rookie and dread buttons.
extern CStrId g_unk_71727645a8;
extern CStrId g_unk_71727645b0;
extern CStrId g_unk_71727645c0;
extern CStrId g_unk_71727645c8;

struct UnkDifficultySelector_lb4d4a4 {
    void* vtable;
    UnkGuiDisplayObjectContainer* root;  // 0x8
};

// The object when it is of the class `Type` returns (or derives from it), else null.
template <const base::reflection::CClass* (*Type)()>
static inline UnkGuiDisplayObject* As(UnkGuiDisplayObject* o) {
    return o && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(o->GetClass()),
                              reinterpret_cast<const base::reflection::CType*>(Type()))
               ? o
               : nullptr;
}

static inline UnkGuiDisplayObjectContainer* AsContainer(UnkGuiDisplayObject* o) {
    return static_cast<UnkGuiDisplayObjectContainer*>(o);
}

static inline GUI::CDifficultyButton* AsButton(UnkGuiDisplayObject* o) {
    return reinterpret_cast<GUI::CDifficultyButton*>(o);
}

// The child of `parent` with this name, or null.
static inline UnkGuiDisplayObject* FindChild(UnkGuiDisplayObject* parent, const char* name) {
    return fn_71011d98ec(AsContainer(parent), CStrId(name, true).data->Key());
}

// The id's string, counting the read.
static inline const CRntString& String(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// vf_0x78: places the object in the drawing order.
static inline void SetSortKey(UnkGuiDisplayObject* object, s32 sort_key, bool b) {
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, s32, bool)>(vtable[0x78 / 8])(object, sort_key, b);
}

// vf_0x230 and vf_0x1d0 of the list: lays its items out, and applies a skin.
static inline void UpdateItems(UnkGuiDisplayObject* list) {
    void** vtable = *reinterpret_cast<void***>(list);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*)>(vtable[0x230 / 8])(list);
}
static inline void ApplySkin(UnkGuiDisplayObject* list, UnkPtrList_A6* skin) {
    void** vtable = *reinterpret_cast<void***>(list);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, UnkPtrList_A6*)>(vtable[0x1d0 / 8])(list, skin);
}

// Adds a copy of the button's definition to the list's, under the name `name`.
static inline void AddButtonDef(void* list_def, void* button_def, const CStrId& name) {
    UnkDisplayObjectDef_ovb0108* copy = fn_7100b06708(static_cast<ReflectedObject*>(button_def));
    GUI::CDisplayObjectDef* def = reinterpret_cast<GUI::CDisplayObjectDef*>(copy);
    const CRntString& id = String(name);
    CRntString_Assign(&def->sID, &id);
    bool added = CDisplayObjectDef_AddChildIfNameUnique(static_cast<UnkDisplayObjectDef_ovb0108*>(list_def),
                                                        reinterpret_cast<UnkDisplayItem_ovb0108*>(copy));
    if (def && !added)
        delete def;
}

// The object's place in the drawing order.
static inline s32 SortKey(UnkGuiDisplayObject* object) {
    const GUI::CDisplayObject* o = reinterpret_cast<GUI::CDisplayObject*>(object);
    return o->sort_key_override != 0x7fffffff ? o->sort_key_override : o->sort_key;
}

static inline void SetImage(UnkGuiDisplayObject* button, const char* image) {
    CStrId id(image, true);
    AsButton(button)->sImage = id;
}

// Puts the button's background at its origin.
static inline void ResetBackground(UnkGuiDisplayObject* button) {
    if (UnkGuiDisplayObject* background = FindChild(button, "Background")) {
        fn_71011cc65c(0.0f, background);
        fn_71011cca3c(background, 0.0f);
    }
}

bool fn_7100b4d4a4(UnkDifficultySelector_lb4d4a4* self) {
    self->root = fn_71011b69d8(g_unk_717271e8f8, CRntString("DifficultyComposition")).Get();
    if (!self->root)
        return false;
    fn_71011cdce8(self->root, false);
    fn_71011cf2a4(self->root, false);
    fn_71011cf364(self->root, -1);
    SetSortKey(self->root, -1500, true);
    fn_71011cde44(self->root, 2);
    fn_71011d968c(As<fn_7100b34230>(reinterpret_cast<UnkGuiDisplayObject*>(fn_7100e033a8(g_unk_7101d47310))), self->root);

    UnkPtrList_A6* skin;
    {
        UnkGuiRoot* gui = g_unk_717271e8f8;
        CStrId skin_name("difficultycomposition", true);
        skin = fn_71011b90a8(gui, &skin_name);
    }
    if (skin) {
        void* list_def = fn_7100b77554(reinterpret_cast<UnkUnit1717Vector_A5_b69*>(skin),
                                       const_cast<CRntString*>(&String(g_unk_71727645a8)));
        void* normal_def = CDisplayObjectDef_FindDescendantByIdIgnoreCase(
            list_def, const_cast<CRntString*>(&String(g_unk_71727645b0)));
        AddButtonDef(list_def, normal_def, g_unk_71727645c0);
        AddButtonDef(list_def, normal_def, g_unk_71727645c8);
    }

    if (UnkGuiDisplayObject* modal =
            As<fn_71011d7b84>(fn_71011d98ec(self->root, CStrId("ModalPanel", true).data->Key()))) {
        fn_71011ccd20(modal, 0.0f);
        fn_71011cf960(modal, 0.92f);
        if (UnkGuiDisplayObject* window = FindChild(modal, "Window")) {
            fn_71011ccd20(window, 0.0f);
            fn_71011cf960(window, 0.92f);
        }
        if (UnkGuiDisplayObject* corner = FindChild(modal, "CornerDeco-TL"))
            unk_gui::fn_71011ccb28(corner, 0.0f);
        if (UnkGuiDisplayObject* corner = FindChild(modal, "CornerDeco-TR"))
            unk_gui::fn_71011ccb28(corner, 0.0f);
        if (UnkGuiDisplayObject* corner = FindChild(modal, "CornerDeco-BL"))
            fn_71011ccc24(0.0f, corner);
        if (UnkGuiDisplayObject* corner = FindChild(modal, "CornerDeco-BR"))
            fn_71011ccc24(0.0f, corner);
        if (UnkGuiDisplayObject* line = FindChild(modal, "CornerDeco-LineT"))
            unk_gui::fn_71011ccb28(line, 0.0f);
        if (UnkGuiDisplayObject* line = FindChild(modal, "CornerDeco-LineB"))
            fn_71011ccc24(0.0f, line);
    }

    if (UnkGuiDisplayObject* content =
            As<fn_71011d7b84>(fn_71011d98ec(self->root, CStrId("Content", true).data->Key()))) {
        fn_71011ccd20(content, 0.0f);
        fn_71011cf960(content, 1.0f);
        if (UnkGuiDisplayObject* title = FindChild(content, "CLabel-Title")) {
            unk_gui::fn_71011ccb28(title, 0.03f);
            fn_71011cf960(title, 0.15f);
        }
        if (UnkGuiDisplayObject* popup = FindChild(content, "PopUpComposition")) {
            unk_gui::fn_71011ccb28(popup, 0.17f);
            if (UnkGuiDisplayObject* description = FindChild(content, "DescriptionComposition")) {
                fn_71011cc940(description, 0.0f);
                unk_gui::fn_71011ccb28(description, 0.3f);
            }
        }
        if (UnkGuiDisplayObject* list =
                As<fn_71011fe904>(fn_71011d98ec(AsContainer(content), g_unk_71727645a8.data->Key()))) {
            fn_71011cf960(list, 0.2f);
            fn_71011ccd20(list, 0.265f);
            reinterpret_cast<GUI::CList*>(list)->iMaxItemNum = 4;
            UnkGuiDisplayObject* normal = As<fn_7100b02b50>(fn_71011d94d4(AsContainer(list), g_unk_71727645b0));
            UnkButtonTemplate_ovb0108* source = reinterpret_cast<UnkButtonTemplate_ovb0108*>(normal);
            if (UnkGuiDisplayObject* rookie = As<fn_7100b02b50>(fn_71011b63c4(g_unk_717271e8f8, source))) {
                AsButton(rookie)->sID = g_unk_71727645c0;
                AsButton(rookie)->iDifficulty = 3;
                fn_71011cc940(rookie, 0.0f);
                fn_71011ccd20(rookie, -0.12f);
                CRntString_AssignCString(&AsButton(rookie)->sDescription, "#GUI_DIFSELECTOR_LABEL_DESCRIPTOR_EASY");
                SetSortKey(rookie, SortKey(normal), true);
                SetImage(rookie, "DIFMODE_ROOKIE/DIFMODE_ROOKIE");
                if (UnkGuiDisplayObject* label =
                        As<fn_71011e8dfc>(fn_71011d98ec(AsContainer(rookie), CStrId("Label", true).data->Key()))) {
                    fn_71011ec424(label, CRntString("#APP_GAMEMODE_EASY"));
                    fn_71011cc65c(0.0125078196f, label);
                    fn_71011cca3c(label, 0.0f);
                }
                ResetBackground(rookie);
                fn_71011d93e4(reinterpret_cast<UnkDisplayObject_l1d93e4*>(list),
                              reinterpret_cast<UnkDisplayObject_l1d93e4*>(rookie));
            }
            if (UnkGuiDisplayObject* dread = As<fn_7100b02b50>(fn_71011b63c4(g_unk_717271e8f8, source))) {
                AsButton(dread)->sID = g_unk_71727645c8;
                AsButton(dread)->iDifficulty = 2;
                fn_71011cc940(dread, 0.0f);
                fn_71011ccd20(dread, 0.12f);
                CRntString_AssignCString(&AsButton(dread)->sDescription, "#GUI_DIFSELECTOR_LABEL_DESCRIPTOR_EXPERT");
                SetSortKey(dread, SortKey(normal), true);
                SetImage(dread, "DIFMODE_DREAD/DIFMODE_DREAD");
                if (UnkGuiDisplayObject* label =
                        As<fn_71011e8dfc>(fn_71011d98ec(AsContainer(dread), CStrId("Label", true).data->Key()))) {
                    fn_71011ec424(label, CRntString("#APP_GAMEMODE_EXPERT"));
                    fn_71011cc65c(0.0125078196f, label);
                    fn_71011cca3c(label, 0.0f);
                }
                ResetBackground(dread);
                fn_71011d968c(list, dread);
            }
            UpdateItems(list);
            ApplySkin(list, skin);
        }
        if (UnkGuiDisplayObject* back = FindChild(content, "Back")) {
            fn_71011ccc24(0.04f, back);
            fn_71011cf960(back, 0.085f);
        }
        if (UnkGuiDisplayObject* accept = FindChild(content, "Accept")) {
            fn_71011ccc24(0.04f, accept);
            fn_71011cf960(accept, 0.085f);
        }
    }
    return true;
}
