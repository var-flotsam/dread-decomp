// CCharClassSceneModelAnimationComponent unit (tools/tu_map.py unit 1503): the definition's read. After
// the base read it replaces the 0x50-byte entries at +0x60 with groups read from the file: a group name
// and a count, then per entry a second id and a file path whose animation instance is made.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <functional>
#include <memory>
#include <new>

#include "base/animation/UnkAnimInstanceMaker.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "game/CCharClassComponent.h"
#include "game/CCharClassSceneModelAnimationComponent.h"
#include "game/UnkTU56.h"
#include "types.h"

// This unit calls its own copy of libc++'s std::__throw_bad_function_call.
[[noreturn]] void fn_71009f2970();
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
namespace __function {
template <>
inline void __value_func<void(UnkSharedFnPointee2*)>::operator()(UnkSharedFnPointee2*&& instance) const {
    if (!__f_)
        fn_71009f2970();
    (*__f_)(static_cast<UnkSharedFnPointee2*&&>(instance));
}
}  // namespace __function
}  // namespace __1
}  // namespace std
#endif

using base::global::CFilePathStrId;
using base::global::CRntFile;
using base::global::CStrId;

struct UnkEntry_b0129;

void fn_71009f24c0(base::global::CRntVector<UnkEntry_b0129>* self, u32 n);
void fn_71009f2814(UnkEntry_b0129* self);
UnkAnimInstancePtr fn_7100013484(const CFilePathStrId& path);

// An entry's members: the group name, a second id and the animation instance with its deleter.
struct UnkAnimEntryBody_l9f1f60 {
    CStrId name;
    CStrId id;
    UnkAnimInstancePtr instance;
};
static_assert(sizeof(UnkAnimEntryBody_l9f1f60) == 0x50, "entry size");

// Entries are built and destroyed out of line (fn_71009f2814, fn_71009f26a0).
struct UnkAnimEntryLifetime_l9f1f60 {
    UnkAnimEntryLifetime_l9f1f60() { fn_71009f2814(reinterpret_cast<UnkEntry_b0129*>(this)); }
    ~UnkAnimEntryLifetime_l9f1f60() { fn_71009f26a0(reinterpret_cast<UnkEntry_b50a5*>(this)); }
};

struct UnkAnimEntry_l9f1f60 : UnkAnimEntryLifetime_l9f1f60 {
    u8 raw[0x50];

    UnkAnimEntryBody_l9f1f60& Body() { return *reinterpret_cast<UnkAnimEntryBody_l9f1f60*>(this); }
};
static_assert(sizeof(UnkAnimEntry_l9f1f60) == 0x50, "entry size");

struct UnkAnimEntries_l9f1f60 : base::global::CRntVector<UnkAnimEntry_l9f1f60> {
    void Reserve(u32 n) { fn_71009f24c0(reinterpret_cast<base::global::CRntVector<UnkEntry_b0129>*>(this), n); }

    // Appends a value-initialised entry and returns it.
    UnkAnimEntry_l9f1f60& Add() {
        u32 n = count + 1;
        Reserve(n);
        for (u32 i = count; i < n; ++i)
            new (&data[i]) UnkAnimEntry_l9f1f60();
        count = n;
        UnkAnimEntry_l9f1f60* end = &data[n];
        return n ? end[-1] : *end;
    }
};

struct UnkSceneModelAnimDef_l9f1f60 {
    u8 pad_0x0[0x60];
    UnkAnimEntries_l9f1f60 entries;  // 0x60
};
static_assert(__builtin_offsetof(UnkSceneModelAnimDef_l9f1f60, entries) == 0x60, "layout");

// CLEANUP(steering): always_inline: base/global/StrIdInline.h keeps the file-path id's constructor inline
bool fn_71009f1f60(UnkSceneModelAnimDef_l9f1f60* self, CRntFile* file) {
    bool result = fn_71011aced4(reinterpret_cast<UnkCollisionClassDef*>(self), file);
    if (!result)
        return result;

    const char* str;
    s32 group_count = 0;
    CRntFile_Read(file, &group_count, 4, 1);
    self->entries.Clear();
    for (s32 group = 0; group < group_count; ++group) {
        CRntFile_ReadCString(file, &str);
        s32 count;
        CRntFile_Read(file, &count, 4, 1);
        CStrId name(str, true);
        self->entries.Reserve(count);
        for (s32 i = 0; i < count; ++i) {
            UnkAnimEntryBody_l9f1f60& entry = self->entries.Add().Body();
            entry.name = name;
            CRntFile_ReadCString(file, &str);
            entry.id.ReleaseAndTake(CStrId(str, true));
            CRntFile_ReadCString(file, &str);
            CFilePathStrId path(base::global::StrIdInline(), str, true);
            entry.instance = fn_7100013484(path);
        }
    }
    return result;
}
