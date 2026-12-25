#pragma once

// The boss rush results screens' GUI setup: compositions looked up through the GUI registry, and
// their children found by name hash and class. Class names come from reflection (GUI::CLabel,
// GUI::CSprite); names and layouts are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <functional>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2747.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"

// The mode globals, declared as the other files declare them; the functions here read them as
// unk_gui::UnkStats.
struct UnkModeFlags;

namespace unk_gui {

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::CClass;
using UnkClass = CClass;  // the name the includers (fn_7100b921e0, fn_7100b94320) still use

using UnkGuiObj = ::UnkGuiDisplayObject;  // game/UnkGuiDisplayObject.h: GetClass() and field_0x190

// A text string built from a number: the label's text (game/UnkGuiLabel.h).
struct UnkText : ::UnkGuiText {
    ~UnkText();  // fn_7100066e44
};

// Times per boss id (the layout of base::UnkKeyedValueLookup).
struct UnkTimes {
    f32* values;
    s32* keys;
    u32 count;

    f32* End() { return &values[count]; }
    f32* Find(s32 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
};

struct UnkStats {
    u8 unk_0x0[0xb8];
    bool field_0xb8;
    bool field_0xb9;
    u8 unk_0xba[0x16];
    s32 field_0xd0;
    u8 unk_0xd4[0x2c];
    s32 field_0x100;
    u8 unk_0x104[0x934];
    f64 field_0xa38;
    u8 unk_0xa40[0x1f0];
    UnkTimes times;
    u8 unk_0xc48[0x18];
    s32 field_0xc60;
    f32 field_0xc64;
    bool field_0xc68;
};

struct UnkMode {
    u8 unk_0x0[0x550];
    bool survival;
};

struct UnkOwner {
    u8 unk_0x0[0x8];
    UnkMode* mode;
};

extern CStrId g_unk_7172769ca0[2] __attribute__((visibility("hidden")));  // background ids

using ::fn_71011d9508;  // game/GUI/CDisplayObjectContainer.h
using ::fn_71011cfba8;  // game/UnkTU2747.h
void fn_71011ccb28(UnkGuiObj* object, f32 value);
void fn_71011cc844(UnkGuiObj* object, f32 value);
void fn_71011ed0f0(UnkGuiObj* label, s32 value);
UnkText fn_7100af45b0(s32 seconds, bool show_plus);
using ::fn_7100eb7358;  // game/UnkTU2567.h
void fn_7100b95760(UnkGuiObj* button, const s32* id, const std::function<void()>& f,
                   void* unk, u32 flags);
void fn_7100b951f4(UnkGuiObj* button, const s32* id, const std::function<void()>& f,
                   void* unk, u32 flags);

// Copied member by member.
struct UnkColor {
    f32 r, g, b, a;

    UnkColor(const UnkColor& other) : r(other.r), g(other.g), b(other.b), a(other.a) {}
};

using UnkVec2f = base::math::CVector2D;

extern const UnkColor g_unk_7101aa00a8;
extern const UnkColor g_unk_7101aa00b8;
extern const UnkColor g_unk_7101aa00c8;

const CStrId& fn_7100af4650(u32 boss, bool practice);  // The text id of a boss's name.
void fn_71011cfc24(UnkGuiObj* object, const UnkColor& color, u32 value);
f32 fn_7100dce130(UnkStats* stats);

// Rounds toward zero.
inline f32 Trunc(f32 t) { return t > 0.0f ? __builtin_floorf(t) : __builtin_ceilf(t); }

// The child of `composition` with this name when it is of the class `get_class` returns, else
// null.
inline UnkGuiObj* FindChild(UnkGuiObj* composition, const char* name,
                                   const CClass* (*get_class)()) {
    UnkGuiObj* child = fn_71011d98ec(static_cast<UnkGuiDisplayObjectContainer*>(composition),
                                     StringCrc64(name, __builtin_strlen(name)));
    return child && fn_710009d50c(child->GetClass(), get_class()) ? child : nullptr;
}

}  // namespace unk_gui
