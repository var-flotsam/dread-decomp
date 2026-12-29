// GUI::CBoolTunableButton's unit (tools/tu_map.py unit 1652): fn_7100af3d60 toggles the button's
// value (+0x2b0): the label (+0x2a8) shows the new "true"/"false" text and is refreshed; when the
// button is bound to a reflected object (+0x2b8) and field (+0x2c0), the field is set to the new
// value (fn_71000e7a80, as src/base/UnkTunableRegistry.cpp's SetField); when it has a script name
// (+0x2c8), that script function is called with the value (fn_7100000790, "b").
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/GUI/CLabel.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU85.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntString;

using UnkGuiObj = UnkGuiDisplayObject;

struct UnkReflField;
struct UnkReflFieldObject;
struct UnkReflValueArg;

struct UnkBoolTunableObject_b0119 {
    virtual const void* vf_0x0();
};

struct UnkBoolTunableButton_b0119 {
    u8 pad_0x0[0x2a8];
    UnkGuiObj* label;                       // 0x2a8
    bool value;                             // 0x2b0
    UnkBoolTunableObject_b0119* object;     // 0x2b8
    UnkReflField* field;                    // 0x2c0
    base::global::StringPoolEntry* script;  // 0x2c8: the script's name
};

void CBoolTunableButton_ToggleValue(UnkBoolTunableButton_b0119* self) {
    UnkGuiObj* label = self->label;
    self->value = !self->value;
    if (self->value)
        fn_71011ec424(label, CRntString("true"));
    else
        fn_71011ec424(label, CRntString("false"));
    fn_71011cd5a0(self->label);
    if (UnkBoolTunableObject_b0119* object = self->object) {
        if (self->field) {
            UnkTypedValue obj = {static_cast<const base::reflection::CType*>(object->vf_0x0()), object};
            UnkReflField* field = self->field;
            UnkTypedValue value = {base::reflection::ValueType<bool>(), &self->value};
            SetReflectedFieldValue(field, reinterpret_cast<const UnkReflFieldObject*>(&obj),
                          reinterpret_cast<UnkReflValueArg*>(&value));
        }
    }
    base::global::StringPoolEntry* script = self->script;
    if (script != &g_string_pool->empty) {
        ++script->reads;
        const char* name = self->script->string.data;
        fn_7100000790(name ? name : g_empty_text, "b", self->value);
    }
}
