// Unit 94: stores a field's value into the entry the value builder keeps for its type, running the
// field's element-deserialization hook when the class has one. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkApplyAttrString {
    char* text;
    u32 length;
};

struct UnkApplyArgs {
    UnkReflValue* values;
    u32 count;
    u32 capacity;
    u8 flag;
    u32 grow;
    void* allocator;
};

struct UnkApplyCall {
    virtual ~UnkApplyCall();
    virtual void Destroy();
};

struct UnkApplyField {
    u8 pad_0x0[0x10];
    const CType* type;
    u64 field_0x18;
    u8 pad_0x20[8];
    void* accessor;
};

struct UnkApplyFunctions {
    u8 pad_0x0[0x110];
    u8* functions;  // stride 0xb8
    u64* ids;
    u32 count;
};

struct UnkApplyFrame {
    u8 pad_0x0[8];
    UnkReflValue value;
    u8 pad_0x20[0x20];
    void* field_0x40;
    UnkReflValue* items;
    u32 item_count;
    u8 pad_0x54[0x2c];
    UnkApplyField* field;
    UnkApplyCall* call;
};

struct UnkApplyEntry {
    u8 pad_0x0[8];
    UnkReflValue value;
    u8 pad_0x20[0x58];
    UnkApplyCall* call;
};

struct UnkApplyFrame;
struct UnkApplyBuilder {
    u32 id;
    u32 count;
    struct Slot {
        UnkApplyFrame* frame;
        u8 pad_0x8[0xd0];
    } slots[1];
};

bool fn_71000e7354(UnkApplyField* field);
UnkApplyEntry* fn_71000f0f38(UnkApplyBuilder* self, const CType* type);
void fn_71000f3030(UnkApplyFrame* items, UnkReflValue* value);
UnkReflValue fn_71000e8044(UnkApplyField* field, const base::reflection::AttributeKey& key);
void fn_71000a1a24(UnkReflValue* out, UnkReflTypedPtr* obj, u32 a, u32 b);
void fn_7100095684(void* call, void* function, UnkReflValue* value, UnkApplyArgs* args, u32 flag);
bool fn_71000e750c(UnkApplyField* field);
bool fn_71000e74bc(UnkApplyField* field);
UnkReflTypedPtr fn_71000e76dc(UnkApplyField* field, UnkReflTypedPtr* obj);
UnkReflTypedPtr GetReflectedFieldTypedPtr(UnkApplyField* field, UnkReflTypedPtr* obj);

static inline void* ValueData(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || *reinterpret_cast<const u64*>(reinterpret_cast<const u8*>(v->type) + 0x18) >= 9)
        return v->data;
    return v;
}

bool fn_71000f0ad8(UnkApplyBuilder* self, UnkApplyFunctions* functions, UnkApplyField* field) {
    if (!fn_71000e7354(field))
        return false;
    UnkApplyFrame* frame = self->slots[self->count - 1].frame;
    frame->field = field;
    UnkApplyEntry* entry = fn_71000f0f38(self, field->type);
    reinterpret_cast<UnkApplyFrame**>(entry)[4] = frame;

    UnkReflTypedPtr typed;
    if (frame->value.type) {
        typed.type = reinterpret_cast<char*>(const_cast<CType*>(frame->value.type));
        typed.ptr = ValueData(&frame->value);
    } else if (frame->field_0x40) {
        UnkReflValue fresh;
        fn_71000a2014(&fresh, field->type);
        fn_71000f3030(frame, &fresh);
        fn_71000a1c60(&fresh);
        UnkReflValue* last = &frame->items[frame->item_count - 1];
        const void* data = ValueData(last);
        fn_71000a1c60(&entry->value);
        fn_71000a18d4(&entry->value, last->type, data, true);
        return true;
    } else {
        typed.type = nullptr;
        typed.ptr = nullptr;
    }

    UnkReflValue hook = fn_71000e8044(field, base::reflection::attr::AfterElementDeserialization());
    if (hook.type) {
        UnkApplyAttrString* name = static_cast<UnkApplyAttrString*>(ValueData(&hook));
        if (name->length && StringBuffer_Differs(name->text, g_empty_text)) {
            base::global::CStrId id;
            CStrId_ConstructFromRntString(&id, *reinterpret_cast<base::global::CRntString*>(name), true);
            u32 index = 0;
            while (index < functions->count && functions->ids[index] != *reinterpret_cast<u64*>(&id))
                ++index;
            UnkReflValue arg;
            fn_71000a1a24(&arg, &typed, 1, 2);
            UnkApplyArgs args = {nullptr, 0, 0xa, 1, 0xf, GetDefaultAllocator()};
            void* call = operator new(0x128);
            fn_7100095684(call, functions->functions + index * 0xb8, &arg, &args, 1);
            UnkApplyCall* old = frame->call;
            frame->call = static_cast<UnkApplyCall*>(call);
            if (old)
                old->Destroy();
            for (u32 i = 0; i < args.count; ++i)
                fn_71000a1c60(&args.values[i]);
            fn_71000a1c60(&arg);
            entry->call = frame->call;
        }
    }

    UnkReflValue result;
    if (field->accessor || fn_71000e74bc(field)) {
        if (field->accessor && !field->field_0x18 && !fn_71000e750c(field)) {
            fn_71000a2014(&entry->value, field->type);
        } else {
            UnkReflTypedPtr read = fn_71000e76dc(field, &typed);
            fn_71000a1c60(&entry->value);
            fn_71000a18d4(&entry->value, reinterpret_cast<const CType*>(read.type), ValueData(reinterpret_cast<UnkReflValue*>(&read)), false);
        }
    } else {
        UnkReflTypedPtr inner = GetReflectedFieldTypedPtr(field, &typed);
        fn_71000a1c60(&entry->value);
        fn_71000a18d4(&entry->value, reinterpret_cast<const CType*>(inner.type), inner.ptr, true);
    }
    fn_71000a1c60(&hook);
    return true;
}
