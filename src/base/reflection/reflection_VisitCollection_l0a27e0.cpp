// Unit 82 (base::reflection): walks a reflected collection for a visitor. When the visitor walks
// the collection, an iterator runs from its begin to its end, handing each element, by its dynamic
// type, to that type's visit slot until one declines; the collection is reported last.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CCollectionType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkCollectionVisitor_l0a27e0;

// An element's type as the walk sees it: its visit slot.
struct UnkVisitedType_l0a27e0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual s32 Visit(UnkReflTypedPtr* value, UnkCollectionVisitor_l0a27e0* visitor);
};

struct UnkCollectionVisitor_l0a27e0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual s32 BeginCollection(UnkReflTypedPtr* collection);
    virtual void EndCollection(UnkReflTypedPtr* collection);
};

using IteratorFn = void (*)(void* collection, void* iterator);

// The type as a collection type, null when it is none.
static inline const CCollectionType* AsCollection(char* type) {
    auto* object = reinterpret_cast<ReflectedObject*>(type);
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71000986d0())
               ? reinterpret_cast<const CCollectionType*>(object)
               : nullptr;
}

// The value's address: through data when flagged or larger than 8 bytes, else in place.
static inline void* ValueData(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || v->type->m_size > 8)
        return v->data;
    return v;
}

// CPointerType as the reflected object it is (CClass.h leaves that base out of CType), as far as an iterator
// needs it.
struct UnkPointerType_l0a27e0 : ReflectedObject {
    u8 pad_0x8[0xe8];
    UnkReflTypedPtr (*m_get)(void*);  // 0xf0
    void* m_set;
    void (*m_increment)(void*);  // 0x100
};
static_assert(sizeof(UnkPointerType_l0a27e0) == 0x108, "UnkPointerType_l0a27e0 layout");

// A reflected iterator: a value of a pointer type and where it is.
struct UnkCollectionIter_l0a27e0 {
    const ReflectedObject* type;
    void* data;

    explicit UnkCollectionIter_l0a27e0(UnkReflValue* value)
        : type(reinterpret_cast<const ReflectedObject*>(value->type)), data(ValueData(value)) {}

    // The object it points to, with its type; empty when its type is no pointer type.
    inline UnkReflTypedPtr Get() const {
        const ReflectedObject* object = type;
        const UnkPointerType_l0a27e0* ptr_type =
            object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710009bedc())
                ? static_cast<const UnkPointerType_l0a27e0*>(object)
                : nullptr;
        if (ptr_type->m_get && object == ptr_type)
            return ptr_type->m_get(data);
        UnkReflTypedPtr none;
        none.ptr = nullptr;
        none.type = nullptr;
        return none;
    }

    // Moves it to the next element.
    inline void Advance() const {
        const ReflectedObject* object = type;
        const UnkPointerType_l0a27e0* ptr_type =
            object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710009bedc())
                ? static_cast<const UnkPointerType_l0a27e0*>(object)
                : nullptr;
        if (ptr_type->m_increment && object == ptr_type)
            ptr_type->m_increment(data);
    }
};

// Hands the element, by its dynamic type, to its type's visit slot.
static inline s32 VisitElement(UnkCollectionVisitor_l0a27e0* self, const UnkReflTypedPtr& element) {
    char* type = element.type;
    void* ptr = element.ptr;
    UnkReflTypedPtr typed;
    typed.type = fn_710009dcd8(type, ptr);
    typed.ptr = ptr;
    return reinterpret_cast<UnkVisitedType_l0a27e0*>(type)->Visit(&typed, self);
}

// Runs an iterator over the collection, visiting each element until one declines.
static inline void VisitElements(UnkCollectionVisitor_l0a27e0* self, const UnkReflTypedPtr& obj) {
    const CCollectionType* collection = AsCollection(obj.type);
    UnkReflValue begin = base::reflection::refl_EmptyValue();
    if (collection->m_iterator && collection->m_begin && obj.type == reinterpret_cast<const char*>(collection)) {
        fn_71000a2014(&begin, collection->m_iterator);
        reinterpret_cast<IteratorFn>(collection->m_begin)(obj.ptr, ValueData(&begin));
    }
    UnkCollectionIter_l0a27e0 it(&begin);
    UnkReflValue end = base::reflection::refl_EmptyValue();
    if (collection->m_iterator && collection->m_end && obj.type == reinterpret_cast<const char*>(collection)) {
        fn_71000a2014(&end, collection->m_iterator);
        reinterpret_cast<IteratorFn>(collection->m_end)(obj.ptr, ValueData(&end));
    }
    UnkReflTypedPtr last;
    fn_71000a1710(reinterpret_cast<UnkReflValueArg*>(&last), &end);
    while (!fn_71000a1ed4(reinterpret_cast<const UnkCompared_0x18*>(&begin),
                          reinterpret_cast<const UnkCompared_0x18*>(&end))) {
        s32 result = VisitElement(self, it.Get());
        it.Advance();
        if (result != 1)
            break;
    }
    fn_71000a1c60(&end);
    fn_71000a1c60(&begin);
}

bool fn_71000a27e0(UnkCollectionVisitor_l0a27e0* self, const UnkReflTypedPtr* in) {
    char* type = in->type;
    void* ptr = in->ptr;
    UnkReflTypedPtr obj;
    obj.type = fn_710009dcd8(type, ptr);
    obj.ptr = ptr;
    AsCollection(obj.type);
    if (self->BeginCollection(&obj) == 1)
        VisitElements(self, obj);
    self->EndCollection(&obj);
    return true;
}
