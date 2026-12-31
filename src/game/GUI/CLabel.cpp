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
#include "game/UnkFrameOwner.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkLabelTextObject.h"
#include "game/UnkLayoutText.h"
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

// A glyph a line shows (0x30 bytes; CLabel.cpp's UnkLabelEntry): a font glyph (kind 1, by font and
// code) or a sprite (kind 0, by id), 0x7fffffff while it is none, with where it is drawn and the
// object made for it in a frame.
struct UnkLabelGlyph {
    u32 kind;
    CStrId id;
    u8 font;
    u16 code;
    UnkLabelVec2 pos;
    u32 field_0x1c;
    f32 scale;
    s32 frame;
    void* object;

    UnkLabelGlyph()
        : kind(0x7fffffff), id("", true), font(0), code(0), pos(0.0f, 0.0f), field_0x1c(0), scale(1.0f),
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
    f32 x;             // the pen, from the line's start
    UnkLabelVec2 pos;  // where the line starts
    u32 field_0x34;
    u32 field_0x38;
    u8 unk_0x3c[0x4];
    UnkGlyphVector glyphs;
    UnkLabelTextObject* object;

    explicit UnkLabelLine(s32 frame)
        : frame(frame), text(""), x(0.0f), pos(0.0f, 0.0f), field_0x34(0), field_0x38(0), glyphs(0xc) {
        fn_71011f05d4(&glyphs, 10);
        object = nullptr;
        fn_71011bab10(g_unk_717271e8f8, &object, frame);
    }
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
    if (g_unk_7101d47358)
        return g_unk_7101d47358;
    UnkLanguage* language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
    fn_710119c020(language);
    g_unk_7101d47358 = language;
    return language;
}

static inline UnkGuiObjectState* State(UnkLabelLayout* self) {
    return fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self));
}

// The label's font, looked up once while the label has a frame and a font id.
static inline void* Font(UnkLabelLayout* self) {
    if (!self->font && State(self)->stage_key != 0x7fffffff && self->font_id.data != &g_string_pool->empty)
        self->font = CGUIManager_GetOrLoadCachedByPath(g_unk_717271e8f8, &self->font_id);
    return self->font;
}

// A text's length, its characters (never null) and whether it holds any.
static inline u32 Length(const UnkLayoutText* text) { return text->chars ? text->count : 0; }
static inline const char32_t* Chars(const UnkLayoutText* text) { return text->chars ? text->chars : U""; }
static inline bool IsEmpty(const UnkLayoutText* text) { return !text->chars || text->chars[0] == 0; }
static inline bool IsEmpty(const CRntString* text) { return !text->data || text->data[0] == 0; }

// Where the character before a tag's '@' is, going back from `i` (0 when there is none).
static inline u32 BeforeTag(const UnkLayoutText* text, u32 i) {
    if (i != 0) {
        const char32_t* chars = Chars(text);
        do {
            u32 c = chars[i];
            --i;
            if (c == '@')
                return i;
        } while (i != 0);
    }
    return i;
}

// Appends `count` units of space (the command's other fields as the default command, {32, 32, 0}).
static inline void AppendSpace(UnkLayoutText* text, u32 count) {
    UnkTextCommand command = {' ', ' ', 0};
    command.count = count & 0xff;
    command.kind = 9;
    fn_71000673e8(text, &command);
}

// Appends a glyph to a line (the array grown by its step first).
static inline void AddGlyph(UnkGlyphVector* glyphs, const UnkLabelGlyph& glyph) {
    u32 n = glyphs->count;
    u32 capacity = glyphs->capacity;
    if (capacity <= n && glyphs->step != 0)
        capacity = glyphs->GrownCapacity(n);
    if ((s32)n < (s32)capacity) {
        fn_71011f05d4(glyphs, capacity);
    } else {
        for (;;) {
        }
    }
    new (&glyphs->data[glyphs->count]) UnkLabelGlyph(glyph);
    ++glyphs->count;
}

// NON_MATCHING(major): the same instructions in the same order but for one pair of moves where the character
// loop starts (in_tag and after_colon cleared the other way round); the stack slots of `font` and `color`
// are swapped. As in the original, a font glyph tag without hex digits leaves its code uninitialised.
void fn_71011ed1e8(UnkLabelLayout* self, bool only_if_enabled) {
    fn_71011ec314(self);
    UnkGuiObjectState* state = State(self);
    if (only_if_enabled && !(state->field_0x3c && state->field_0x3e)) {
        self->dirty = false;
        return;
    }
    void* font = Font(self);
    if (!font || IsEmpty(&self->localized_text)) {
        self->dirty = false;
        return;
    }
    self->field_0x30c = 0;
    self->field_0x310 = 0xffffffff;
    if (state->stage_key == 0x7fffffff)
        return;

    f32 limit = self->max_width;
    if (!self->field_0x185) {
        f32 width = State(self)->field_0x14.x;
        if (width > 0.0f && width < limit)
            limit = width;
    }
    self->field_0x2f0 = 0;
    CRntString name(self->EmbeddedSpritesSuffix);
    if (IsEmpty(&name)) {
        CRntString found = fn_71011b8790(g_unk_717271e8f8, &self->font_id);
        CRntString_Assign(&name, &found);
    }
    UnkLabelVec2 scale = fn_71011b7e7c(g_unk_717271e8f8, state->stage_key,
                                       &static_cast<const CVector2D&>(CVector2D{1.0f, 1.0f}));
    f32 line_height = self->LineHeightOverride >= 0 ? (f32)self->LineHeightOverride : (f32)fn_71001479dc(font, ' ');
    UnkLabelVec2 advance = fn_71011b7e7c(g_unk_717271e8f8, state->stage_key,
                                       &static_cast<const CVector2D&>(CVector2D{0.0f, line_height}));

    UnkLabelVec2 pos(0.0f, 0.0f);
    u32 i = 0;
    UnkLabelPage* page = nullptr;
    bool new_page = true;
    u32 color = '0';
    while (i < Length(&self->localized_text)) {
        if (new_page || page->lines.count >= self->MaxLinesPerPage) {
            page = new (AllocateObject(sizeof(UnkLabelPage), 0xc)) UnkLabelPage;
            page->width = 0.0f;
            page->height = 0.0f;
            page->lines.field_0x0 = reinterpret_cast<u64>(g_unk_7101cb65c8 + 0x10);
            page->lines.count = 0;
            page->lines.head = nullptr;
            page->lines.tail = nullptr;
            page->lines.allocator = GetDefaultAllocator();
            page->lines.flags = 0x13;
            self->pages.PushBack(reinterpret_cast<u64>(page));
            pos.x = 0.0f;
            pos.y = 0.0f;
        }

        // The line: its text object takes the label's font, and the page's first line the colour '0'.
        UnkLabelLine* line = new (AllocateObject(sizeof(UnkLabelLine), 0xc)) UnkLabelLine(state->stage_key);
        line->pos.x = pos.x;
        line->pos.y = pos.y;
        UnkLabelTextObject* object = line->object;
        object->font = font;
        fn_71001c3ec0(object->node, &static_cast<UnkFrameOwner*>(font)->source);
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
        s32 done = 0;
        bool after_colon = false;
        f32 saved_x = 0.0f;
        u32 control = 0;
        s32 last_break = -1;
        f32 pen = pos.x;
        bool end_page = false;
        bool in_tag = false;
        for (; done == 0 && i < Length(&self->localized_text); ++i) {
            u32 c = Chars(&self->localized_text)[i];
            if (c == '{' && i + 4 <= Length(&self->localized_text) && Chars(&self->localized_text)[i + 3] == '}') {
                u32 c1 = Chars(&self->localized_text)[i + 1];
                if ((c1 | 0x20) == 'c') {
                    u32 c2 = Chars(&self->localized_text)[i + 2];
                    if (c2 - '0' < 10) {
                        CVector2D width = {0.0f, 0.0f};
                        width.x += (f32)fn_7100147960(self->font, '{');
                        width.x += (f32)fn_7100147960(self->font, c1);
                        width.x += (f32)fn_7100147960(self->font, c2);
                        width.x += (f32)fn_7100147960(self->font, '}');
                        UnkLabelVec2 scaled = fn_71011b7e7c(g_unk_717271e8f8, state->stage_key, &width);
                        color = c2;
                        line->x -= scaled.x;
                    }
                }
            }

            if (in_tag) {
                if (c == '|') {
                    end_page = true;
                    done = 1;
                    continue;
                }
                if (c == '[')
                    continue;
                if (c == ':') {
                    after_colon = true;
                    continue;
                }
                if (c == ']') {
                    // The end of a tag.
                    if (!IsEmpty(&tag_name)) {
                        UnkLabelGlyph g;
                        g.pos.x = pen;
                        g.pos.y = pos.y;
                        u8 width = 0;
                        if (tag_name.chars[0] - '0' < 10) {
                            // A font glyph: the font's digit and the code in hex.
                            g.kind = 1;
                            g.font = (u8)tag_name.chars[0] - '0';
                            g.scale = -1.0f;
                            u32 code;
                            {
                                UnkLayoutText hex = fn_7100067484(&tag_name, 1, (u32)-1);
                                char32_scan_hex(Chars(&hex), &code);
                            }
                            g.code = (u16)code;
                            UnkGlyphMetrics metrics = {};
                            if (fn_71011b89dc(g_unk_717271e8f8, g.font, &self->font_id, code, &metrics))
                                width = (u8)(s32)(metrics.advance + 0.5f);
                        } else {
                            // A sprite: by its name with the embedded sprites' suffix appended, else by its name.
                            g.kind = 0;
                            g.id.ReleaseAndTake(CStrId(fn_710006c080(tag_name.chars), true));
                            g.scale = -1.0f;
                            if (!IsEmpty(&tag_value))
                                char32_scan_f32(tag_value.chars, &g.scale);
                            UnkLabelSource* sprite = nullptr;
                            if (!IsEmpty(&name)) {
                                CStrId full(
                                    CRntString_Concat(&static_cast<const CRntString&>(fn_710006c080(tag_name.chars)), &name), true);
                                sprite = CGUIManager_FindInEntryListByKey(g_unk_717271e8f8, &full);
                                if (sprite)
                                    g.id = full;
                            }
                            if (!sprite)
                                sprite = CGUIManager_FindInEntryListByKey(g_unk_717271e8f8, &g.id);
                            if (sprite) {
                                UnkLabelVec2 sprite_size = fn_7100b82b18(sprite, state->stage_key);
                                UnkLabelVec2 scaled = fn_71011b800c(g_unk_717271e8f8, state->stage_key, &sprite_size);
                                s32 w = (s32)scaled.x;
                                width = (u8)(w < 0xff ? w : 0xff);
                            } else {
                                g.kind = 0x7fffffff;
                            }
                        }
                        if (g.kind != 0x7fffffff) {
                            f32 x = line->x + (f32)(s32)width * scale.x;
                            if (x >= limit && (!IsEmpty(&line->text) || line->glyphs.count != 0)) {
                                if (last_break >= 0) {
                                    line->x = saved_x;
                                    fn_7100066d4c(&line->text, &saved_text);
                                    fn_71011ee3b4(&line->glyphs, &saved_glyphs);
                                    i = (u32)last_break;
                                    last_break = -1;
                                } else {
                                    i = BeforeTag(&self->localized_text, i);
                                }
                                done = 1;
                            } else {
                                AddGlyph(&line->glyphs, g);
                                AppendSpace(&line->text, width);
                                line->x = x;
                                pen = x;
                            }
                        }
                    }
                    fn_7100066af0(&tag_unused, U"");
                    fn_7100066af0(&tag_value, U"");
                    fn_7100066af0(&tag_name, U"");
                    in_tag = false;
                    after_colon = false;
                    continue;
                }
                if (c != '@') {
                    if (after_colon) {
                        fn_7100067430(&tag_value, c);
                        continue;
                    }
                    fn_7100067430(&tag_name, c);
                    continue;
                }
            } else {
                bool special = self->tags && control == 0;
                if (special && c == '|') {
                    done = 1;
                    continue;
                }
                if (special && c == '@') {
                    in_tag = true;
                    control = 0;
                    continue;
                }
                if (control == 0 && c == '\n') {
                    done = 1;
                    continue;
                }
                if (control == 0 && c - 1 < 9) {
                    control = c;
                    continue;
                }
            }

            // A character: its advance (MinCharWidth when larger) scaled into the frame.
            f32 char_advance = (f32)fn_7100147960(font, c);
            f32 char_height = (f32)fn_71001479dc(font, c);
            CVector2D size = {char_advance, char_height};
            if (control == 0 && self->MinCharWidth >= 1) {
                s32 a = (s32)char_advance;
                size.x = (f32)(self->MinCharWidth > a ? self->MinCharWidth : a);
            }
            UnkLabelVec2 scaled = fn_71011b7e7c(g_unk_717271e8f8, state->stage_key, &size);
            f32 x = line->x + scaled.x;
            if (x > limit && (!IsEmpty(&line->text) || line->glyphs.count != 0)) {
                // It doesn't fit: back to the last space (unless the language breaks anywhere), else
                // the character starts the next line (with its control character).
                s32 language = fn_710119c9f4(LabelLanguage());
                if (last_break >= 0 && !((u32)(language - 10) < 4)) {
                    line->x = saved_x;
                    fn_7100066d4c(&line->text, &saved_text);
                    fn_71011ee3b4(&line->glyphs, &saved_glyphs);
                    i = (u32)last_break;
                    last_break = -1;
                } else {
                    u32 last = i - 1;
                    if (i != 0) {
                        if (last == 0)
                            i = 0;
                        else
                            i = Chars(&self->localized_text)[last] - 1 < 9 ? i - 2 : last;
                    }
                }
                done = 1;
            } else {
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
            }
            in_tag = false;
        }
        new_page = end_page;
        pos.x += advance.x;
        pos.y += advance.y;
        page->width = page->width > line->x ? page->width : line->x;
        page->width = advance.x + page->width;
        page->height += advance.y;
        saved_glyphs.Free();
    }
    fn_71011ee5a8(reinterpret_cast<UnkLabel_CLabel*>(self));
    if (self->field_0x185)
        self->vf_0xa8(state->stage_key);
    self->dirty = false;
}
