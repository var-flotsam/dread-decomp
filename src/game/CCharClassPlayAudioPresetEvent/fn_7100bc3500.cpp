// Copy constructors of two classes derived from one middle class: the base is copied out of
// line (fn_7100067ebc), then the middle class's string ids at 0x10 and 0x18, file path at 0x20,
// refcounted pointer at 0x28 (count at 0x54, freed by fn_710001737c) and 9 plain bytes at 0x30
// (copied as one block); the class's own vtable last. Two identical copies each.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneRecords.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkShared54Ptr.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

extern char unk_7101aa15b8[];  // the middle class's vtable
extern char unk_7101aa1588[];
extern char unk_7101aa15e8[];

struct UnkPathRefRoot {
    char* vtable;
    u32 field_0x8;

    UnkPathRefRoot(const UnkPathRefRoot& other) {
        fn_7100067ebc(reinterpret_cast<char*>(this), reinterpret_cast<const char*>(&other));
        vtable = unk_7101aa15b8 + 0x10;
    }
};

struct UnkPathRefRecord : UnkPathRefRoot {
    CStrId a;  // 0x10
    CStrId b;
    CFilePathStrId path;
    UnkShared54Ptr shared;
    f32 fVolume;  // 0x30
    f32 fPitch;
    bool bApplyModifier;
};

template <char* Vtable>
static inline void CopyRecord(UnkPathRefRecord* self, const UnkPathRefRecord* other) {
    new (self) UnkPathRefRecord(*other);
    self->vtable = Vtable + 0x10;
}

void fn_7100bc3500(UnkPathRefRecord* self, const UnkPathRefRecord* other) { CopyRecord<unk_7101aa1588>(self, other); }
void fn_7100bc3608(UnkPathRefRecord* self, const UnkPathRefRecord* other) { CopyRecord<unk_7101aa1588>(self, other); }
void fn_7100bc4048(UnkPathRefRecord* self, const UnkPathRefRecord* other) { CopyRecord<unk_7101aa15e8>(self, other); }
void fn_7100bc4150(UnkPathRefRecord* self, const UnkPathRefRecord* other) { CopyRecord<unk_7101aa15e8>(self, other); }
