// CBlackboard's unit: reads one value of a reflected type from the reader into the blackboard's own target: a
// pointer's object, a class's fields, a collection's elements or a plain value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/UnkReadObjectFields.h"
#include "base/reflection/UnkReadTypedValue.h"
#include "game/UnkTU92.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CPointerType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkBlackboardReader_b0026;
struct UnkCollectionReader_l04bad0;
struct UnkReadFrame_0108f0;
struct UnkScopeList_ed608;
struct UnkWriter_b0026;
struct UnkWriter_b0202;
struct UnkWriteValue_b0202;
u32 fn_71000ed608(UnkScopeList_ed608* list, void* name, const CType* type);
s32 fn_71000ed680(UnkWriter_b0202* self, UnkWriteValue_b0202* value);
u32 fn_71000edcf4(char* p0, char* p1);
void* fn_71000edd0c(UnkWriter_b0026* self);
char* fn_71000ee4d0(char* p0);
s32 fn_710104b860(UnkObjectParseContext* self, const CClass* cls);
s32 fn_710104bad0(UnkCollectionReader_l04bad0* self, UnkReadFrame_0108f0* frame);

// Starts the object a pointer points to: 0 on failure, 1 to read it, 2 to skip it.
static inline s32 BeginPointer(UnkReadTarget* target, const CType* pointer_type, const CType* dynamic_type) {
    return reinterpret_cast<s32 (*)(UnkReadTarget*, const CType*, const CType*, bool)>(&fn_71000ed608)(
        target, pointer_type, dynamic_type, true);
}

// What the pointer's object is read as: the type of the object the target made, else the pointer's own pointee.
static inline const CType* PointeeOf(UnkReadTarget* target, const CType* pointer_type) {
    const CType* type = static_cast<const CType*>(fn_71000edd0c(reinterpret_cast<UnkWriter_b0026*>(target)));
    if (!type)
        type = static_cast<const CPointerType*>(pointer_type)->m_pointee;
    return type;
}

static inline s32 EndPointerObject(UnkReadTarget* target, const CType* pointer_type) {
    return reinterpret_cast<s32 (*)(UnkReadTarget*, const CType*)>(&fn_71000ed680)(target, pointer_type);
}

static inline s32 AddValue(UnkReadTarget* target, const UnkTypedRef* value) {
    return reinterpret_cast<s32 (*)(UnkReadTarget*, const UnkTypedRef*)>(&fn_71000edcf4)(target, value);
}

static inline bool ReadInto(void* reader, UnkTypedRef* ref) {
    return fn_71000ee9fc(reader, 2, reinterpret_cast<UnkReadArg_b0026*>(ref), &base::global::CStrId::Empty());
}

s32 fn_710104b640(UnkBlackboardReader_b0026* self, ReflectedObject* obj, const CType* dynamic_type) {
    UnkObjectParseContext* context = reinterpret_cast<UnkObjectParseContext*>(self);
    const CType* declared = reinterpret_cast<const CType*>(obj);
    const CType* type = base::reflection::SerializedType(declared, dynamic_type);
    if (base::reflection::IsPointerType(declared)) {
        s32 status = BeginPointer(context->target, declared, dynamic_type);
        if (status != 2) {
            if (status == 1) {
                const CType* pointee = PointeeOf(context->target, declared);
                status = fn_710104b640(self, reinterpret_cast<ReflectedObject*>(const_cast<CType*>(pointee)),
                                       dynamic_type);
                if (status == 1)
                    status = EndPointerObject(context->target, declared);
            }
        } else {
            reinterpret_cast<void (*)(void*, const CType*)>(&fn_71000ee4d0)(context->reader, dynamic_type);
        }
        return status != 0;
    }
    if (type) {
        if (base::reflection::IsClassType(type))
            return fn_710104b860(context, static_cast<const CClass*>(type));
        if (base::reflection::IsCollectionType(type))
            return fn_710104bad0(reinterpret_cast<UnkCollectionReader_l04bad0*>(self),
                                 reinterpret_cast<UnkReadFrame_0108f0*>(const_cast<CType*>(type)));
    }
    // A plain value: read into a value of its own, which the target then takes.
    base::reflection::UnkScopedReflValue value;
    fn_71000a2014(&value, type);
    {
        void* reader = context->reader;
        UnkTypedRef read = {value.type, base::reflection::ValuePointer(&value)};
        ReadInto(reader, &read);
    }
    UnkReadTarget* target = context->target;
    UnkTypedRef result;
    fn_71000a1710(reinterpret_cast<UnkReflValueArg*>(&result), &value);
    return AddValue(target, &result);
}
