// base::input::CRumbleManager::CTunableRumbleManager's unit: the file-path id of a rumble file from its
// name ("vibrations/" + the name's first dotted part + the rumble extension, lower case, '/' only).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../../../src/game_aca57c/UnkBufferString.h"
#include "base/BlockFreeList.h"
#include "base/UnkNodeOwner.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/res/CRes.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::FilePathStrIdBase;

// Statics of this TU that other files hold: padding that puts the guard of the prefix's length at its
// original offset (the "sources" and "binaries" ids and the guard of the class getter's descriptor).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
}  // namespace
// CLEANUP(steering): padding: the unit's two header ids and its class getter's guard
void refl_UnkStaticsUse_7100072c00(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
}

// A string on 0x200 bytes of inline storage.
typedef UnkBufferString<0x200, g_unk_7101a1a5a8> UnkPathText_l072c00;

// A substring, on the same storage.
struct UnkPathPart_l072c00 : UnkPathText_l072c00 {
    UnkPathPart_l072c00(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
};

// An empty string built out of line.
struct UnkEmptyString_l072c00 {
    u8 pad_0x0[0x30];
    UnkEmptyString_l072c00() { fn_710007e6c4(this); }
    ~UnkEmptyString_l072c00() { CRntString_Destroy(reinterpret_cast<CRntString*>(this)); }
};

// A file-path id built from a string out of line.
struct UnkPathId_l072c00 : FilePathStrIdBase {
    explicit UnkPathId_l072c00(const CRntString& str) { fn_710001a270(this, str, true); }
    CFilePathStrId&& Take() { return static_cast<CFilePathStrId&&>(*reinterpret_cast<CFilePathStrId*>(this)); }
};

// The string list's inlined constructor: nodes from the default allocator, allocation flags 0x13.
static inline void InitPartList_l072c00(UnkStrList30* list) {
    list->field_0x8 = 0;
    list->field_0x10 = nullptr;
    list->field_0x18 = nullptr;
    list->field_0x20 = GetDefaultAllocator();
    *reinterpret_cast<u32*>(list->pad_0x28) = 0x13;
    list->vtable = g_unk_7101a1a4a8 + 2;
    list->field_0x30 = g_block_pool_vtable + 0x10;
    list->field_0x38 = nullptr;
    BlockFreeList_Construct(&list->field_0x40);
    *reinterpret_cast<u32*>(list->pad_0x68) = 0;
    list->field_0x6c = 0;
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The static below in the unit's block, and its guard.
struct UnkPrefixStatics_l072c00 {
    u32 prefix_length;
    u8 pad_0x4[0x20 - 0x4];
    u64 guard;  // 0x20
};
extern UnkPrefixStatics_l072c00 g_unk_7101d58758 __attribute__((visibility("hidden")));

// Where `str` goes on after the characters of `prefix`, met in order.
static inline u32 SkipPrefix_l072c00(const CRntString* str, const char* prefix) {
    UnkPrefixStatics_l072c00& statics = g_unk_7101d58758;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&statics.guard)) {
            statics.prefix_length = __builtin_strlen(prefix);
            __cxa_guard_release(&statics.guard);
        }
    }
    u32 length = str->length;
    u32 pos = 0;
    u32 matched = 0;
    while (matched < statics.prefix_length) {
        for (; pos < length; ++pos) {
            if (prefix[matched] == str->data[static_cast<s32>(pos)]) {
                ++matched;
                ++pos;
                break;
            }
        }
    }
    return pos;
}

// A string in lower case.
static inline UnkPathText_l072c00 Lowered_l072c00(const char* str) {
    char text[0x200];
    text[0] = 0;
    u32 length = static_cast<u32>(__builtin_strlen(str));
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = str[i];
            if (static_cast<u32>(c - 'A') < 26)
                c += 0x20;
            text[i] = c;
        }
        text[length] = 0;
    }
    return UnkPathText_l072c00(text);
}

// A string with its backslashes turned to forward slashes.
static inline UnkPathText_l072c00 WithSlashes_l072c00(const CRntString* str) {
    char text[0x200];
    u32 length = str->length;
    text[length] = 0;
    for (u32 i = 0; i < length; ++i) {
        if (str->data[i] == '\\')
            text[i] = '/';
        else
            text[i] = str->data[i];
    }
    return UnkPathText_l072c00(text);
}

// CLEANUP(steering): padding: the unit's two header ids and its class getter's guard
bool fn_7100072c00(const void* name, CFilePathStrId* out __attribute__((noescape))) {
    UnkEmptyString_l072c00 unused;
    const char* text = static_cast<const char*>(name);
    if (!text || !*text)
        return false;

    UnkStrList30 parts;
    InitPartList_l072c00(&parts);
    fn_71000730a0(text, ".", &parts);
    {
        UnkPathText_l072c00 path("vibrations/");
        const CRntString* first = reinterpret_cast<const CRntString*>(parts.field_0x10);
        if (CRntString_Contains(first, "vibrations/")) {
            u32 start = SkipPrefix_l072c00(first, "vibrations/");
            u32 rest = first->length - start;
            CRntString_Append(path.Str(), UnkPathPart_l072c00(first->data + start, rest).Str());
        } else {
            CRntString_Append(path.Str(), first);
        }
        const base::global::CStrId& extension = g_unk_7101d676d8.extensions[0];
        ++extension.data->reads;
        CRntString_Append(path.Str(), &extension.data->string);
        CRntString_Assign(path.Str(), Lowered_l072c00(path.Str()->data).Str());
        *out = UnkPathId_l072c00(*WithSlashes_l072c00(path.Str()).Str()).Take();
    }
    fn_71000732d4(&parts);
    return true;
}
