// GUI::CSpriteGrid's unit: sets the grid's image from a "sheet/name" id: the sheet is counted, the
// name looked up in the GUI root and its path and sizes taken.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkGridSource_l1fcd00 {
    u8 pad_0x0[8];
    CFilePathStrId path;  // 0x8
};

// Copied member by member.
struct UnkGridSize_l1fcd00 {
    f32 width;
    f32 height;

    UnkGridSize_l1fcd00& operator=(const UnkGridSize_l1fcd00& other) {
        width = other.width;
        height = other.height;
        return *this;
    }
};

struct UnkGridEntry_l1fcd00 {
    u8 pad_0x0[8];
    UnkGridSize_l1fcd00 field_0x8;
    UnkGridSize_l1fcd00 field_0x10;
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
    CFilePathStrId path;           // 0x198
    UnkGridEntry_l1fcd00* entry;  // 0x1a0
    u8 pad_0x1a8[0x18];
    UnkGridSize_l1fcd00 field_0x1c0;
    UnkGridSize_l1fcd00 field_0x1c8;

    void MarkDirty() {
        if (!dirty) {
            dirty = true;
            reinterpret_cast<void (*)(UnkSpriteGrid_l1fcd00*)>(vtable[0xa0 / 8])(this);
        }
    }
    void SetPath(const CFilePathStrId& other) {
        if (other.data != path.data) {
            path = other;
            MarkDirty();
        }
    }
};
static_assert(__builtin_offsetof(UnkSpriteGrid_l1fcd00, field_0x1c8) == 0x1c8, "UnkSpriteGrid_l1fcd00 layout");

// A counted prefix of a C string, on 0x100 bytes of inline storage.
struct UnkGridText_l1fcd00 : UnkBufferString<0x100, g_inline_string_256_allocator_vtable> {
    UnkGridText_l1fcd00(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
};

struct UnkLabelSource;
struct UnkRecordOwner_b0210;
UnkLabelSource* CGUIManager_FindInEntryListByKey(UnkGuiRoot* root, const void* key);
void fn_71011b97bc(UnkRecordOwner_b0210* self, const CRntString* name);
void fn_71011b9a1c(UnkGuiRoot* root, const CRntString* sheet);
void fn_71011bab90(UnkGuiRoot* root, void* p, u32 frame);
void fn_71011fd9c8(UnkSpriteGrid_l1fcd00* self);
struct UnkSpriteGrid;
void fn_71011fd234(UnkSpriteGrid* self);

// Counts one more use of a sheet, by its name.
static inline void UseSheet_l1fcd00(UnkGuiRoot* root, CRntString name) {
    fn_71011b97bc(reinterpret_cast<UnkRecordOwner_b0210*>(root), &name);
}

void fn_71011fcd00(UnkSpriteGrid_l1fcd00* self, const CStrId& id) {
    if (id.data == &g_string_pool->empty) {
        if (self->field_0x190) {
            UnkGuiObjectState* state = fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self));
            const u32 frame = state->stage_key;
            fn_71011bab90(g_unk_717271e8f8, self->field_0x190, frame);
            self->field_0x190 = nullptr;
        }
        self->SetPath(g_empty_file_path_id);
        return;
    }

    s32 slash = CRntString_FindChar(&base::reflection::refl_RntStringOf(id), '/', 0);
    const CRntString& whole = base::reflection::refl_RntStringOf(id);
    u32 sheet_length = slash == -1 ? whole.length : slash;
    CStrId sheet(*UnkGridText_l1fcd00(whole.data, sheet_length).Str(), true);
    const CRntString& rest = base::reflection::refl_RntStringOf(id);
    u32 start = slash + 1;
    u32 name_length = rest.length - start;
    CStrId name(*UnkGridText_l1fcd00(rest.data + start, name_length).Str(), true);

    UseSheet_l1fcd00(g_unk_717271e8f8, base::reflection::refl_RntStringOf(sheet));
    UnkGridEntry_l1fcd00* found = reinterpret_cast<UnkGridEntry_l1fcd00*>(
        CGUIManager_FindInEntryListByKey(g_unk_717271e8f8, &name));
    if (found) {
        self->entry = found;
        self->SetPath(found->source->path);
        self->field_0x1c0 = found->field_0x8;
        self->MarkDirty();
        self->field_0x1c8 = found->field_0x10;
        self->MarkDirty();
        self->MarkDirty();
    } else {
        fn_71011b9a1c(g_unk_717271e8f8, &base::reflection::refl_RntStringOf(sheet));
    }
    fn_71011fd9c8(self);
    fn_71011fd234(reinterpret_cast<UnkSpriteGrid*>(self));
    self->field_0x189 = false;
}
