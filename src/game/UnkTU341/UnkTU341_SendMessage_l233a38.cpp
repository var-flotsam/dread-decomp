// Unit 341 (CActor): hands a message to the actor's components: to all of them when it names none, else to
// the named one, by calling its reflected function of that name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/UnkHashStream.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/ComponentMessage.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CStrId;
using unk_static_init::UnkEnumType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkEnumType* fn_710009d884();  // base::reflection::refl_GetType<base::reflection::CTypedValue>
extern u8 g_unk_7101d58bd0[];  // the message stream's type descriptor

// A component, as a reflected object that also handles messages (vf_0xc8).
struct UnkComponent_l233a38 {
    virtual const base::reflection::CClass* vf_0x0() const;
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
    virtual void vf_0xc8(ComponentMessage* message);
};

// Values and their string-id keys side by side.
template <class V>
struct UnkKeyedArray_l233a38 {
    V* values;
    CStrId* keys;
    u32 count;

    V* End() { return &values[count]; }
    V* Find(const CStrId& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return End();
    }
};

// The actor's components by name.
struct UnkActor_l233a38 {
    u8 pad_0x0[0xa0];
    UnkKeyedArray_l233a38<UnkComponent_l233a38*> components;  // 0xa0
};

// The arguments of a reflected function call.
struct UnkArgs_l233a38 {
    const UnkReflValue* data;
    u64 count;
};

// A value a reflected function returns, destroyed with it.
struct UnkReturned_l233a38 : UnkReflValue {
    ~UnkReturned_l233a38() { fn_71000a1c60(this); }
};

// A reflected function.
struct UnkFunction_l233a38 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkReturned_l233a38 vf_0x10(UnkReflTypedPtr* target, const UnkArgs_l233a38* args, bool flag);
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual UnkKeyedArray_l233a38<UnkReflValue>* vf_0x40();
    u8 pad_0x8[0x8];
    u32 param_count;  // 0x10
};

// Up to two argument values built in place.
struct UnkArgList_l233a38 {
    u32 count = 0;
    u8 storage[2 * sizeof(UnkReflValue)];

    UnkReflValue* At(u32 i) { return reinterpret_cast<UnkReflValue*>(storage) + i; }
    void Push(const UnkReflValue& value) {
        fn_71000a179c(At(count), &value);
        ++count;
    }
    ~UnkArgList_l233a38() {
        for (u32 i = 0; i < count; ++i)
            fn_71000a1c60(At(i));
    }
};

void fn_7100233a38(void* object, ComponentMessage* message) {
    UnkActor_l233a38* actor = static_cast<UnkActor_l233a38*>(object);
    UnkKeyedArray_l233a38<UnkComponent_l233a38*>& components = actor->components;

    if (message->component.data == &g_string_pool->empty) {
        for (UnkComponent_l233a38 **it = components.values, **end = it + components.count; it != end; ++it)
            if (*it)
                (*it)->vf_0xc8(message);
        return;
    }

    UnkComponent_l233a38** it = components.Find(message->component);
    if (it == components.End())
        return;
    UnkComponent_l233a38* component = *it;
    if (!component || !fn_710009d50c(component->vf_0x0(), fn_71010c23d0()))
        return;

    UnkReflTypedPtr target;
    target.type = fn_710009dcd8(const_cast<char*>(reinterpret_cast<const char*>(component->vf_0x0())), component);
    target.ptr = component;
    const CStrId& name = message->function;
    char* cls = target.type && fn_710009d50c(reinterpret_cast<ReflectedObject*>(target.type)->refl_GetDynamicClass(),
                                            fn_7100096100())
                    ? target.type
                    : nullptr;
    UnkFunction_l233a38* function = static_cast<UnkFunction_l233a38*>(fn_71000978e4(cls, &name));
    if (!function) {
        component->vf_0xc8(message);
        return;
    }

    u32 param_count = function->param_count;
    UnkReflValue result = base::reflection::refl_EmptyValue();

    static const CStrId s_packed_params("RntFilePackedParams", true);
    UnkKeyedArray_l233a38<UnkReflValue>* attributes = function->vf_0x40();
    if (attributes->Find(s_packed_params) != attributes->End()) {
        // The function takes the message's stream and the result value.
        UnkArgList_l233a38 list;
        {
            UnkReflValue value;
            value.data = nullptr;
            value.type = nullptr;
            value.alloc_flags = 2;
            fn_71000a18d4(&value, reinterpret_cast<const CType*>(g_unk_7101d58bd0), &message->stream, true);
            list.Push(value);
            fn_71000a1c60(&value);
        }
        {
            const CType* type = reinterpret_cast<const CType*>(fn_710009d884());
            UnkReflValue value;
            value.data = nullptr;
            value.type = nullptr;
            value.alloc_flags = 2;
            fn_71000a18d4(&value, type, &result, true);
            list.Push(value);
            fn_71000a1c60(&value);
        }

        UnkArgs_l233a38 args = {list.At(0), list.count};
        if (args.count >= param_count) {
            function->vf_0x10(&target, &args, false);
        }
    } else {
        // The stream is rewound and the message's arguments are passed as they are.
        CRntFile_Seek(&message->stream, fn_710007c1a4(&message->stream), 0);
        UnkArgs_l233a38 args = {message->args.data, message->args.count};
        if (args.count >= param_count) {
            UnkReturned_l233a38 returned = function->vf_0x10(&target, &args, false);
            fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(&result),
                          reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&returned));
        }
    }
    fn_71000a1c60(&result);
}
