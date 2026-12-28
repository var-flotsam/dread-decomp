// Unit 90: pushes a new scope entry for a type onto a fixed list, carrying the previous entry's
// value over; the void type is refused.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CType.h"
#include "base/reflection/TypeObject.h"
#include "types.h"

using base::reflection::CType;

template <> base::reflection::CType base::reflection::TypeObject<void>::object asm("g_type_void");

// The constructor leaves the bytes after the flag unset.
struct UnkScopeEntry_ed608 {
    const CType* type;  // 0x0
    u64 field_0x8;
    bool field_0x10;
    u8 field_0x11[7];
    u64 field_0x18;

    UnkScopeEntry_ed608(const CType* type, u64 value)
        : type(type), field_0x8(value), field_0x10(false), field_0x18(0) {}
};

// The entries follow a 4-byte count, so they are only 4-aligned.
#pragma pack(push, 4)
struct UnkScopeList_ed608 {
    u32 count;
    UnkScopeEntry_ed608 entries[1];
};
#pragma pack(pop)

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
u32 fn_71000ed608(UnkScopeList_ed608* list, void* name, const CType* type) {
    if (type == &base::reflection::TypeObject<void>::object)
        return 2;
    u32 count = list->count;
    u64 prev = count ? list->entries[count - 1].field_0x8 : 0;
    list->entries[count] = UnkScopeEntry_ed608(type, prev);
    list->count = count + 1;
    return 1;
}
