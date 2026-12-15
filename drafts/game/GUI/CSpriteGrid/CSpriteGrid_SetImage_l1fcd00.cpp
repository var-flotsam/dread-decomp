// GUI::CSpriteGrid's unit: sets the grid's image from a "sheet/name" id: the sheet is counted, the
// name looked up in the GUI root and its path and sizes taken. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU57.h"
#include "types.h"
#include "../../../../src/game_aca57c/UnkBufferString.h"

using namespace base::global;

struct UnkGridSource_l1fcd00 {
    u8 pad_0x0[8];
    CFilePathStrId path;  // 0x8
};

struct UnkGridEntry_l1fcd00 {
    u8 pad_0x0[8];
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    UnkGridSource_l1fcd00* source;  // 0x18
};

struct UnkSpriteGrid_l1fcd00 {
    void** vtable;
    u8 pad_0x8[0x17c];
    bool dirty;  // 0x184
    u8 pad_0x185[4];
    bool field_0x189;
    u8 pad_0x18a[6];
    void* field_0x190;
    CFilePathStrId path;  // 0x198
    UnkGridEntry_l1fcd00* entry;  // 0x1a0
    u8 pad_0x1a8[0x18];
    u32 field_0x1c0;
    u32 field_0x1c4;
    u32 field_0x1c8;
    u32 field_0x1cc;

    void MarkDirty() {
        if (!dirty) {
            dirty = true;
            reinterpret_cast<void (*)(UnkSpriteGrid_l1fcd00*)>(vtable[0xa0 / 8])(this);
        }
    }
    void SetPath(const CFilePathStrId& other) {
        if (path.data != other.data) {
            path = other;
            MarkDirty();
        }
    }
};
static_assert(__builtin_offsetof(UnkSpriteGrid_l1fcd00, field_0x1cc) == 0x1cc, "UnkSpriteGrid_l1fcd00 layout");

struct UnkGridText_l1fcd00 : UnkBufferString<0x100, g_inline_string_256_allocator_vtable> {
    UnkGridText_l1fcd00(const char* str, u32 length) {
        CRntString_AssignPrefix(Str(), str, length);
    }
};

void fn_71011b97bc(UnkGuiRoot* root, const CRntString* name);
void fn_71011b9a1c(UnkGuiRoot* root, const CRntString* sheet);
void* CGUIManager_FindInEntryListByKey(UnkGuiRoot* root, const void* key);
void fn_71011bab90(UnkGuiRoot* root, void* p, u32 frame);
void fn_71011fd9c8(UnkSpriteGrid_l1fcd00* self);
void fn_71011fd234(UnkSpriteGrid_l1fcd00* self);

static inline const CRntString& Text_l1fcd00(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

static inline void CountUse_l1fcd00(UnkGuiRoot* root, const CRntString& name) {
    fn_71011b97bc(root, &name);
}

static inline CStrId IdOf_l1fcd00(const char* str, u32 length) {
    UnkGridText_l1fcd00 text(str, length);
    return CStrId(*text.Str(), true);
}

void fn_71011fcd00(UnkSpriteGrid_l1fcd00* self, const CStrId& path) {
    if (path.data == &g_string_pool->empty) {
        if (self->field_0x190) {
            UnkGuiObjectState* state = fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self));
            fn_71011bab90(g_unk_717271e8f8, self->field_0x190, state->frame);
            self->field_0x190 = nullptr;
        }
        self->SetPath(g_empty_file_path_id);
        return;
    }
    s32 slash = CRntString_FindChar(&Text_l1fcd00(path), '/', 0);
    const CRntString& whole = Text_l1fcd00(path);
    u32 head_length = slash == -1 ? whole.length : slash;
    const char* head_data = whole.data;
    CStrId sheet = IdOf_l1fcd00(head_data, head_length);
    const CRntString& tail = Text_l1fcd00(path);
    u32 tail_length = tail.length - (slash + 1);
    const char* tail_data = tail.data + (slash + 1);
    CStrId name = IdOf_l1fcd00(tail_data, tail_length);
    UnkGuiRoot* root = g_unk_717271e8f8;
    CountUse_l1fcd00(root, CRntString(Text_l1fcd00(sheet)));
    UnkGridEntry_l1fcd00* found = static_cast<UnkGridEntry_l1fcd00*>(CGUIManager_FindInEntryListByKey(g_unk_717271e8f8, &name));
    if (found) {
        self->entry = found;
        self->SetPath(found->source->path);
        self->field_0x1c0 = found->field_0x8;
        self->field_0x1c4 = found->field_0xc;
        self->MarkDirty();
        self->field_0x1c8 = found->field_0x10;
        self->field_0x1cc = found->field_0x14;
        self->MarkDirty();
        self->MarkDirty();
    } else {
        fn_71011b9a1c(g_unk_717271e8f8, &Text_l1fcd00(sheet));
    }
    fn_71011fd9c8(self);
    fn_71011fd234(self);
    self->field_0x189 = false;
}
