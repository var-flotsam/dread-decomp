// GUI::CGlobalMapArea's unit (tools/tu_map.py unit 1679): the area's set-up. On first use it builds its ids
// from its name ("XX_<area>": the area id, "Default<area>", and the focus events), then shows itself when
// its blackboard section holds the position property, binds the four neighbouring areas and its "Back"
// and "Highlight" sprites, and sets its text and alpha.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2566.h"
#include "game/UnkTUProperty.h"
#include "game/behaviortree/CBehavior.h"
#include "base/reflection/ReflectedClass.h"
#include "reflected/GUI/CGlobalMapArea.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::CType;

// The class's description, getter and dynamic getter, as tools/gen_reflection.py writes them; the unit's functions
// below use the getter's result, which the compiler folds to the class object.
struct GUI::CGlobalMapArea::refl_Description : base::reflection::ClassDescription {
    static constexpr u64 size = sizeof(CGlobalMapArea);
    static constexpr auto equals = &refl_Equals;
    static constexpr auto hash = &refl_Hash;
    static constexpr auto type_of = &refl_TypeOf;
    static constexpr auto construct = &refl_Construct;
    static constexpr auto destroy = &refl_Destroy;
};
DREAD_REFLECTED_DECLARED_CLASS(GUI::CGlobalMapArea, GUI::CDisplayObjectContainer);
const base::reflection::CClass* GUI::CGlobalMapArea::refl_GetDynamicClass() const { return refl_GetClass(); }

struct UnkContainer_71011da0c0;
void fn_71011da0c0(UnkContainer_71011da0c0* self, bool flag);

struct UnkGlobalMapArea_b21f20 {
    void** vtable;
    u8 pad_0x8[0x120 - 0x8];
    UnkGuiDisplayObject* parent;  // 0x120: where the neighbouring areas are looked up
    u8 pad_0x128[0x8];
    CStrId name;  // 0x130
    u8 pad_0x138[0x230 - 0x138];
    UnkGuiDisplayObject* back;       // 0x230
    UnkGuiDisplayObject* highlight;  // 0x238
    UnkGuiDisplayObject* area_0x240;
    UnkGuiDisplayObject* area_0x248;
    UnkGuiDisplayObject* area_0x250;
    UnkGuiDisplayObject* area_0x258;
    CStrId id;          // 0x260
    CStrId default_id;  // 0x268
    CStrId id_0x270;
    CStrId on_focus_received;  // 0x278
    CStrId on_focus_lost;      // 0x280
    bool flag_0x288;
    CStrId section;     // 0x290: the blackboard section of the area
    CStrId id_0x298;
    CStrId id_0x2a0;
    CStrId id_0x2a8;
    CStrId id_0x2b0;
};
static_assert(__builtin_offsetof(UnkGlobalMapArea_b21f20, id) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkGlobalMapArea_b21f20, id_0x2b0) == 0x2b0, "layout");

// The id's text, counted as read.
static inline const CRntString& TextOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// The property's qualified id, built on first use.
static inline CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

// Reads the value of `key` from the blackboard section `section`; false when either is missing.
static inline bool ReadValue(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& key,
                             base::math::CVector3D* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        return fn_7100395d3c(s, &key.id, out);
    return false;
}

// The child of that name when it is a map area.
static inline UnkGuiDisplayObject* FindArea(UnkGuiDisplayObject* container, const CStrId& name) {
    UnkGuiDisplayObject* child = fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(container), name);
    if (!child)
        return nullptr;
    const CType* type = child->GetClass();
    return fn_710009d50c(type, GUI::CGlobalMapArea::refl_GetClass()) ? child : nullptr;
}

// The child of that name when it is a sprite.
static inline UnkGuiDisplayObject* FindSprite(UnkGuiDisplayObject* container, const CStrId& name) {
    UnkGuiDisplayObject* child = fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(container), name);
    if (!child)
        return nullptr;
    const CType* type = child->GetClass();
    return fn_710009d50c(type, fn_71011f6890()) ? child : nullptr;
}

void fn_7100b21f20(UnkGlobalMapArea_b21f20* self) {
    UnkGuiDisplayObject* object = reinterpret_cast<UnkGuiDisplayObject*>(self);
    if (self->id.data == &g_string_pool->empty) {
        // The name is "XX_<area>": the area id is what follows the prefix.
        UnkTunableLine name(TextOf(self->name));
        {
            u32 length = name.Length() - 3;
            const char* rest = name.Data() + 3;
            self->id.ReleaseAndTake(CStrId(*UnkTunableLine(rest, length).Str(), true));
        }
        UnkTunableLine text("Default");
        CRntString_Append(text.Str(), &TextOf(self->id));
        self->default_id.ReleaseAndTake(CStrId(*text.Str(), true));
        static const CStrId s_on_focus_received("OnFocusReceived", true);
        self->on_focus_received = s_on_focus_received;
        static const CStrId s_on_focus_lost("OnFocusLost", true);
        self->on_focus_lost = s_on_focus_lost;
    }

    base::math::CVector3D position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    fn_71011cdc30(object, ReadValue(&g_unk_7101d47310->field_0x968, self->section,
                                    Qid(reinterpret_cast<UnkPropertyEx<>&>(g_unk_71727ca210)), &position));

    UnkGuiDisplayObject* parent = self->parent;
    if (self->id_0x298.data != &g_string_pool->empty && !self->area_0x240)
        self->area_0x240 = FindArea(parent, self->id_0x298);
    if (self->id_0x2a0.data != &g_string_pool->empty && !self->area_0x248)
        self->area_0x248 = FindArea(parent, self->id_0x2a0);
    if (self->id_0x2a8.data != &g_string_pool->empty && !self->area_0x250)
        self->area_0x250 = FindArea(parent, self->id_0x2a8);
    if (self->id_0x2b0.data != &g_string_pool->empty && !self->area_0x258)
        self->area_0x258 = FindArea(parent, self->id_0x2b0);

    if (!self->back) {
        self->back = FindSprite(object, CStrId("Back", true));
        if (self->back)
            fn_71011cdc30(self->back, true);
    }
    if (!self->highlight)
        self->highlight = FindSprite(object, CStrId("Highlight", true));

    self->flag_0x288 = false;
    typedef void (*PlayFn)(UnkGlobalMapArea_b21f20*, const char*, bool);
    const char* animation = self->on_focus_lost.Text();
    reinterpret_cast<PlayFn>(self->vtable[0x1e8 / 8])(self, animation, false);
    fn_71011da0c0(reinterpret_cast<UnkContainer_71011da0c0*>(self), true);
    typedef void (*SetSpeedFn)(UnkGlobalMapArea_b21f20*, f32);
    reinterpret_cast<SetSpeedFn>(self->vtable[0x58 / 8])(self, 0.1f);
}
