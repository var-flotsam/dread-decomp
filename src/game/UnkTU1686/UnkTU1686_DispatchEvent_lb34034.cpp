// Unit 1686: passes a GUI event to a Lua handler. Pushes the event's display object, calls the
// handler with the event's name and property bag, and marks the event handled on success.
// Names and layouts are placeholders.

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "types.h"

int fn_7101075ad0(lua_State* L, UnkGuiDisplayObject* object);

extern const char* g_unk_7101cb6fd8[];  // the 43 event names, by kind

// The display object's name data: the text and a reference count.
struct UnkGuiObjectName {
    u8 pad_0x0[0x10];
    const char* field_0x10;
    u8 pad_0x18[0x2c];
    s32 field_0x44;
};
static_assert(__builtin_offsetof(UnkGuiObjectName, field_0x44) == 0x44, "UnkGuiObjectName layout");

struct UnkGuiObject {
    u8 pad_0x0[0x130];
    UnkGuiObjectName* field_0x130;
};

struct UnkGuiObjectHandle {
    u8 pad_0x0[0x10];
    UnkGuiObject* field_0x10;
};

// The event as this handler reads it.
struct UnkGuiEventView {
    UnkGuiObjectHandle* field_0x0;
    u32 field_0x8;
    u8 pad_0xc[0xe];
    bool field_0x1a;
};
static_assert(__builtin_offsetof(UnkGuiEventView, field_0x1a) == 0x1a, "UnkGuiEventView layout");

struct UnkGuiHandlerOwner {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual bool vf_0x10();
};

struct UnkGuiLuaHandler {
    u8 pad_0x0[0x8];
    UnkGuiHandlerOwner* field_0x8;
};

void fn_7100b34034(UnkGuiLuaHandler* self, UnkGuiEventView* ev) {
    base::global::CRntString name(g_unk_7101cb6fd8[ev->field_0x8]);
    UnkGuiObject* object = ev->field_0x0 ? ev->field_0x0->field_0x10 : nullptr;
    if (self->field_0x8 == nullptr || !self->field_0x8->vf_0x10())
        return;

    fn_7101075ad0(g_unk_7172a01d18, reinterpret_cast<UnkGuiDisplayObject*>(object));
    s32 nargs = fn_71010c0b40(g_unk_7172a01d18, "st", name.data ? name.data : g_empty_text,
                              fn_71012024f4(reinterpret_cast<UnkGuiEvent*>(ev))) + 1;
    char error[0x100];
    s32 result = 0;
    bool has_result = false;
    if (fn_71010c0d80(g_unk_7172a01d18, nargs, error, sizeof(error), &result, &has_result) != 0) {
        if (!has_result || result != 0)
            ev->field_0x1a = true;
        return;
    }

    const char* object_name = "[DESTROYED_DISPLAY_OBJECT]";
    if (ev->field_0x0 != nullptr) {
        UnkGuiObject* target = ev->field_0x0->field_0x10;
        if (target != nullptr) {
            UnkGuiObjectName* data = target->field_0x130;
            data->field_0x44++;
            object_name = target->field_0x130->field_0x10 ? target->field_0x130->field_0x10 : g_empty_text;
        }
    }
    base::global::CRntString message(object_name);
}
