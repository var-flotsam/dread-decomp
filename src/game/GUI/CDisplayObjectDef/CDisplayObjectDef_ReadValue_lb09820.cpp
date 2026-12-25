// GUI::CDisplayObjectDef's unit: reads one value of a reflected type from the reader into the read target: a
// pointer's object, a class's fields, a collection's elements or a plain value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReadTypedValue.h"
#include "game/GUI/CDisplayObjectDef.h"
#include "game/UnkTU92.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkTypedRef;

struct UnkCollectionReader_lb09d80;
struct UnkReadFrame_0108f0;
char* fn_7100b0a0f0(char* self);
s32 fn_7100b09b10(UnkObjectParseContext* self, const CClass* cls);
s32 fn_7100b09d80(UnkCollectionReader_lb09d80* self, UnkReadFrame_0108f0* frame);

static inline bool ReadInto(void* reader, UnkTypedRef* ref) {
    return fn_71000ee9fc(reader, 2, reinterpret_cast<UnkReadArg_b0026*>(ref), &base::global::CStrId::Empty());
}

s32 fn_7100b09820(UnkDisplayReader_ovb0108* self, ReflectedObject* obj, const CType* dynamic_type) {
    UnkObjectParseContext* context = reinterpret_cast<UnkObjectParseContext*>(self);
    const CType* declared = reinterpret_cast<const CType*>(obj);
    const CType* type = base::reflection::SerializedType(declared, dynamic_type);
    if (base::reflection::IsPointerType(declared)) {
        s32 status = fn_71000f2444(context->target, declared, dynamic_type, true);
        if (status != 2) {
            if (status == 1) {
                const CType* pointee = base::reflection::PointeeType(context->target, declared);
                status = fn_7100b09820(self, reinterpret_cast<ReflectedObject*>(const_cast<CType*>(pointee)),
                                       dynamic_type);
                if (status == 1)
                    status = base::reflection::EndPointer(context->target, declared);
            }
        } else {
            reinterpret_cast<void (*)(UnkObjectParseContext*, const CType*)>(&fn_7100b0a0f0)(context, dynamic_type);
        }
        return status != 0;
    }
    if (type) {
        if (base::reflection::IsClassType(type))
            return fn_7100b09b10(context, static_cast<const CClass*>(type));
        if (base::reflection::IsCollectionType(type))
            return fn_7100b09d80(reinterpret_cast<UnkCollectionReader_lb09d80*>(self),
                                 reinterpret_cast<UnkReadFrame_0108f0*>(const_cast<CType*>(type)));
    }
    // A plain value: straight into the target when it is of the type read, else into a value of its own that is
    // then converted.
    reinterpret_cast<bool (*)(UnkReadTarget*, const CType*)>(&fn_71000f2a80)(context->target, type);
    UnkTypedRef current = base::reflection::CurrentValue(context->target);
    if (type == current.type) {
        void* reader = context->reader;
        UnkTypedRef ref = base::reflection::DynamicRef(type, current.ptr);
        ReadInto(reader, &ref);
    } else {
        base::reflection::UnkScopedReflValue value;
        fn_71000a2014(&value, type);
        UnkTypedRef read = {value.type, base::reflection::ValuePointer(&value)};
        ReadInto(context->reader, &read);
        UnkTypedRef dst = base::reflection::DynamicRef(current.type, current.ptr);
        base::reflection::AssignConverted(&dst, &read);
    }
    return base::reflection::EndValue(context->target, type);
}
