// Unit 2620 (tools/tu_map.py): reads a reflected object's fields from the reader into the read target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReadObjectFields.h"
#include "game/UnkTU2620.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReadObjectFields;
using base::reflection::UnkTypedRef;

struct UnkReadArg_b0249;
bool fn_7100fc29e8(void* reader, u32 flags, UnkReadArg_b0249* arg, const base::global::CStrId* name);
void fn_7100fc3320(const UnkParseContext* ctx, const CType* type);

struct UnkFormat_lfc2d40 : base::reflection::UnkReadTargetSteps {
    static bool Read(void* reader, u32 kind, UnkTypedRef* ref) {
        return fn_7100fc29e8(reader, kind, reinterpret_cast<UnkReadArg_b0249*>(ref), &base::global::CStrId::Empty());
    }
    static s32 ReadValue(UnkObjectParseContext* self, const CType* type, const CType* dynamic_type) {
        return fn_7100fc2700(reinterpret_cast<UnkParseContext*>(self), type, const_cast<CType*>(dynamic_type));
    }
    static void SkipValue(UnkObjectParseContext* self, const CType* type) {
        fn_7100fc3320(reinterpret_cast<const UnkParseContext*>(self), type);
    }
};

s32 fn_7100fc2d40(UnkObjectParseContext* self, const CClass* cls) {
    return ReadObjectFields<UnkFormat_lfc2d40>(self, cls);
}
