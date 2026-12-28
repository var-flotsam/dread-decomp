// From unit 2752 of tools/tu_map.py (0x71011e8df8-0x71011f0810, GUI::CLabel by reflection): the
// label's per-frame refresh of the viewports its groups' items show. Names and layouts are
// placeholders; the viewport is src/game/CMinimapManager.cpp's (a scene item at +0x18 whose flag
// at 0xfb, the viewport's +0x113, marks a pending update, and the view at +0x178 whose rectangle
// fn_71001c36c0 applies).
// Holds fn_71011ee5a8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/CEvent.h"
#include "base/math/CVector.h"
#include "engine/scene/UnkToggle.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkLabelTextObject.h"
#include "game/UnkMinimapView.h"
#include "game/UnkTU0.h"
#include "game/UnkTU135.h"
#include "game/UnkTU1722.h"
#include "game/UnkTU254.h"
#include "game/UnkTU257.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU287.h"
#include "types.h"

using base::math::CVector2D;

struct UnkStruct_710020a5a0;

// A viewport an entry shows (laid out as src/game/CMinimapManager.cpp's UnkMinimapViewport).
struct UnkLabelViewport {
    u8 unk_0x0[0x18];
    UnkToggle node;  // its flag_0xfb is set once the view is moved or resized
    u8 unk_0x128[0x50];
    UnkMinimapView* view;
};
static_assert(__builtin_offsetof(UnkLabelViewport, view) == 0x178, "UnkLabelViewport placeholder layout");

// What the GUI root finds for an entry's key: its rectangle and the object at +0x18 whose +0x8 the
// viewport is built from.
struct UnkLabelSource {
    u8 unk_0x0[0x8];
    CVector2D pos;
    CVector2D size;
    char* field_0x18;
};

// An item's entry (0x30 bytes): a value that is zero until the entry is resolved, the key it is
// looked up by and the viewport built for it, with the GUI frame (stage) it was last refreshed for.
struct UnkLabelEntry {
    s32 field_0x0;
    u8 unk_0x4[0x4];
    u8 key[0x1c];
    s32 frame;
    UnkLabelViewport* viewport;
};
static_assert(sizeof(UnkLabelEntry) == 0x30, "UnkLabelEntry placeholder layout");

struct UnkLabelItemSub {
    u8 unk_0x0[0x11b];
    bool field_0x11b;
    u8 unk_0x11c[0x14];
    void* field_0x130;
};

struct UnkLabelItem {
    u8 unk_0x0[0x10];
    s32* field_0x10;
    u8 unk_0x18[0x28];
    UnkLabelEntry* entries;  // +0x40
    u32 count;               // +0x48
    u8 unk_0x4c[0x1c];
    UnkLabelItemSub* field_0x68;
};

struct UnkLabelItemNode {
    UnkLabelItem* item;
    UnkLabelItemNode* next;
};
struct UnkLabelGroup {
    u8 unk_0x0[0x18];
    UnkLabelItemNode* items;
};
struct UnkLabelGroupNode {
    UnkLabelGroup* group;
    UnkLabelGroupNode* next;
};

struct UnkLabel_CLabel {
    u8 unk_0x0[0x13c];
    s32 field_0x13c;
    s32 field_0x140;  // 0x7fffffff when unset: field_0x13c is used instead
    u8 unk_0x144[0x18c];
    UnkLabelGroupNode* groups;  // +0x2d0
};
static_assert(__builtin_offsetof(UnkLabel_CLabel, groups) == 0x2d0, "UnkLabel_CLabel placeholder layout");

UnkLabelSource* CGUIManager_FindInEntryListByKey(UnkGuiRoot* root, const void* key);

// The label's depth: field_0x140, or field_0x13c while it is unset.
static inline s32 Depth(const UnkLabel_CLabel* self) {
    s32 depth = self->field_0x140;
    if (depth == 0x7fffffff)
        depth = self->field_0x13c;
    return depth;
}

static inline void SetViewPos(UnkLabelViewport* viewport, const CVector2D& pos) {
    UnkMinimapView* v = viewport->view;
    v->pos.x = pos.x;
    v->pos.y = pos.y;
    fn_71001c36c0(v, &v->pos, &v->size);
    viewport->node.flag_0xfb = true;
}
static inline void SetViewSize(UnkLabelViewport* viewport, const CVector2D& size) {
    UnkMinimapView* v = viewport->view;
    v->size.x = size.x;
    v->size.y = size.y;
    fn_71001c36c0(v, &v->pos, &v->size);
    viewport->node.flag_0xfb = true;
}

// Refreshes every entry of every item of the label's groups for the GUI frame (stage) the label is drawn on
// (nothing without one): an item flagged at +0x10 first updates its object at +0x68; an unresolved entry gets
// its viewport from the GUI root, placed, sized and scaled; then each viewport gets the label's sort key
// (the override field_0x140, else field_0x13c) less one. The frame is the label's derived state's (fn_71011cde14, with the
// label seen as the display object it is).
void fn_71011ee5a8(UnkLabel_CLabel* self) {
    UnkGuiObjectState* composition = fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self));
    if (composition->stage_key == 0x7fffffff)
        return;
    for (UnkLabelGroupNode* g = self->groups; g; g = g->next) {
        for (UnkLabelItemNode* n = g->group->items; n; n = n->next) {
            UnkLabelItem* item = n->item;
            if (item->field_0x10 && *item->field_0x10 != 0) {
                UnkLabelItemSub* sub = item->field_0x68;
                fn_71001c4418(sub->field_0x130, item->field_0x10);
                sub->field_0x11b = true;
            }
            for (u64 i = 0; i < item->count; ++i) {
                UnkLabelEntry* e = &item->entries[i];
                if (e->field_0x0 == 0) {
                    if (UnkLabelSource* source = CGUIManager_FindInEntryListByKey(g_unk_717271e8f8, e->key)) {
                        fn_71011baa38(g_unk_717271e8f8, source->field_0x18 + 8, &e->viewport,
                                      composition->stage_key);
                        if (e->viewport) {
                            SetViewPos(e->viewport, source->pos);
                            SetViewSize(e->viewport, source->size);
                            s32 frame = composition->stage_key;
                            UnkLabelVec2 scaled = fn_71011b8160(frame, fn_7100b82b18(source, frame));
                            UnkLabelVec2 scale = fn_71011b7f48(composition->stage_key, scaled);
                            // The scale is passed by value: a copy made after the viewport is read.
                            UnkLabelViewport* viewport = e->viewport;
                            UnkLabelVec2 arg = scale;
                            fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(&viewport->node),
                                          reinterpret_cast<const CVector2D*>(&arg));
                            fn_71001c3770(e->viewport->view, true);
                        }
                    }
                }
                if (e->viewport) {
                    fn_710020ac34(&e->viewport->node, false);
                    e->frame = composition->stage_key;
                    UnkLabelViewport* viewport = e->viewport;
                    s32 depth = Depth(self) - 1;
                    fn_710020ad90(&viewport->node, depth);
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------
// The label's text layout (fn_71011ed1e8): lays the shown text (+0x218) out into pages of lines
// (the groups and items fn_71011ee5a8 refreshes). Each line is a text object of the GUI root with
// its own text (the characters with their spacing commands) and the glyphs of the tags it shows;
// a line ends at a line break ('\n', or '|' when +0x2fc is set) or where the text no longer fits
// the width (the label's +0x2a8, or its derived width when +0x185 is clear and that is smaller),
// the text then going back to the last space. The text's own syntax: "{cN}" sets the colour
// digit the page's following lines start with, a byte 1-9 is a control character passed on with the next character,
// and "@...]" (with +0x2fc set) is a tag: "@N<hex>]" a glyph of font N by code, "@name:scale]" a sprite looked up by
// name (with EmbeddedSpritesSuffix appended first, then as written). Names and layouts are placeholders.

#include <new>

#include "base/Char32.h"
#include "base/UnkSList.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkLabelTextNode.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

// A text of 32-bit characters (game/UnkGuiLabel.h's UnkGuiText): the characters at +0x8, null when
// empty, and their count at +0x10.
struct UnkWideStr_0x20;
struct UnkLayoutText {
    u8 unk_0x0[0x8];
    const char32_t* chars;
    u32 count;
    u8 unk_0x14[0xc];

    explicit UnkLayoutText(const char32_t* text) { fn_7100066a50(this, text); }
    ~UnkLayoutText() { fn_7100066e44(this); }
};
static_assert(sizeof(UnkLayoutText) == 0x20, "UnkLayoutText placeholder layout");

// A spacing command appended to a text: kind 9 inserts `count` units of space.
struct UnkTextCommand {
    u32 kind;
    u32 count;
    u32 field_0x8;
};

// The text functions: assignment from a text and from characters, appending a character and a
// command, a substring (from `start`, `count` characters, -1 for the rest) and the conversion to a
// string.
UnkLayoutText fn_7100067484(const UnkLayoutText* self, u32 start, u32 count);
CRntString fn_710006c080(const char32_t* text);

// A string id built from a string out of line (fn_7100000850), released as CStrId.
struct UnkLabelStrId {
    union {
        CStrId id;
    };

    UnkLabelStrId() {}
    void Build(const CRntString& str) { CStrId_ConstructFromRntString(&id, str, true); }
    ~UnkLabelStrId() { id.~CStrId(); }
};

// A glyph id: built out of line from a string (fn_71000003d4), copied and assigned as CStrId is,
// released in two steps (the original reloads the id and its count after the decrement).
struct UnkGlyphId {
    union {
        CStrId id;
    };

    UnkGlyphId(const char* str, bool flag) { new (&id) CStrId(str, flag); }
    UnkGlyphId(const UnkGlyphId& other) { new (&id) CStrId(other.id); }
    ~UnkGlyphId() {
        if (StringPool* pool = g_string_pool) {
            if (id.data && id.data != &pool->empty) {
                --id.data->ref_count;
                if (id.data->ref_count == 0) {
                    StringPool_Release(pool, id.data);
                    pool = g_string_pool;
                }
            }
            id.data = &pool->empty;
        }
    }
};

// A glyph a line shows (0x30 bytes; CLabel.cpp's UnkLabelEntry): a font glyph (kind 1, by font and
// code) or a sprite (kind 0, by id), 0x7fffffff while it is none, with where it is drawn and the
// object made for it in a frame.
struct UnkLabelGlyph {
    u32 kind;
    UnkGlyphId id;
    u8 font;
    u16 code;
    f32 x;
    f32 y;
    u32 field_0x1c;
    f32 scale;
    s32 frame;
    void* object;

    UnkLabelGlyph(f32 x, f32 y)
        : kind(0x7fffffff), id("", true), font(0), code(0), x(x), y(y), field_0x1c(0), scale(1.0f),
          frame(0x7fffffff), object(nullptr) {}
    UnkLabelGlyph(const UnkLabelGlyph& other) = default;
    ~UnkLabelGlyph() {
        if (object && frame != 0x7fffffff) {
            fn_71011bab80(g_unk_717271e8f8, object, frame);
            object = nullptr;
        }
    }
};
static_assert(sizeof(UnkLabelGlyph) == 0x30, "UnkLabelGlyph placeholder layout");

// UnkGlyphVector, fn_71011f05d4 and fn_71011ee3b4 are in game/GUI/CLabel.h.

// A line of text (0x70 bytes; CLabel.cpp's UnkLabelItem).
struct UnkLabelLine {
    s32 frame;
    UnkLayoutText text;
    f32 x;           // the pen, from the line's start
    f32 field_0x2c;  // where the line starts
    f32 y;
    u32 field_0x34;
    u32 field_0x38;
    u8 unk_0x3c[0x4];
    UnkGlyphVector glyphs;
    UnkLabelTextObject* object;
};
static_assert(sizeof(UnkLabelLine) == 0x70, "UnkLabelLine placeholder layout");

struct UnkLabelPagesTag;
struct UnkLabelLinesTag;

// A page (0x38 bytes; CLabel.cpp's UnkLabelGroup): its size and its lines.
extern char g_unk_7101cb65c8[];  // the line list's vtable
struct UnkLabelPage {
    f32 width;
    f32 height;
    base::UnkSList<UnkLabelLinesTag> lines;
};
static_assert(sizeof(UnkLabelPage) == 0x38, "UnkLabelPage placeholder layout");

// The label as its layout sees it (UnkLabel_CLabel above, src/game/GUI/CLabel/fn_71011ebdb4.cpp's constructor).
struct UnkLabelLayout {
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
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8(s32 frame);  // runs after a layout when +0x185 is set

    u8 unk_0x8[0x17d];
    bool field_0x185;  // the label keeps its own width (+0x2a8) rather than its derived one
    u8 unk_0x186[0x92];
    UnkLayoutText localized_text;  // +0x218: the text shown
    u8 unk_0x238[0x20];
    bool dirty;  // +0x258
    u8 unk_0x259[0x7];
    CStrId font_id;                    // +0x260
    CRntString EmbeddedSpritesSuffix;  // +0x268: appended to the names of embedded sprites; the font's when empty
    void* font;                        // +0x298
    u8 unk_0x2a0[0x8];
    f32 max_width;                     // +0x2a8
    u32 MaxLinesPerPage;               // +0x2ac: the most text lines a page takes
    s32 LineHeightOverride;            // +0x2b0: the line height (the font's height of a space when negative)
    u8 unk_0x2b4[0xc];
    base::UnkSList<UnkLabelPagesTag> pages;  // +0x2c0
    u32 field_0x2f0;
    u8 unk_0x2f4[0x8];
    bool tags;                 // +0x2fc: '@' tags and '|' line breaks are read
    u8 unk_0x2fd[0xb];
    s32 MinCharWidth;          // +0x308: the least room a character takes, when positive
    u32 field_0x30c;           // cleared with +0x310 by one 8-byte store at the layout's start
    u32 field_0x310;
};
static_assert(__builtin_offsetof(UnkLabelLayout, localized_text) == 0x218, "UnkLabelLayout placeholder layout");
static_assert(__builtin_offsetof(UnkLabelLayout, pages) == 0x2c0, "UnkLabelLayout placeholder layout");
static_assert(__builtin_offsetof(UnkLabelLayout, MinCharWidth) == 0x308, "UnkLabelLayout placeholder layout");
static_assert(__builtin_offsetof(UnkLabelLayout, field_0x310) == 0x310, "UnkLabelLayout placeholder layout");

// The font the root has for an id, and its name.
CRntString fn_71011b8790(UnkGuiRoot* root, const CStrId* id);
// A character's advance and height in a font.
u32 fn_7100147960(void* font, u32 c);
// Scales a size into the frame's units.
// A font glyph's metrics (the advance at +0x8); false when the font has no such glyph.
struct UnkGlyphMetrics {
    u8 unk_0x0[0x8];
    f32 advance;
    u8 unk_0xc[0x14];
};
bool fn_71011b89dc(UnkGuiRoot* root, u8 font, const CStrId* font_id, u32 code, UnkGlyphMetrics* out);

// The language singleton (src/game/UnkLanguage.cpp) and its current language.
struct UnkLanguage;
static inline UnkLanguage* LabelLanguage() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

// Appends `count` units of space (the command's other fields as the default command, {32, 32, 0}).
static inline void AppendSpace(UnkLayoutText* text, u32 count) {
    UnkTextCommand command = {9, count & 0xff, 0};
    fn_71000673e8(text, &command);
}

// Appends a glyph to a line (the array grown by its step first).
static inline void AddGlyph(UnkGlyphVector* glyphs, const UnkLabelGlyph& glyph) {
    u32 n = glyphs->count;
    u32 capacity = glyphs->capacity;
    if (capacity <= n && glyphs->step != 0)
        capacity = glyphs->GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_71011f05d4(glyphs, capacity);
    new (&glyphs->data[glyphs->count]) UnkLabelGlyph(glyph);
    ++glyphs->count;
}

// NON_MATCHING(major): fails tools/equiv_test.py --any-kind (2026-12-04). Was minor: written from the original's control flow; the registers, the stack slots and
// the block order differ throughout, and one call site of fn_710119c9f4 replaces the original's two
// (the same calls in the same order). As in the original, a font glyph tag without hex digits leaves
// its code uninitialised.
void fn_71011ed1e8(UnkLabelLayout* self, bool only_if_enabled) {
    UnkGuiRoot** root = &g_unk_717271e8f8;
    UnkGuiDisplayObject* display = reinterpret_cast<UnkGuiDisplayObject*>(self);
    fn_71011ec314(self);
    UnkGuiObjectState* state = fn_71011cde14(display);
    if (only_if_enabled && !(state->field_0x3c && state->field_0x3e)) {
        self->dirty = false;
        return;
    }
    void* font = self->font;
    if (!font) {
        if (fn_71011cde14(display)->stage_key != 0x7fffffff && self->font_id.data != &g_string_pool->empty) {
            font = CGUIManager_GetOrLoadCachedByPath(*root, &self->font_id);
            self->font = font;
        } else {
            font = self->font;
        }
        if (!font) {
            self->dirty = false;
            return;
        }
    }
    if (!self->localized_text.chars || self->localized_text.chars[0] == 0) {
        self->dirty = false;
        return;
    }
    self->field_0x30c = 0;
    self->field_0x310 = 0xffffffff;
    if (state->stage_key == 0x7fffffff)
        return;

    f32 limit = self->max_width;
    if (!self->field_0x185) {
        f32 width = fn_71011cde14(display)->field_0x14.x;
        if (width < limit && width > 0.0f)
            limit = width;
    }
    self->field_0x2f0 = 0;
    CRntString name(self->EmbeddedSpritesSuffix);
    if (!name.data || name.data[0] == 0) {
        CRntString found = fn_71011b8790(*root, &self->font_id);
        CRntString_Assign(&name, &found);
    }
    CVector2D unit = {1.0f, 1.0f};
    UnkLabelVec2 scale = fn_71011b7e7c(*root, state->stage_key, &unit);
    f32 line_height = self->LineHeightOverride < 0 ? (f32)fn_71001479dc(font, ' ') : (f32)self->LineHeightOverride;
    CVector2D line_size = {0.0f, line_height};
    UnkLabelVec2 advance = fn_71011b7e7c(*root, state->stage_key, &line_size);

    f32 y = 0.0f;
    f32 line_start = 0.0f;
    UnkLabelPage* page = nullptr;
    u32 i = 0;
    bool new_page = true;
    u32 color = '0';
    for (;;) {
        if (i >= (self->localized_text.chars ? self->localized_text.count : 0))
            break;
        if (new_page || page->lines.count >= self->MaxLinesPerPage) {
            page = static_cast<UnkLabelPage*>(AllocateObject(sizeof(UnkLabelPage), 0xc));
            page->lines.count = 0;
            page->lines.head = nullptr;
            page->lines.tail = nullptr;
            page->width = 0.0f;
            page->height = 0.0f;
            page->lines.field_0x0 = reinterpret_cast<u64>(g_unk_7101cb65c8 + 0x10);
            page->lines.allocator = GetDefaultAllocator();
            page->lines.flags = 0x13;
            self->pages.PushBack(reinterpret_cast<u64>(page));
            y = 0.0f;
            line_start = 0.0f;
        }

        // The line: its text object takes the label's font, and the page's first line the colour '0'.
        auto* line = static_cast<UnkLabelLine*>(AllocateObject(sizeof(UnkLabelLine), 0xc));
        s32 frame = state->stage_key;
        line->frame = frame;
        fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(&line->text), "");
        line->x = 0.0f;
        line->field_0x2c = 0.0f;
        line->glyphs.count = 0;
        line->glyphs.capacity = 0;
        line->glyphs.data = nullptr;
        line->y = 0.0f;
        line->field_0x34 = 0;
        line->field_0x38 = 0;
        line->glyphs.step = 10;
        line->glyphs.grow_on_access = true;
        line->glyphs.flags = 0xc;
        line->glyphs.allocator = GetDefaultAllocator();
        fn_71011f05d4(&line->glyphs, 10);
        line->object = nullptr;
        fn_71011bab10(*root, &line->object, frame);
        line->field_0x2c = line_start;
        line->y = y;
        UnkLabelTextObject* object = line->object;
        object->font = font;
        fn_71001c3ec0(object->node, static_cast<char*>(font) + 0x18);
        object->field_0x11b = true;
        page->lines.PushBack(reinterpret_cast<u64>(line));
        if (page->lines.count == 1)
            color = '0';
        line->object->node->color = color;

        UnkLayoutText tag_name(U"");
        UnkLayoutText tag_unused(U"");
        UnkLayoutText tag_value(U"");
        UnkLayoutText saved_text(U"");
        UnkGlyphVector saved_glyphs(0xc);
        fn_71011f05d4(&saved_glyphs, 10);
        f32 saved_x = 0.0f;
        f32 pen = line_start;
        bool in_tag = false;
        bool after_colon = false;
        u32 control = 0;
        s32 last_break = -1;
        for (;;) {
            const char32_t* chars = self->localized_text.chars;
            if (i >= (chars ? self->localized_text.count : 0)) {
                new_page = false;
                break;
            }
            const char32_t* p = chars ? chars : U"";
            u32 c = p[i];
            if (c == '{') {
                u32 n = chars ? self->localized_text.count : 0;
                if (i + 4 <= n && p[i + 3] == '}') {
                    u32 c1 = p[i + 1];
                    if ((c1 | 0x20) == 'c') {
                        u32 c2 = p[i + 2];
                        if (c2 - '0' < 10) {
                            CVector2D width = {0.0f, 0.0f};
                            width.x += (f32)fn_7100147960(self->font, '{');
                            width.x += (f32)fn_7100147960(self->font, c1);
                            width.x += (f32)fn_7100147960(self->font, c2);
                            width.x += (f32)fn_7100147960(self->font, '}');
                            UnkLabelVec2 scaled = fn_71011b7e7c(*root, state->stage_key, &width);
                            color = c2;
                            line->x = line->x - scaled.x;
                        }
                    }
                }
            }

            bool glyph = false;
            if (in_tag) {
                switch (c) {
                case ':':
                    after_colon = true;
                    ++i;
                    continue;
                case '[':
                    ++i;
                    continue;
                case '@':
                    glyph = true;
                    break;
                case ']':
                    break;
                default:
                    if (c == '|') {
                        ++i;
                        new_page = true;
                        goto end_line;
                    }
                    if (after_colon)
                        fn_7100067430(&tag_value, c);
                    else
                        fn_7100067430(&tag_name, c);
                    ++i;
                    continue;
                }
            } else {
                bool special = control == 0 && self->tags;
                if (c == '|' && special) {
                    ++i;
                    new_page = false;
                    goto end_line;
                }
                if (c == '@' && special) {
                    control = 0;
                    in_tag = true;
                    ++i;
                    continue;
                }
                if (control == 0 && c == '\n') {
                    ++i;
                    new_page = false;
                    goto end_line;
                }
                if (control == 0 && c - 1 < 9) {
                    in_tag = false;
                    control = c;
                    ++i;
                    continue;
                }
                glyph = true;
            }

            if (glyph) {
                // A character: its advance (MinCharWidth when larger) scaled into the frame.
                f32 char_advance = (f32)fn_7100147960(font, c);
                CVector2D size = {char_advance, (f32)fn_71001479dc(font, c)};
                if (control == 0 && self->MinCharWidth >= 1) {
                    s32 a = (s32)char_advance;
                    size.x = (f32)(self->MinCharWidth > a ? self->MinCharWidth : a);
                }
                UnkLabelVec2 scaled = fn_71011b7e7c(*root, state->stage_key, &size);
                f32 x = line->x + scaled.x;
                if (x > limit && ((line->text.chars && line->text.chars[0] != 0) || line->glyphs.count != 0)) {
                    // It doesn't fit: back to the last space (unless the language breaks anywhere), else
                    // the character starts the next line (with its control character).
                    s32 language = fn_710119c9f4(LabelLanguage());
                    if (last_break >= 0 && !((u32)(language - 10) < 4)) {
                        line->x = saved_x;
                        fn_7100066d4c(&line->text, &saved_text);
                        fn_71011ee3b4(&line->glyphs, &saved_glyphs);
                        i = (u32)last_break + 1;
                        last_break = -1;
                    } else {
                        if (i != 0) {
                            u32 j = i - 1;
                            if (j == 0) {
                                i = 0;
                            } else {
                                const char32_t* q = self->localized_text.chars ? self->localized_text.chars : U"";
                                i = q[j] - 1 < 9 ? i - 2 : j;
                            }
                        }
                        ++i;
                    }
                    in_tag = false;
                    new_page = false;
                    goto end_line;
                }
                s32 pad_before = 0;
                s32 pad_after = 0;
                if (self->MinCharWidth >= 1) {
                    f32 d = (f32)self->MinCharWidth - char_advance;
                    s32 pad = (s32)(d + (d > 0.0f ? 0.5f : -0.5f));
                    if (pad >= 1) {
                        pad_before = (s32)((f32)pad * 0.5f);
                        pad_after = pad - pad_before;
                    }
                }
                if (c == ' ') {
                    fn_7100066d4c(&saved_text, &line->text);
                    saved_x = line->x;
                    fn_71011ee3b4(&saved_glyphs, &line->glyphs);
                    last_break = (s32)i;
                }
                if (pad_before >= 1)
                    AppendSpace(&line->text, (u32)pad_before);
                if (control != 0)
                    fn_7100067430(&line->text, control);
                fn_7100067430(&line->text, c);
                // The space after takes the count of the space before, as in the original.
                if (pad_after >= 1)
                    AppendSpace(&line->text, (u32)pad_before);
                line->x = x;
                pen += scaled.x;
                control = 0;
                in_tag = false;
                ++i;
                continue;
            }

            // ']': the end of a tag.
            {
                bool done = false;
                s32 next_break = last_break;
                f32 next_pen = pen;
                if (tag_name.chars && tag_name.chars[0] != 0) {
                    UnkLabelGlyph g(pen, y);
                    u32 width = 0;
                    bool place = true;
                    if (tag_name.chars[0] - '0' < 10) {
                        // A font glyph: the font's digit and the code in hex.
                        g.kind = 1;
                        g.font = (u8)tag_name.chars[0] - '0';
                        g.scale = -1.0f;
                        u32 code;
                        {
                            UnkLayoutText hex = fn_7100067484(&tag_name, 1, (u32)-1);
                            char32_scan_hex(hex.chars ? hex.chars : U"", &code);
                        }
                        UnkGlyphMetrics metrics = {};
                        g.code = (u16)code;
                        if (fn_71011b89dc(*root, g.font, &self->font_id, code, &metrics))
                            width = (u32)(s32)(metrics.advance + 0.5f);
                    } else {
                        // A sprite: by its name with the embedded sprites' suffix appended, else by its name.
                        g.kind = 0;
                        {
                            CRntString str = fn_710006c080(tag_name.chars);
                            UnkLabelStrId id;
                            id.Build(str);
                            g.id.id = static_cast<CStrId&&>(id.id);
                        }
                        g.scale = -1.0f;
                        if (tag_value.chars && tag_value.chars[0] != 0)
                            char32_scan_f32(tag_value.chars, &g.scale);
                        UnkLabelSource* sprite = nullptr;
                        if (name.data && name.data[0] != 0) {
                            UnkLabelStrId full;
                            {
                                CRntString a = fn_710006c080(tag_name.chars);
                                CRntString b = CRntString_Concat(&a, &name);
                                full.Build(b);
                            }
                            sprite = CGUIManager_FindInEntryListByKey(*root, &full.id);
                            if (sprite)
                                g.id.id = full.id;
                        }
                        if (!sprite)
                            sprite = CGUIManager_FindInEntryListByKey(*root, &g.id.id);
                        if (sprite) {
                            UnkLabelVec2 sprite_size = fn_7100b82b18(sprite, state->stage_key);
                            UnkLabelVec2 scaled = fn_71011b800c(*root, state->stage_key, &sprite_size);
                            s32 w = (s32)scaled.x;
                            width = (u32)(w < 0xff ? w : 0xff);
                        } else {
                            g.kind = 0x7fffffff;
                            place = false;
                        }
                    }
                    if (place) {
                        u32 count = width & 0xff;
                        f32 x = line->x + scale.x * (f32)(s32)count;
                        if (x >= limit && ((line->text.chars && line->text.chars[0] != 0) || line->glyphs.count != 0)) {
                            if (last_break >= 0) {
                                line->x = saved_x;
                                fn_7100066d4c(&line->text, &saved_text);
                                fn_71011ee3b4(&line->glyphs, &saved_glyphs);
                                i = (u32)last_break;
                                next_break = -1;
                            } else if (i != 0) {
                                // Back to before the tag's '@'.
                                const char32_t* q = self->localized_text.chars ? self->localized_text.chars : U"";
                                do {
                                    u32 c2 = q[i];
                                    --i;
                                    if (c2 == '@')
                                        break;
                                } while (i != 0);
                            }
                            done = true;
                        } else {
                            AddGlyph(&line->glyphs, g);
                            AppendSpace(&line->text, count);
                            line->x = x;
                            next_pen = x;
                        }
                    }
                }
                fn_7100066af0(&tag_unused, U"");
                fn_7100066af0(&tag_value, U"");
                fn_7100066af0(&tag_name, U"");
                in_tag = false;
                after_colon = false;
                pen = next_pen;
                last_break = next_break;
                ++i;
                if (done) {
                    new_page = false;
                    break;
                }
            }
        }
    end_line:
        y += advance.y;
        f32 advance_x = advance.x;
        page->width = page->width > line->x ? page->width : line->x;
        page->width = advance_x + page->width;
        page->height = advance.y + page->height;
        saved_glyphs.Free();
        line_start += advance_x;
    }
    fn_71011ee5a8(reinterpret_cast<UnkLabel_CLabel*>(self));
    if (self->field_0x185)
        self->vf_0xa8(state->stage_key);
    self->dirty = false;
}
