// GUI::CLabel unit (tools/tu_map.py unit 2752, the name from reflection): the label's set-up and
// destructor, its updates (language and layout, typing), its scroll buttons, its page and
// line bookkeeping (the pages at +0x2c0, a list of pages each holding a list of lines, each line a text
// object with its glyphs) and a number shown as its text. The layouts follow
// src/game/GUI/CLabel.cpp's UnkLabelLayout, UnkLabelPage, UnkLabelLine and UnkLabelGlyph.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>
#include <wchar.h>

#include "../../../game_s7/UnkGuiS7.h"
#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/CVector.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU0.h"
#include "game/UnkTU135.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;
using base::global::CRntString;
using base::global::CStrId;

// As src/game/GUI/CLabel.cpp declares them.
struct UnkLayoutText;
struct UnkLabelLayout;

struct UnkLabelFontView_b52;
s32 CLabel_GetVisibleLineCount(UnkLabelFontView_b52* self);

// The language singleton (src/game/UnkLanguage.cpp) and its current language.
struct UnkLanguage;

// ---------------------------------------------------------------------------------------------
// A number shown as the label's text.

void unk_gui::fn_71011ed0f0(UnkGuiObj* label, s32 value) {
    wchar_t buf[16];
    swprintf(buf, 16, L"%d", value);
    UnkGuiText text;
    fn_7100066a50(&text, reinterpret_cast<const char32_t*>(buf));
    fn_71011ec468(static_cast<UnkGuiLabel*>(label), text, false);
    fn_7100066e44(&text);
}

// ---------------------------------------------------------------------------------------------
// The label's set-up on the display object's: empty texts, an empty suffix for embedded sprites and the GUI root's
// default font, at most 1000 lines to a page, the alignments, the scroll step and the typing state.

struct UnkLabelInit_b0035 {
    u8 base[0x185];
    bool field_0x185;
    u8 pad_0x186[0x92];
    u8 localized_text[0x20];  // 0x218
    u8 source_text[0x20];              // 0x238
    bool dirty;                        // 0x258
    u8 pad_0x259[7];
    CStrId font_id;                    // 0x260
    CRntString EmbeddedSpritesSuffix;  // 0x268
    u8 pad_0x268[0x30 - sizeof(CRntString)];
    void* font;                        // 0x298
    bool field_0x2a0;
    u8 pad_0x2a1[3];
    s32 step;                          // 0x2a4
    f32 max_width;                     // 0x2a8
    u32 MaxLinesPerPage;               // 0x2ac
    s32 LineHeightOverride;            // 0x2b0
    u32 h_align;                       // 0x2b4
    u8 pad_0x2b8[0x38];
    s32 CurrentPage;                   // 0x2f0
    bool field_0x2f4;
    u8 pad_0x2f5[7];
    bool tags;                         // 0x2fc
    u8 pad_0x2fd[0xb];
    s32 MinCharWidth;                  // 0x308
    u32 field_0x30c;
    s32 field_0x310;
    u32 field_0x314;
    f32 field_0x318;
    f32 field_0x31c;
    u8 pad_0x320[8];
    u32 v_align;                       // 0x328
};
static_assert(__builtin_offsetof(UnkLabelInit_b0035, v_align) == 0x328, "UnkLabelInit_b0035 layout");

void CLabel_SetDefaults(UnkLabelInit_b0035* self) {
    fn_71011cd4b4(self);
    self->field_0x185 = true;
    fn_7100066af0(reinterpret_cast<UnkLayoutText*>(self->localized_text), U"");
    fn_7100066af0(reinterpret_cast<UnkLayoutText*>(self->source_text), U"");
    self->max_width = 1.0f;
    self->MaxLinesPerPage = 1000;
    self->dirty = true;
    self->h_align = 1;
    self->v_align = 1;
    self->field_0x2a0 = false;
    self->CurrentPage = -1;
    self->field_0x2f4 = false;
    self->tags = true;
    CRntString_AssignCString(&self->EmbeddedSpritesSuffix, "");
    self->font_id = fn_71011b8920(g_unk_717271e8f8);
    self->MinCharWidth = -1;
    self->field_0x30c = 0;
    self->field_0x310 = -1;
    self->field_0x314 = 0;
    self->field_0x318 = -1.0f;
    self->field_0x31c = 1.0f;
    self->step = 2;
}

// ---------------------------------------------------------------------------------------------
// The label's destructor: the page list's nodes, the embedded sprites' suffix and the font id, the two texts and the
// callback set at +0x198 (its callbacks are detached first), then the display object's.

// A callback of the set: its first word points back at the set.
struct UnkLabelCallback_b0035 {
    void* set;
};

struct UnkLabelDtorPageNode_b0035 {
    void* page;
    UnkLabelDtorPageNode_b0035* next;
};

struct UnkLabelDtor_b0035 {
    char* vtable;
    u8 pad_0x8[0x190];
    base::global::CRntVector<UnkLabelCallback_b0035*> items;           // 0x198
    base::global::CRntVector<UnkLabelCallback_b0035*> pending_add;     // 0x1c0
    base::global::CRntVector<UnkLabelCallback_b0035*> pending_remove;  // 0x1e8
    bool locked;                                              // 0x210
    u8 pad_0x211[7];
    u8 localized_text[0x20];  // 0x218
    u8 source_text[0x20];  // 0x238
    u8 pad_0x258[8];
    base::UnkStrIdMember font_id;      // 0x260
    CRntString EmbeddedSpritesSuffix;  // 0x268
    u8 pad_0x268[0x58 - sizeof(CRntString)];
    char* pages_vtable;  // 0x2c0
    u32 page_count;      // 0x2c8
    u8 pad_0x2cc[4];
    UnkLabelDtorPageNode_b0035* pages;  // 0x2d0
    UnkLabelDtorPageNode_b0035* pages_tail;
    base::IAllocator* allocator;  // 0x2e0
};
static_assert(__builtin_offsetof(UnkLabelDtor_b0035, allocator) == 0x2e0, "UnkLabelDtor_b0035 layout");

void fn_71011ebfa0(UnkLabelDtor_b0035* self) {
    self->vtable = g_unk_7101cb6380 + 0x10;
    self->pages_vtable = g_unk_7101cb65e8 + 0x10;
    for (UnkLabelDtorPageNode_b0035* n = self->pages; n;) {
        UnkLabelDtorPageNode_b0035* next = n->next;
        self->allocator->Free(n);
        n = next;
    }
    self->page_count = 0;
    self->pages = nullptr;
    self->pages_tail = nullptr;
    CRntString_Destroy(&self->EmbeddedSpritesSuffix);
    self->font_id.~UnkStrIdMemberOf();
    fn_7100066e44(self->source_text);
    fn_7100066e44(self->localized_text);
    for (UnkLabelCallback_b0035 **it = self->items.data, **end = it + self->items.count; it != end; ++it)
        (*it)->set = nullptr;
    self->items.count = 0;
    self->pending_add.count = 0;
    self->pending_remove.count = 0;
    self->pending_remove.Free();
    self->pending_add.Free();
    self->items.Free();
    fn_71011ccfb4(reinterpret_cast<char*>(self));
}

// ---------------------------------------------------------------------------------------------
// The lines and their glyphs, and dropping all pages.

// A glyph of a line (0x30 bytes): its id and the object made for it in a frame.
struct UnkLabelGlyph_b0035 {
    u32 kind;
    base::UnkStrIdMember id;  // 0x8
    u8 pad_0x10[0x14];
    s32 frame;     // 0x24
    void* object;  // 0x28

    ~UnkLabelGlyph_b0035() {
        if (object && frame != 0x7fffffff) {
            fn_71011bab80(g_unk_717271e8f8, object, frame);
            object = nullptr;
        }
    }
};
static_assert(sizeof(UnkLabelGlyph_b0035) == 0x30, "UnkLabelGlyph_b0035 layout");

// A line (0x70 bytes): its frame, its text, its glyphs and its text object.
struct UnkLabelLine_b0035 {
    s32 frame;
    u8 pad_0x4[4];
    u8 text[0x20];  // 0x8
    u8 pad_0x28[0x18];
    base::global::CRntVector<UnkLabelGlyph_b0035> glyphs;  // 0x40
    void* object;                                 // 0x68
};
static_assert(__builtin_offsetof(UnkLabelLine_b0035, object) == 0x68, "UnkLabelLine_b0035 layout");

// The line's destructor: gives its text object and its glyphs' objects back to the GUI root.
void fn_71011ef420(UnkLabelLine_b0035* self) {
    if (self->object)
        fn_71011baba0(g_unk_717271e8f8, self->object, self->frame);
    self->glyphs.Free();
    fn_7100066e44(self->text);
}

template <class T>
struct UnkLabelNode_b0035 {
    T* data;
    UnkLabelNode_b0035* next;
};

// A list of owned pointers in nodes from an allocator.
template <class T>
struct UnkLabelList_b0035 {
    UnkLabelNode_b0035<T>* head;
    UnkLabelNode_b0035<T>* tail;
    base::IAllocator* allocator;

    void FreeNodes() {
        for (UnkLabelNode_b0035<T>* n = head; n;) {
            UnkLabelNode_b0035<T>* next = n->next;
            allocator->Free(n);
            n = next;
        }
    }
};

// A page: its lines, deleted with it.
struct UnkLabelPage_b0035 {
    u8 pad_0x0[0x18];
    UnkLabelList_b0035<UnkLabelLine_b0035> lines;  // 0x18

    ~UnkLabelPage_b0035() {
        for (UnkLabelNode_b0035<UnkLabelLine_b0035>* n = lines.head; n; n = n->next) {
            if (UnkLabelLine_b0035* line = n->data) {
                fn_71011ef420(line);
                fn_7100083c00(line);
                n->data = nullptr;
            }
        }
        lines.FreeNodes();
    }
};

struct UnkLabelPages_b0035 {
    u8 pad_0x0[0x2c8];
    u32 page_count;  // 0x2c8
    u8 pad_0x2cc[4];
    UnkLabelList_b0035<UnkLabelPage_b0035> pages;  // 0x2d0
    u8 pad_0x2e8[8];
    s32 CurrentPage;  // 0x2f0
};
static_assert(__builtin_offsetof(UnkLabelPages_b0035, CurrentPage) == 0x2f0, "UnkLabelPages_b0035 layout");

// Drops the label's pages and their lines.
void fn_71011ec314(UnkLabelLayout* layout) {
    auto* self = reinterpret_cast<UnkLabelPages_b0035*>(layout);
    for (UnkLabelNode_b0035<UnkLabelPage_b0035>* n = self->pages.head; n; n = n->next) {
        if (UnkLabelPage_b0035* page = n->data) {
            page->~UnkLabelPage_b0035();
            fn_7100083c00(page);
            n->data = nullptr;
        }
    }
    self->pages.FreeNodes();
    self->page_count = 0;
    self->pages.head = nullptr;
    self->pages.tail = nullptr;
    self->CurrentPage = -1;
}

// ---------------------------------------------------------------------------------------------
// The current page (+0x2f0): the lines of it left below, and the label sized to it.

struct UnkLabelPageInfo_b0035 {
    f32 width;
    f32 height;
    u8 pad_0x8[8];
    s32 line_count;  // 0x10
};

struct UnkLabelCurrentPage_b0035 {
    u8 pad_0x0[0x8c];
    base::math::CVector2D size;  // 0x8c
    u8 pad_0x94[0x20c];
    bool keep_width;  // 0x2a0
    u8 pad_0x2a1[0x27];
    u32 page_count;  // 0x2c8
    u8 pad_0x2cc[4];
    UnkLabelNode_b0035<UnkLabelPageInfo_b0035>* pages;  // 0x2d0
    u8 pad_0x2d8[0x18];
    s32 CurrentPage;  // 0x2f0
};
static_assert(__builtin_offsetof(UnkLabelCurrentPage_b0035, CurrentPage) == 0x2f0, "UnkLabelCurrentPage_b0035 layout");

static inline UnkLabelPageInfo_b0035* PageAt(UnkLabelCurrentPage_b0035* self, s32 index) {
    UnkLabelNode_b0035<UnkLabelPageInfo_b0035>* node = self->pages;
    for (s32 i = 0; i < index; ++i)
        node = node->next;
    return node->data;
}

// The current page's line count less the lines that fit the label (fn_71011eedd0), at least 0; 0
// without a current page.
s32 fn_71011ef398(UnkLabelCurrentPage_b0035* self) {
    s32 index = self->CurrentPage;
    if (index < 0)
        return 0;
    s32 count = PageAt(self, index)->line_count;
    s32 rest = count - CLabel_GetVisibleLineCount(reinterpret_cast<UnkLabelFontView_b52*>(self));
    return rest > 0 ? rest : 0;
}

// Sizes the label to its current page: its height, and its width unless +0x2a0 keeps it.
void fn_71011ef2e8(UnkLabelCurrentPage_b0035* self) {
    if (!self->page_count)
        return;
    s32 index = self->CurrentPage;
    if (index < 0)
        return;
    base::math::CVector2D size;
    size.x = self->size.x;
    size.y = self->size.y;
    UnkLabelPageInfo_b0035 page = *PageAt(self, index);
    size.y = page.height;
    if (!self->keep_width)
        size.x = page.width;
    fn_71011cf8d0(reinterpret_cast<UnkGuiDisplayObject*>(self), &size);
}

// ---------------------------------------------------------------------------------------------
// The scroll buttons: the top line shown (+0x190) moved down and up by +0x2a4, from 0 to the last that
// fills the label (+0x18c; +0x321 wraps around), each after the display object's handler, marking the input handled.

struct UnkGuiInput_b0035 {
    u8 pad_0x0[0x1a];
    bool handled;  // 0x1a
};

struct UnkLabelScroller_b0035 {
    u8 pad_0x0[0x184];
    bool changed;  // 0x184: as UnkGuiDisplayObject's field_0x184
    u8 pad_0x185[7];
    s32 max_top_line;  // 0x18c
    s32 top_line;      // 0x190
    u8 pad_0x194[0x110];
    s32 scroll_step;  // 0x2a4
    u8 pad_0x2a8[0x58];
    s32 shown_top_line;
    u8 pad_0x304[0xc];
    s32 visible_char_count;
    u8 pad_0x314[0xd];
    bool wrap;  // 0x321
};
static_assert(__builtin_offsetof(UnkLabelScroller_b0035, wrap) == 0x321, "UnkLabelScroller_b0035 layout");

void fn_71011cf740(UnkGuiDisplayObject* self, UnkGuiInput_b0035* input);
void fn_71011cf73c(UnkGuiDisplayObject* self, UnkGuiInput_b0035* input);

// Runs vf_0xa0 the first time the label changes.
static inline void Touch_b0035(UnkLabelScroller_b0035* label) {
    auto* self = reinterpret_cast<UnkGuiDisplayObject*>(label);
    if (!self->field_0x184) {
        self->field_0x184 = true;
        self->vf_0xa0();
    }
}

void fn_71011ee9e0(UnkLabelScroller_b0035* self, UnkGuiInput_b0035* input) {
    fn_71011cf740(reinterpret_cast<UnkGuiDisplayObject*>(self), input);
    s32 max_top_line = self->max_top_line;
    if (max_top_line >= 1) {
        if (self->top_line != max_top_line) {
            s32 next = self->top_line + self->scroll_step;
            self->top_line = next < max_top_line ? next : max_top_line;
        } else if (self->wrap) {
            self->top_line = 0;
        }
        if (self->visible_char_count != -1) {
            self->visible_char_count = -1;
            Touch_b0035(self);
        }
        self->shown_top_line = self->top_line;
        Touch_b0035(self);
    }
    input->handled = true;
}

void fn_71011ee8f8(UnkLabelScroller_b0035* self, UnkGuiInput_b0035* input) {
    fn_71011cf73c(reinterpret_cast<UnkGuiDisplayObject*>(self), input);
    s32 max_top_line = self->max_top_line;
    if (max_top_line >= 1) {
        if (self->top_line != 0) {
            s32 prev = self->top_line - self->scroll_step;
            self->top_line = prev > 0 ? prev : 0;
        } else if (self->wrap) {
            self->top_line = max_top_line;
        }
        if (self->visible_char_count != -1) {
            self->visible_char_count = -1;
            Touch_b0035(self);
        }
        self->shown_top_line = self->top_line;
        Touch_b0035(self);
    }
    input->handled = true;
}

// ---------------------------------------------------------------------------------------------
// The font: looked up once in the GUI root's cache by the label's font path (+0x260), while the
// label has a frame and a path.

struct UnkLabelFontView_b0035 {
    u8 pad_0x0[0x260];
    base::UnkStrIdMember font_path;  // 0x260
    u8 pad_0x268[0x30];
    void* font;                      // 0x298
    u8 pad_0x2a0[0x10];
    s32 line_height;                 // 0x2b0: negative to take the font's (its height of ' ')
};

template <class T>
static inline UnkGuiObjectState* State(T* self) {
    return fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self));
}

template <class T>
static inline void* Font(T* self) {
    if (!self->font && State(self)->stage_key != 0x7fffffff &&
        self->font_path.data != &g_string_pool->empty) {
        auto lookup = reinterpret_cast<void* (*)(UnkGuiRoot*, const base::UnkStrIdMember*)>(CGUIManager_GetOrLoadCachedByPath);
        self->font = lookup(g_unk_717271e8f8, &self->font_path);
    }
    return self->font;
}

// Lays the text out again once the font is known, and refreshes it.
template <class T>
static inline void Relayout(T* self) {
    if (!Font(self))
        return;
    fn_71011ed1e8(reinterpret_cast<UnkLabelLayout*>(self), true);
    fn_71011ec768(reinterpret_cast<UnkLabelLayout*>(self));
}

// The label's line height in its frame's units: 0 without a font.
f32 CLabel_GetLineHeight(UnkLabelFontView_b0035* self) {
    void* font = Font(self);
    if (!font)
        return 0.0f;
    f32 height;
    if (self->line_height >= 0)
        height = (f32)self->line_height;
    else
        height = (f32)fn_71001479dc(font, 0x20);
    UnkGuiObjectState* state = State(self);
    return fn_71011b7e7c(g_unk_717271e8f8, state->stage_key,
                         &static_cast<const base::math::CVector2D&>(base::math::CVector2D{0.0f, height}))
        .y;
}

// ---------------------------------------------------------------------------------------------
// The label's update: after a language change it takes its font again and re-sets its text, lays
// the text out while it is dirty, and takes its last top line from vf_0x230 (scrolling back to the first line
// unless +0x320 keeps the one shown).

static inline UnkLanguage* Language_b0035() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

struct UnkLabelUpdate_b0035 {
    void** vtable;
    u8 pad_0x8[0x17c];
    bool changed;  // 0x184: as UnkGuiDisplayObject's field_0x184
    u8 pad_0x185[7];
    s32 max_top_line;  // 0x18c
    s32 top_line;      // 0x190
    u8 pad_0x194[0xa4];
    UnkGuiText source_text;  // 0x238
    bool dirty;              // 0x258
    u8 pad_0x259[7];
    base::UnkStrIdMember font_path;  // 0x260
    u8 pad_0x268[0x30];
    void* font;  // 0x298
    u8 pad_0x2a0[0x60];
    s32 shown_top_line;
    u8 pad_0x304[0x1c];
    bool keep_top_line;  // 0x320
    u8 pad_0x321[0xb];
    s32 language;  // 0x32c
};
static_assert(__builtin_offsetof(UnkLabelUpdate_b0035, language) == 0x32c, "UnkLabelUpdate_b0035 layout");

void fn_71011ef164(UnkLabelUpdate_b0035* self) {
    auto* object = reinterpret_cast<UnkGuiDisplayObject*>(self);
    fn_71011cee10(object);
    if (!self->dirty) {
        fn_71011ec768(reinterpret_cast<UnkLabelLayout*>(self));
        return;
    }
    s32 language = fn_710119c9f4(Language_b0035());
    if (self->language != language) {
        self->language = language;
        auto lookup = reinterpret_cast<void* (*)(UnkGuiRoot*, const base::UnkStrIdMember*)>(CGUIManager_GetOrLoadCachedByPath);
        self->font = lookup(g_unk_717271e8f8, &self->font_path);
        fn_71011ec468(static_cast<UnkGuiLabel*>(object), self->source_text, true);
    }
    Relayout(self);
    self->max_top_line = reinterpret_cast<s32 (*)(UnkLabelUpdate_b0035*)>(self->vtable[0x230 / 8])(self);
    if (!self->keep_top_line)
        self->top_line = 0;
    self->shown_top_line = self->top_line;
    if (!self->changed) {
        self->changed = true;
        object->vf_0xa0();
    }
}

// ---------------------------------------------------------------------------------------------
// Typing: the characters of all the lines' text objects (+0x314), how many of them are shown +0x310 (up
// to +0x30c, those of the lines on show), how many are typed so far +0x318 (negative when not typing) and
// the part of them to show +0x31c; the set at +0x198 is told when the last character is reached.

struct UnkLabelCountTextNode_b0035 {
    u8 pad_0x0[0xdc];
    s32 length;  // 0xdc: its characters
};
struct UnkLabelCountObject_b0035 {
    u8 pad_0x0[0x130];
    UnkLabelCountTextNode_b0035* node;  // 0x130
};
struct UnkLabelCountLine_b0035 {
    u8 pad_0x0[0x68];
    UnkLabelCountObject_b0035* object;  // 0x68
};
struct UnkLabelCountPage_b0035 {
    u8 pad_0x0[0x18];
    UnkLabelNode_b0035<UnkLabelCountLine_b0035>* lines;  // 0x18
};

struct UnkLabelTyper_b0035 {
    u8 pad_0x0[0x184];
    bool changed;  // 0x184: as UnkGuiDisplayObject's field_0x184
    u8 pad_0x185[0x13];
    DeferredSet<DeferredCallback<bool>> on_typing_finished;  // 0x198
    u8 pad_0x218[0x48];
    base::UnkStrIdMember font_path;  // 0x260
    u8 pad_0x268[0x30];
    void* font;  // 0x298
    u8 pad_0x2a0[0x30];
    UnkLabelNode_b0035<UnkLabelCountPage_b0035>* pages;  // 0x2d0
    u8 pad_0x2d8[0x34];
    s32 char_count;          // 0x30c
    s32 visible_char_count;  // 0x310
    s32 total_char_count;    // 0x314
    f32 typed_char_count;    // 0x318
    f32 visible_fraction;    // 0x31c: 0 to 1, else none
};
static_assert(__builtin_offsetof(UnkLabelTyper_b0035, visible_fraction) == 0x31c, "UnkLabelTyper_b0035 layout");

static inline void Touch_b0035(UnkLabelTyper_b0035* self) {
    if (!self->changed) {
        self->changed = true;
        reinterpret_cast<UnkGuiDisplayObject*>(self)->vf_0xa0();
    }
}

// Starts the typing: lays the text out, counts its characters, lays it out again and shows none of them.
void fn_71011ef574(UnkLabelTyper_b0035* self) {
    Relayout(self);
    self->total_char_count = 0;
    for (auto* page = self->pages; page; page = page->next) {
        for (auto* line = page->data->lines; line; line = line->next) {
            s32 total_char_count = self->total_char_count + line->data->object->node->length;
            self->total_char_count = total_char_count;
        }
    }
    Relayout(self);
    if (self->visible_char_count != 0 && self->char_count >= 0) {
        self->visible_char_count = 0;
        Touch_b0035(self);
    }
    self->typed_char_count = 0.0f;
}

// Shows `count` characters when that is not the `current` number and the lines on show have as many.
static inline void ShowChars(UnkLabelTyper_b0035* self, s32 current, s32 count) {
    if (count >= 0 && current != count && self->char_count >= count) {
        self->visible_char_count = count;
        Touch_b0035(self);
    }
}

// The label's update: types 33 characters a second while it types, or shows the part of its text
// +0x31c asks for; then the display object's update.
void fn_71011eeab4(UnkLabelTyper_b0035* self, f32 dt) {
    if (self->typed_char_count >= 0.0f) {
        f32 typed_char_count = dt * 33.0f + self->typed_char_count;
        s32 visible_char_count = (s32)floorf(typed_char_count);
        s32 total_char_count = self->total_char_count;
        s32 current = self->visible_char_count;
        self->typed_char_count = typed_char_count;
        if (visible_char_count < total_char_count) {
            ShowChars(self, current, visible_char_count);
        } else {
            ShowChars(self, current, total_char_count);
            self->typed_char_count = -1.0f;
            bool end = true;
            fn_71000303c0(&self->on_typing_finished, &end);
        }
    } else {
        f32 visible_fraction = self->visible_fraction;
        if (visible_fraction >= 0.0f && visible_fraction <= 1.0f && self->total_char_count >= 1) {
            s32 total_char_count = self->total_char_count;
            s32 visible_char_count = (s32)ceilf(visible_fraction * (f32)total_char_count);
            visible_char_count =
                visible_char_count > 0
                    ? (visible_char_count < total_char_count ? visible_char_count : total_char_count)
                    : 0;
            ShowChars(self, self->visible_char_count, visible_char_count);
            if (visible_char_count == self->total_char_count) {
                bool end = true;
                fn_71000303c0(&self->on_typing_finished, &end);
            }
        }
    }
    fn_71011cdfa8(reinterpret_cast<UnkGuiDisplayObject*>(self), dt);
}
