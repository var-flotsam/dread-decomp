// CBlackboard's unit: reads a reflected object's fields from the reader, with the blackboard's own steps on
// the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReadObjectFields.h"
#include "game/UnkTU92.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReadObjectFields;
using base::reflection::ReflectedObject;
using base::reflection::UnkTypedRef;

struct UnkBlackboardReader_b0026;
struct UnkWriter_b0202;
u32 fn_71000ed720(char* p0, char* p1, u32 p2);
u32 fn_71000ed750();
s32 fn_71000ed758(UnkReadTarget* self, const CClass* cls, const CVariable* field, const CType* type);
s32 fn_71000eda3c(UnkWriter_b0202* self);
char* fn_71000ee4d0(char* p0);
s32 fn_710104b640(UnkBlackboardReader_b0026* self, base::reflection::ReflectedObject* obj,
                  const base::reflection::CType* type);

struct UnkBlackboardFormat_l04b860 {
    static bool Read(void* reader, u32 kind, UnkTypedRef* ref) {
        return fn_71000ee9fc(reader, kind, reinterpret_cast<UnkReadArg_b0026*>(ref), &base::global::CStrId::Empty());
    }
    static s32 BeginObject(UnkReadTarget* target, const CClass* cls, u32 count) {
        return reinterpret_cast<s32 (*)(UnkReadTarget*, const CClass*, u32)>(&fn_71000ed720)(target, cls, count);
    }
    static s32 BeginField(UnkReadTarget* target, const CClass* cls, const CVariable* field, const CType* type) {
        return fn_71000ed758(target, cls, field, type);
    }
    static s32 ReadValue(UnkObjectParseContext* self, const CType* type, const CType* dynamic_type) {
        return fn_710104b640(reinterpret_cast<UnkBlackboardReader_b0026*>(self),
                             reinterpret_cast<ReflectedObject*>(const_cast<CType*>(type)), dynamic_type);
    }
    static s32 EndField(UnkReadTarget* target, const CVariable* field) {
        return reinterpret_cast<s32 (*)(UnkReadTarget*, const CVariable*)>(&fn_71000eda3c)(target, field);
    }
    static s32 EndObject(UnkReadTarget* target, const CClass* cls) {
        return reinterpret_cast<s32 (*)(UnkReadTarget*, const CClass*)>(&fn_71000ed750)(target, cls);
    }
    static void SkipValue(UnkObjectParseContext* self, const CType* type) {
        reinterpret_cast<void (*)(void*, const CType*)>(&fn_71000ee4d0)(self->reader, type);
    }
};

s32 fn_710104b860(UnkObjectParseContext* self, const CClass* cls) {
    return ReadObjectFields<UnkBlackboardFormat_l04b860>(self, cls);
}
