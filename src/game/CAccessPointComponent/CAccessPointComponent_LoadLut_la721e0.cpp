// Unit 1581 (CAccessPointComponent): when the manager's current lut name differs from the component's,
// takes it and loads "system/luts/<language>/<name>.blut" (lower case) into the component's handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAccessPointCommanderComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2615.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::FilePathStrIdBase;
using base::global::StringPool;

void fn_7100fb9518(void* manager, f32 value);

// The lut manager (0xa0 bytes); its first field names the current lut.
struct UnkLutManager_la721e0 {
    CStrId lut;
};

static inline UnkLutManager_la721e0* LutManager() {
    void* manager = g_unk_717274ea80;
    if (!manager) {
        manager = AllocateObject(0xa0, 0x3f);
        fn_7100fb790c(manager);
        g_unk_717274ea80 = manager;
    }
    return static_cast<UnkLutManager_la721e0*>(manager);
}

static inline UnkLanguage* Language() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

// A string with 0x100 bytes of inline storage (0x148 bytes).
struct UnkInlineString_la721e0 {
    u8 str[0x30];
    char* storage_vtable;  // +0x30
    u8 buffer[0x100];
    u64 field_0x138;
    u32 field_0x140;

    CRntString* Str() { return reinterpret_cast<CRntString*>(str); }
    UnkInlineString_la721e0() {
        CRntString_InitWithAllocator(Str(), reinterpret_cast<base::IAllocator*>(&storage_vtable));
        storage_vtable = reinterpret_cast<char*>(g_inline_string_256_allocator_vtable + 2);
        field_0x138 = 0;
        field_0x140 = 0;
    }
    explicit UnkInlineString_la721e0(const char* text) : UnkInlineString_la721e0() {
        CRntString_AssignCString(Str(), text);
    }
    ~UnkInlineString_la721e0() {
        CRntString_Clear(Str());
        CRntString_Destroy(Str());
    }
};

// A file-path id built from a string.
struct UnkPathId_la721e0 : FilePathStrIdBase {
    explicit UnkPathId_la721e0(const CRntString& str) { fn_710001a270(this, str, true); }
    ~UnkPathId_la721e0() {
        if (StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

void fn_7100065fe8(void* handle, const UnkPathId_la721e0* path);

// Copies `src` into `dst` with A-Z turned into a-z.
static inline void CopyLower(char* dst, const char* src) {
    dst[0] = 0;
    u32 length = static_cast<u32>(__builtin_strlen(src));
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = src[i];
            if (static_cast<u32>(c - 'A') < 26)
                c += 0x20;
            dst[i] = c;
        }
        dst[length] = 0;
    }
}

struct UnkAccessPoint_la721e0 {
    u8 pad_0x0[0x970];
    u32 field_0x970;
    u8 pad_0x974[4];
    u8 lut_handle[0x18];  // 0x978
    CStrId lut;           // 0x990
};

bool fn_7100a721e0(UnkAccessPoint_la721e0* self) {
    CStrId lut = LutManager()->lut;
    if (lut.data == &g_string_pool->empty)
        return false;
    if (self->lut.data != lut.data) {
        self->lut = lut;
        self->field_0x970 = 0;

        char lower[0x100];
        UnkInlineString_la721e0 path("system/luts/adam/");
        s32 language = fn_710119c9fc(Language()) ? 7 : fn_710119c9f4(Language());
        Language();
        CopyLower(lower, fn_710119bdac(language));
        {
            UnkInlineString_la721e0 code(lower);
            CRntString_Append(path.Str(), code.Str());
        }
        CRntString_AppendCString(path.Str(), "/");
        CRntString_AppendCString(path.Str(), lut.Text());
        CRntString_AppendCString(path.Str(), ".blut");
        CopyLower(lower, path.Str()->data);
        {
            UnkInlineString_la721e0 lowered(lower);
            CRntString_Assign(path.Str(), lowered.Str());
        }
        UnkPathId_la721e0 id(*path.Str());
        fn_7100065fe8(self->lut_handle, &id);
        fn_7100fb9518(LutManager(), 0.0f);
    }
    return true;
}
