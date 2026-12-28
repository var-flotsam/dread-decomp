// Unit 2620 (tools/tu_map.py): reads one value of a reflected type from the reader into the read target: a
// pointer's object, a class's fields, a collection's elements or a plain value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReadTypedValue.h"
#include "game/UnkTU2620.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::UnkTypedRef;

struct UnkReadArg_b0249;
struct UnkReadFrame_0108f0;
bool fn_7100fc29e8(void* reader, u32 flags, UnkReadArg_b0249* arg, const base::global::CStrId* name);
s32 fn_7100fc2d40(UnkObjectParseContext* self, const CClass* cls);
s32 fn_7100fc2fb0(UnkObjectParseContext* self, UnkReadFrame_0108f0* frame);
void fn_7100fc3320(const UnkParseContext* ctx, const CType* type);

static inline bool ReadInto(void* reader, UnkTypedRef* ref) {
    return fn_7100fc29e8(reader, 2, reinterpret_cast<UnkReadArg_b0249*>(ref), &base::global::CStrId::Empty());
}

s32 fn_7100fc2700(UnkParseContext* self, const CType* declared, void* x2) {
    UnkObjectParseContext* context = reinterpret_cast<UnkObjectParseContext*>(self);
    const CType* dynamic_type = static_cast<const CType*>(x2);
    const CType* type = base::reflection::SerializedType(declared, dynamic_type);
    if (base::reflection::IsPointerType(declared)) {
        s32 status = fn_71000f2444(context->target, declared, dynamic_type, true);
        if (status != 2) {
            if (status == 1) {
                status = fn_7100fc2700(self, base::reflection::PointeeType(context->target, declared), x2);
                if (status == 1)
                    status = base::reflection::EndPointer(context->target, declared);
            }
        } else {
            fn_7100fc3320(self, dynamic_type);
        }
        return status != 0;
    }
    if (type) {
        if (base::reflection::IsClassType(type))
            return fn_7100fc2d40(context, static_cast<const CClass*>(type));
        if (base::reflection::IsCollectionType(type))
            return fn_7100fc2fb0(context, reinterpret_cast<UnkReadFrame_0108f0*>(const_cast<CType*>(type)));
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
