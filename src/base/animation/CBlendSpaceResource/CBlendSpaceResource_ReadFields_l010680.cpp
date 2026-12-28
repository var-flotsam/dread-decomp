// CBlendSpaceResource unit: reads a reflected object's fields from the file into the read target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReadObjectFields.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "types.h"

using base::global::CRntFile;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReadObjectFields;
using base::reflection::UnkTypedRef;

void fn_7100010c60(const UnkParseContext* ctx, const CType* type);

struct UnkFileFormat_l010680 : base::reflection::UnkReadTargetSteps {
    static bool Read(void* reader, u32 kind, UnkTypedRef* ref) {
        return fn_710000fbb0(static_cast<CRntFile*>(reader), kind, ref, &base::global::CStrId::Empty());
    }
    static s32 ReadValue(UnkObjectParseContext* self, const CType* type, const CType* dynamic_type) {
        return fn_710000f850(reinterpret_cast<UnkParseContext*>(self), type, const_cast<CType*>(dynamic_type));
    }
    static void SkipValue(UnkObjectParseContext* self, const CType* type) {
        fn_7100010c60(reinterpret_cast<const UnkParseContext*>(self), type);
    }
};

s32 fn_7100010680(UnkObjectParseContext* self, const CClass* cls) {
    return ReadObjectFields<UnkFileFormat_l010680>(self, cls);
}
