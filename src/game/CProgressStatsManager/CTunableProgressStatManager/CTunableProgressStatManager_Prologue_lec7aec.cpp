// CTunableProgressStatManager's unit (tools/tu_map.py unit 2571): the constructor of the prologue screen (a 0x60-byte
// singleton, src/game/UnkUnit2595/UnkUnit2595_b49.cpp). It makes the black quad behind the text, the label the pages
// are shown in and the arrow that asks for the next one, then lists the twelve pages: the sound of each, how long it
// stays and its caption.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "engine/scene/UnkToggle.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkQuadNode_ovb0259.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU223.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU287.h"
#include "game/UnkTU441.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::FilePathStrIdBase;
using base::global::StrIdBase;
using base::math::CVector2D;

// A page's caption: a string id that moves by taking the other's string, leaving it empty.
struct UnkCaption_lec7aec : StrIdBase {
    UnkCaption_lec7aec() : StrIdBase(BuiltOutOfLine()) {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    UnkCaption_lec7aec(const UnkCaption_lec7aec& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkCaption_lec7aec(UnkCaption_lec7aec&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkCaption_lec7aec() { reinterpret_cast<CStrId*>(this)->Reset(); }

    UnkCaption_lec7aec& operator=(CStrId&& other) {
        MoveFrom(other);
        return *this;
    }
};

namespace {

// A texture's path: a file-path id built and released in place, as CFilePathStrId's own.
struct UnkTexturePath_lec7aec : FilePathStrIdBase {
    UnkTexturePath_lec7aec(const char* path, bool flag) {
        data = nullptr;
        if (!g_file_path_pool)
            base::global::EnsureFilePathPool();
        if (path) {
            if (u64 length = __builtin_strlen(path)) {
                u64 hash = StringCrc64(path, length);
                data = StringPool_Find(g_file_path_pool, hash);
                if (data)
                    ++data->ref_count;
                else
                    data = StringPool_Insert(g_file_path_pool, hash, path, length, flag);
            }
        }
        if (!data)
            data = &g_file_path_pool->empty;
    }
    ~UnkTexturePath_lec7aec() { reinterpret_cast<CFilePathStrId*>(this)->~CFilePathStrId(); }

    const CFilePathStrId& Id() const { return reinterpret_cast<const CFilePathStrId&>(*this); }
};

}  // namespace

struct UnkPage_lec7aec {
    u32 sound;
    f32 duration;
    UnkCaption_lec7aec caption;

    UnkPage_lec7aec() {}
    UnkPage_lec7aec(const UnkPage_lec7aec& other) = default;
    UnkPage_lec7aec(UnkPage_lec7aec&& other) = default;
};
static_assert(sizeof(UnkPage_lec7aec) == 0x10, "UnkPage_lec7aec layout");

struct UnkPages_lec7aec : CRntVector<UnkPage_lec7aec> {
    UnkPages_lec7aec() : CRntVector<UnkPage_lec7aec>(0xf) {}

    inline void Append(const UnkPage_lec7aec& page) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = GrownCapacity(n);
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) UnkPage_lec7aec(page);
        ++count;
    }
};

// A label's members used here.
struct UnkPrologueLabel_lec7aec {
    u8 pad_0x0[0x130];
    CStrId name;  // 0x130
    u8 pad_0x138[0x13c - 0x138];
    s32 depth;  // 0x13c
    u8 pad_0x140[0x184 - 0x140];
    bool field_0x184;
    u8 pad_0x185;
    bool field_0x186;
    bool field_0x187;
    bool field_0x188;

    void SetDepth(s32 value) {
        depth = value;
        field_0x186 = true;
    }
};
static_assert(__builtin_offsetof(UnkPrologueLabel_lec7aec, field_0x188) == 0x188, "UnkPrologueLabel_lec7aec layout");

struct UnkPrologue_lec7aec {
    UnkPages_lec7aec pages;
    u32 page;                      // 0x28
    f32 elapsed;                   // 0x2c
    UnkQuadNode_ovb0259* curtain;  // 0x30
    UnkGuiLabel* text;             // 0x38
    UnkGuiLabel* arrow;            // 0x40
    void* field_0x48;
    void* field_0x50;
    bool field_0x58;
    bool field_0x59;
    u32 field_0x5c;

    UnkPrologue_lec7aec()
        : curtain(nullptr), text(nullptr), arrow(nullptr), field_0x48(nullptr), field_0x50(nullptr),
          field_0x58(false), field_0x59(true), field_0x5c(0) {}
};
static_assert(sizeof(UnkPrologue_lec7aec) == 0x60, "UnkPrologue_lec7aec layout");

static inline UnkPrologueLabel_lec7aec* View(UnkGuiLabel* label) {
    return reinterpret_cast<UnkPrologueLabel_lec7aec*>(label);
}

static inline UnkGuiLabel* NewLabel() {
    UnkGuiLabel* label = static_cast<UnkGuiLabel*>(AllocateObject(sizeof(UnkGuiLabel), 0xc));
    fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
    return label;
}

// Names a newly built label and hands it to the root when it is to be shown.
static inline void Setup(UnkGuiRoot* root, UnkGuiLabel* label, const CStrId& name) {
    label->vf_0x18();
    UnkPrologueLabel_lec7aec* view = View(label);
    view->name = name;
    if (!view->field_0x187 &&
        (view->field_0x188 || view->field_0x184 ||
         (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label)))))
        fn_71011b5598(root, label);
}

// Places the label, measured from the centre both ways.
static inline void Place(UnkGuiLabel* label, const CVector2D& position) { fn_71011cde64(label, &position, 1, 1); }

// Makes the black quad that covers the scene, hidden and behind the labels.
static inline void CreateCurtain(const CFilePathStrId& texture, UnkQuadNode_ovb0259** curtain) {
    {
        UnkRenderManager* manager = g_unk_7101d47300;
        UnkQuadNode_ovb0259* created = nullptr;
        fn_710035d9e0(manager->field_0x218, &texture, &created, &CStrId::Empty());
        fn_7100219ae0(manager, reinterpret_cast<UnkSceneNode*>(created), 2);
        *curtain = created;
    }
    fn_710020ac34(reinterpret_cast<UnkToggle*>((*curtain)->node), false);
    fn_710019c564((*curtain)->render->field_0x78, 0.0f, 0.0f, 0.0f, 1.0f);
    fn_710020ad90((*curtain)->node, -23);
}

static inline void SetFont(UnkGuiLabel* label) {
    CStrId font("digital_medium", true);
    CLabel_SetFont(label, font);
}

void fn_7100ec7aec(UnkPrologue_lec7aec* self) {
    const s32 kDepth = -500000;

    new (self) UnkPrologue_lec7aec;

    UnkTexturePath_lec7aec white("gui/textures/white.bctex", true);
    CreateCurtain(white.Id(), &self->curtain);

    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        CStrId name("PrologueLabel_Main", true);
        UnkGuiLabel* label = NewLabel();
        if (label)
            Setup(root, label, name);
        self->text = label;
    }
    fn_71011d968c(g_unk_717271e8f8->root_object, self->text);
    fn_71011cdce8(self->text, true);
    fn_71011cdc30(self->text, true);
    fn_71011d0088(self->text, false);
    fn_71011eec50(self->text, 0.8f);
    SetFont(self->text);
    fn_71011ed018(self->text, 0);
    fn_71011ed084(self->text, 1);
    CVector2D position = {0.11f, -0.007f};
    Place(self->text, position);
    self->text->field_0x2f8 = 3;
    fn_71011cdce8(self->text, false);
    fn_71011cdc30(self->text, false);
    View(self->text)->SetDepth(kDepth);
    fn_71011cde44(self->text, 2);

    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        CStrId name("PrologueLabel_Icon", true);
        UnkGuiLabel* label = NewLabel();
        if (label)
            Setup(root, label, name);
        self->arrow = label;
    }
    fn_71011d968c(g_unk_717271e8f8->root_object, self->arrow);
    fn_71011d0088(self->arrow, true);
    SetFont(self->arrow);
    fn_71011ed018(self->arrow, 1);
    fn_71011ed084(self->arrow, 1);
    Place(self->arrow, CVector2D{0.0f, 0.0f});
    self->arrow->field_0x2f8 = 4;
    fn_71011cdce8(self->arrow, false);
    fn_71011cdc30(self->arrow, false);
    View(self->arrow)->SetDepth(kDepth);
    fn_71011cde44(self->arrow, 2);
    fn_71011ec424(self->arrow, CRntString("#GUI_ARROW_DOWN"));

    UnkPage_lec7aec page;
    page.sound = 0x22;
    page.duration = 4.37f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_01", true);
    self->pages.Append(page);
    page.sound = 0x23;
    page.duration = 4.37f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_02", true);
    self->pages.Append(page);
    page.sound = 0x24;
    page.duration = 20.367f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_03", true);
    self->pages.Append(page);
    page.sound = 0x25;
    page.duration = 12.372f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_04", true);
    self->pages.Append(page);
    page.sound = 0x26;
    page.duration = 9.6f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_05", true);
    self->pages.Append(page);
    page.sound = 0x27;
    page.duration = 1.0f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_06", true);
    self->pages.Append(page);
    page.sound = 0x28;
    page.duration = 6.951f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_07", true);
    self->pages.Append(page);
    page.sound = 0x28;
    page.duration = 0.0f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_08", true);
    self->pages.Append(page);
    page.sound = 0x29;
    page.duration = 8.314f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_09", true);
    self->pages.Append(page);
    page.sound = 0x2a;
    page.duration = 8.25f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_10", true);
    self->pages.Append(page);
    page.sound = 0x2a;
    page.duration = 0.0f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_11", true);
    self->pages.Append(page);
    page.sound = 0x2b;
    page.duration = 10.0f;
    page.caption = CStrId("#CAPTION_PROLOGUE_PAGE_12", true);
    self->pages.Append(page);

    self->page = 0;
    self->elapsed = 0.0f;
}
