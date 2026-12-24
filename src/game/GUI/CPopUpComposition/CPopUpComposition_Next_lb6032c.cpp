// GUI::CPopUpComposition's unit (tools/tu_map.py): closes the current pop-up (its script and callback)
// and shows the next queued one, or hides the composition when the queue is empty. Names and layouts
// are placeholders.
#include "base/global/CStrId.h"
#include "game/GUI/CArchivesInspectorComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU0.h"
#include "types.h"

using base::global::CStrId;

// The object at the game manager's +0x498: set up through vf_0x70 unless vf_0x68 says it is.
struct UnkPopUpService_b5fde0 {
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
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual bool vf_0x68();
    virtual void vf_0x70();
};

// A callback: an object and a function to call on it.
struct UnkPopUpHandler_b6032c {
    void* object;
    void (*function)(void*);

    UnkPopUpHandler_b6032c(const UnkPopUpHandler_b6032c& other) : object(other.object), function(other.function) {}
    UnkPopUpHandler_b6032c& operator=(const UnkPopUpHandler_b6032c& other) {
        object = other.object;
        function = other.function;
        return *this;
    }

    void Call() {
        if (function)
            function(object);
    }
};

// A queued pop-up: its two texts and its callback.
struct UnkPopUpEntry_b6032c {
    CStrId text;
    CStrId caption;
    UnkPopUpHandler_b6032c handler;
};
static_assert(sizeof(UnkPopUpEntry_b6032c) == 0x20, "UnkPopUpEntry_b6032c size");

// Moves an entry into a slot that holds none; `from` is left empty.
static inline void MoveEntry(UnkPopUpEntry_b6032c* to, UnkPopUpEntry_b6032c* from) {
    CStrId::MoveConstruct(&to->text, from->text);
    CStrId::MoveConstruct(&to->caption, from->caption);
    to->handler = from->handler;
}

struct UnkPopUp_b6032c {
    u8 pad_0x0[0x260];
    u8 field_0x260[0x80];  // a callback set (fn_7100af3364)
    bool field_0x2e0;
    bool field_0x2e1;
    bool showing;  // 0x2e2
    u8 pad_0x2e3[0xd];
    UnkPopUpEntry_b6032c* entries;  // 0x2f0: the pop-ups waiting to be shown
    u32 count;                      // 0x2f8
    u8 pad_0x2fc[0x2c];
    CStrId script;  // 0x328
    u8 pad_0x330[0x30];
    UnkPopUpHandler_b6032c on_close;  // 0x360

    // Runs the closing script, if any, and the close callback.
    void Close() {
        if (script.data != &g_string_pool->empty)
            fn_7100000790(script.Text(), g_empty_text);
        on_close.Call();
    }

    // Drops the first queued entry, moving the others down.
    void RemoveFirst() {
        if (count == 0)
            return;
        entries[0].~UnkPopUpEntry_b6032c();
        for (size_t i = 0, next = 1; i < count - 1; ++i, ++next) {
            MoveEntry(&entries[i], &entries[next]);
            entries[next].~UnkPopUpEntry_b6032c();
        }
        --count;
    }
};
static_assert(__builtin_offsetof(UnkPopUp_b6032c, entries) == 0x2f0, "UnkPopUp_b6032c layout");
static_assert(__builtin_offsetof(UnkPopUp_b6032c, on_close) == 0x360, "UnkPopUp_b6032c layout");

bool fn_7100b5f184(UnkPopUp_b6032c* self, const CStrId* text, const CStrId* caption, UnkPopUpHandler_b6032c handler,
                   bool show_prompt, u32 mode);

bool fn_7100b6032c(UnkPopUp_b6032c* self) {
    self->showing = false;
    if (self->count == 0) {
        if (self->field_0x2e0) {
            UnkPopUpService_b5fde0* service = static_cast<UnkPopUpService_b5fde0*>(g_unk_7101d47310->field_0x498);
            if (service->vf_0x68()) {
                self->field_0x2e0 = false;
                service->vf_0x70();
            }
        }
        UnkGuiDisplayObject* object = reinterpret_cast<UnkGuiDisplayObject*>(self);
        fn_71011cdc30(object, false);
        fn_71011cdce8(object, false);
        fn_71011cf2a4(object, false);
        self->field_0x2e1 = true;
        self->Close();
        UnkTutorialRequest* request = nullptr;
        fn_7100af3364(self->field_0x260, &request);
        return true;
    }

    self->Close();
    UnkPopUpEntry_b6032c next = self->entries[0];
    self->RemoveFirst();
    self->showing = true;
    fn_7100b5f184(self, &next.text, &next.caption, next.handler, true, 0);
    return true;
}
