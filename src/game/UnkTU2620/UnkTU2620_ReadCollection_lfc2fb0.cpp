// Unit 2620 (tools/tu_map.py): reads a reflected collection's elements from the reader into the read target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReadCollection.h"
#include "game/UnkTU2620.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReadCollection;
using base::reflection::UnkTypedRef;

struct UnkReadArg_b0249;
bool fn_7100fc29e8(void* reader, u32 flags, UnkReadArg_b0249* arg, const base::global::CStrId* name);
void fn_7100fc3320(const UnkParseContext* ctx, const CType* type);

// The unit's value reader as far as it is used here.
struct UnkValueReader_lfc2fb0 {
    u8 pad_0x0[0xc];
    u32 version;  // 0xc
};

struct UnkFormat_lfc2fb0 {
    static bool Read(void* reader, u32 kind, UnkTypedRef* ref) {
        return fn_7100fc29e8(reader, kind, reinterpret_cast<UnkReadArg_b0249*>(ref), &base::global::CStrId::Empty());
    }
    static u32 Version(void* reader) { return static_cast<UnkValueReader_lfc2fb0*>(reader)->version; }
    static s32 ReadValue(UnkObjectParseContext* self, const CType* type, const CType* dynamic_type) {
        return fn_7100fc2700(reinterpret_cast<UnkParseContext*>(self), type, const_cast<CType*>(dynamic_type));
    }
    static void SkipValue(UnkObjectParseContext* self, const CType* type) {
        fn_7100fc3320(reinterpret_cast<const UnkParseContext*>(self), type);
    }
};

s32 fn_7100fc2fb0(UnkObjectParseContext* self, UnkReadFrame_0108f0* frame) {
    return ReadCollection<UnkFormat_lfc2fb0>(self, frame);
}
