// GUI::CDisplayObjectDef's unit: reads a reflected object's fields from the reader into the read target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReadObjectFields.h"
#include "game/GUI/CDisplayObjectDef.h"
#include "game/UnkTU92.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReadObjectFields;
using base::reflection::ReflectedObject;
using base::reflection::UnkTypedRef;

char* fn_7100b0a0f0(char* self);

struct UnkDisplayFormat_lb09b10 : base::reflection::UnkReadTargetSteps {
    static bool Read(void* reader, u32 kind, UnkTypedRef* ref) {
        return fn_71000ee9fc(reader, kind, reinterpret_cast<UnkReadArg_b0026*>(ref), &base::global::CStrId::Empty());
    }
    static s32 ReadValue(UnkObjectParseContext* self, const CType* type, const CType* dynamic_type) {
        return fn_7100b09820(reinterpret_cast<UnkDisplayReader_ovb0108*>(self),
                             reinterpret_cast<ReflectedObject*>(const_cast<CType*>(type)), dynamic_type);
    }
    static void SkipValue(UnkObjectParseContext* self, const CType* type) {
        reinterpret_cast<void (*)(UnkObjectParseContext*, const CType*)>(&fn_7100b0a0f0)(self, type);
    }
};

s32 fn_7100b09b10(UnkObjectParseContext* self, const CClass* cls) {
    return ReadObjectFields<UnkDisplayFormat_lb09b10>(self, cls);
}
