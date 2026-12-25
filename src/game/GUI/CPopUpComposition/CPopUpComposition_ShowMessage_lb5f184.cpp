// GUI::CPopUpComposition's unit (tools/tu_map.py): shows a message with its accept prompt, or queues it when a pop-up
// is shown already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "types.h"
#include "UnkPopUpHandler.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StrIdBase;
using base::global::StringPool;
using base::global::StringPoolEntry;

void fn_7100b5f938(UnkPopUpComposition_ovb0085* self, u32 mode);   // Opens the pop-up.
void fn_7100b5effc(UnkPopUpComposition_ovb0085* self, f32 alpha);  // Sets the panel's alpha.

// The label paths (string ids' data): the text, the accept prompt, and the two prompts of a question.
extern u8* g_unk_71727653a0 __attribute__((visibility("hidden")));
extern u8* g_unk_71727653b0 __attribute__((visibility("hidden")));
extern u8* g_unk_71727653b8 __attribute__((visibility("hidden")));

// The id's text, counting a read.
static inline const char* IdText(u8* id) {
    StringPoolEntry* entry = reinterpret_cast<StringPoolEntry*>(id);
    ++entry->reads;
    return entry->string.data ? entry->string.data : g_empty_text;
}

// The id's string, counting a read.
static inline const CRntString& IdString(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// The game mode at the game manager's +0x498 (src/game/GUI/CPopUpComposition/fn_7100b5fde0.cpp).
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

// A string id that moves by taking the other's string, leaving it empty.
struct UnkPopUpId_lb5f184 : StrIdBase {
    UnkPopUpId_lb5f184(const CStrId& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkPopUpId_lb5f184(const UnkPopUpId_lb5f184& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkPopUpId_lb5f184(UnkPopUpId_lb5f184&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkPopUpId_lb5f184() { reinterpret_cast<CStrId*>(this)->Reset(); }
};

// The same callback (UnkPopUpHandler_b6032c), copied whole when assigned, as this file's functions do.
struct UnkPopUpHandler_lb5f184 {
    void* object;
    void (*function)(void*);

    UnkPopUpHandler_lb5f184(const UnkPopUpHandler_lb5f184& other) : object(other.object), function(other.function) {}
    UnkPopUpHandler_lb5f184& operator=(const UnkPopUpHandler_lb5f184& other) = default;

    void Clear() {
        function = nullptr;
        object = nullptr;
    }
};

// A pop-up that waits for the one shown to close.
struct UnkQueuedPopUp_lb5f184 {
    UnkPopUpId_lb5f184 text;
    UnkPopUpId_lb5f184 close_script;
    UnkPopUpHandler_lb5f184 on_accept;

    UnkQueuedPopUp_lb5f184(const CStrId& message, const CStrId& script, const UnkPopUpHandler_lb5f184& handler)
        : text(message), close_script(script), on_accept(handler) {}
    UnkQueuedPopUp_lb5f184(const UnkQueuedPopUp_lb5f184& other) = default;
    UnkQueuedPopUp_lb5f184(UnkQueuedPopUp_lb5f184&& other) = default;
};
static_assert(sizeof(UnkQueuedPopUp_lb5f184) == 0x20, "UnkQueuedPopUp_lb5f184 size");

// The composition as it is used here (include/reflected/GUI/CPopUpComposition.h names its members).
struct UnkPopUpView_lb5f184 : UnkGuiDisplayObject {
    u8 pad_0x198[0x148];
    bool paused_game;     // 0x2e0
    bool input_blocked;   // 0x2e1
    bool showing_queued;  // 0x2e2
    u8 pad_0x2e3[0x5];
    s32 kind;                                  // 0x2e8: 0 for a message, 1 for a question
    CRntVector<UnkQueuedPopUp_lb5f184> queue;  // 0x2f0
    u8 pad_0x318[0x10];
    CStrId close_script;                       // 0x328
    UnkPopUpHandler_lb5f184 on_message_accept;  // 0x330
    UnkPopUpHandler_lb5f184 on_prompt_accept;   // 0x340
    UnkPopUpHandler_lb5f184 on_back;            // 0x350
    u8 pad_0x360[0x44];
    f32 panel_alpha;  // 0x3a4
};
static_assert(__builtin_offsetof(UnkPopUpView_lb5f184, paused_game) == 0x2e0, "layout");
static_assert(__builtin_offsetof(UnkPopUpView_lb5f184, queue) == 0x2f0, "layout");
static_assert(__builtin_offsetof(UnkPopUpView_lb5f184, panel_alpha) == 0x3a4, "layout");

// A label with its number of lines.
struct UnkPopUpLabel_lb5f184 : UnkGuiDisplayObject {
    u8 pad_0x198[0x130];
    s32 line_count;  // 0x2c8
};
static_assert(__builtin_offsetof(UnkPopUpLabel_lb5f184, line_count) == 0x2c8, "layout");

// The slot of the game manager's id table read here: the accept prompt's text under a message of several lines.
struct UnkPopUpIds_lb5f184 {
    u8 pad_0x0[0x240];
    CStrId field_0x240;
};

// The label at the path held in `id`, or null.
static inline UnkGuiDisplayObject* FindLabel(UnkGuiDisplayObject* self, u8* id) {
    UnkGuiDisplayObject* object;
    {
        CRntString path(IdText(id));
        object = fn_71011d9508(self, reinterpret_cast<const char* const*>(&path));
        if (object && !fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(object->GetClass()),
                                     reinterpret_cast<const base::reflection::CType*>(fn_71011e8dfc())))
            object = nullptr;
    }
    return object;
}

struct UnkPopUp_b6032c;

// Returns whether the message is shown now.
bool fn_7100b5f184(UnkPopUp_b6032c* popup, const CStrId* text, const CStrId* script, UnkPopUpHandler_b6032c handler,
                   bool show_prompt, u32 mode) {
    UnkPopUpView_lb5f184* self = reinterpret_cast<UnkPopUpView_lb5f184*>(popup);
    UnkPopUpService_b5fde0* service = static_cast<UnkPopUpService_b5fde0*>(g_unk_7101d47310->field_0x498);
    if (!service->vf_0x68()) {
        self->paused_game = true;
        service->vf_0x70();
    }

    if (self->field_0xb4 && !self->showing_queued) {
        UnkQueuedPopUp_lb5f184 message(*text, *script, reinterpret_cast<const UnkPopUpHandler_lb5f184&>(handler));
        self->queue.EmplaceBack(UnkQueuedPopUp_lb5f184(message));
        return false;
    }

    UnkGuiDisplayObject* text_label = FindLabel(self, g_unk_71727653a0);
    UnkGuiDisplayObject* prompt_label = FindLabel(self, g_unk_71727653a8);
    UnkGuiDisplayObject* accept_label = FindLabel(self, g_unk_71727653b0);
    UnkGuiDisplayObject* back_label = FindLabel(self, g_unk_71727653b8);

    fn_7100b5f938(reinterpret_cast<UnkPopUpComposition_ovb0085*>(popup), mode);
    fn_71011cf2a4(self, true);
    fn_71011b6bbc(g_unk_717271e8f8, self, false);
    self->input_blocked = true;

    fn_71011cdce8(accept_label, false);
    fn_71011cdce8(back_label, false);
    fn_71011ecfbc(static_cast<UnkGuiLabel*>(text_label), reinterpret_cast<const char32_t*>(text));
    fn_71011cdce8(prompt_label, show_prompt);
    if (static_cast<UnkPopUpLabel_lb5f184*>(text_label)->line_count >= 2)
        fn_71011ec424(prompt_label,
                      IdString(reinterpret_cast<UnkPopUpIds_lb5f184&>(GameManagerIdTable()).field_0x240));
    else
        fn_71011ec424(prompt_label, CRntString("#GUI_A_ACCEPT"));

    self->kind = 0;
    self->close_script = CStrId::Empty();
    self->on_back.Clear();
    self->on_prompt_accept.Clear();
    self->on_message_accept.Clear();
    self->close_script = *script;
    self->on_message_accept = reinterpret_cast<const UnkPopUpHandler_lb5f184&>(handler);
    self->panel_alpha = -1.0f;
    fn_7100b5effc(reinterpret_cast<UnkPopUpComposition_ovb0085*>(popup), 1.0f);
    return true;
}
