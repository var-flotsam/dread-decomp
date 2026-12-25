// CBlendSpaceResource unit: reads one value of a reflected type from the file into the read target: a pointer's
// object, a value whose class reads itself, a class's fields, a collection's elements or a plain value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReadTypedValue.h"
#include "types.h"

using base::global::CRntFile;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::UnkTypedRef;

struct UnkReadFrame_0108f0;
bool fn_7100010274(CRntFile* file, UnkTypedRef* value);
s32 fn_7100010680(UnkObjectParseContext* self, const CClass* cls);
s32 fn_71000108f0(UnkParseContext* self, UnkReadFrame_0108f0* frame);
void fn_7100010c60(const UnkParseContext* ctx, const CType* type);
bool fn_71000f2af4(UnkTypedRefWriter_ovb0243* self);

static inline bool ReadInto(void* reader, UnkTypedRef* ref) {
    return fn_710000fbb0(static_cast<CRntFile*>(reader), 2, ref, &base::global::CStrId::Empty());
}

// Reads the target's current value through the function its class names for that.
static inline bool ReadByClass(void* reader, UnkReadTarget* target) {
    UnkTypedRef current = base::reflection::CurrentValue(target);
    UnkTypedRef ref = base::reflection::DynamicRef(current.type, current.ptr);
    return fn_7100010274(static_cast<CRntFile*>(reader), &ref);
}

s32 fn_710000f850(UnkParseContext* self, const CType* declared, void* x2) {
    UnkObjectParseContext* context = reinterpret_cast<UnkObjectParseContext*>(self);
    const CType* dynamic_type = static_cast<const CType*>(x2);
    const CType* type = base::reflection::SerializedType(declared, dynamic_type);
    if (base::reflection::IsPointerType(declared)) {
        s32 status = fn_71000f2444(context->target, declared, dynamic_type, true);
        if (status != 2) {
            if (status == 1) {
                status = fn_710000f850(self, base::reflection::PointeeType(context->target, declared), x2);
                if (status == 1)
                    status = base::reflection::EndPointer(context->target, declared);
            }
        } else {
            fn_7100010c60(self, dynamic_type);
        }
        return status != 0;
    }
    if (fn_71000f2af4(reinterpret_cast<UnkTypedRefWriter_ovb0243*>(context->target)))
        return ReadByClass(context->reader, context->target);
    if (type) {
        if (base::reflection::IsClassType(type))
            return fn_7100010680(context, static_cast<const CClass*>(type));
        if (base::reflection::IsCollectionType(type))
            return fn_71000108f0(self, reinterpret_cast<UnkReadFrame_0108f0*>(const_cast<CType*>(type)));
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
