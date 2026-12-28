// Unit 2742 (CCharClassComponent's unit): reads one of a character class component's functions
// (game/ComponentFunction.h) from the class file: its name, its two flags and its parameters, then builds the
// message it sends: one argument per parameter that is not a reference, and a copy of the parameter stream.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkHashStream.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/ComponentFunction.h"
#include "game/PropertyBag.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::CTypedValue;

const base::reflection::CType& fn_7100007f84();  // CRntString's type
const CType* fn_7100094cf0(u32 id);
bool fn_71011adbb8(PropertyBag* params, CRntFile* file, bool flag);

// The kind letters of a parameter that the reader treats apart.
enum : u32 {
    kKindReference = 'c',
    kKindString = 's',
};

// A typed value that copies and destroys what it holds.
struct UnkArgument_l1ad60c : CTypedValue {
    // A copy of a string.
    explicit UnkArgument_l1ad60c(const CRntString& text) { Set(&fn_7100007f84(), &text, false); }
    // A reference to a value of `value_type`.
    UnkArgument_l1ad60c(const CType* value_type, const void* value) { Set(value_type, value, true); }
    UnkArgument_l1ad60c(const UnkArgument_l1ad60c& other) { fn_71000a179c(this, &other); }
    ~UnkArgument_l1ad60c() { fn_71000a1c60(this); }

private:
    void Set(const CType* value_type, const void* value, bool by_ref) {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        fn_71000a18d4(this, value_type, value, by_ref);
    }
};

// Appends a copy of an argument; grows the array like CRntVector::PushBackCopy (including its hang).
static inline void AddArgument(CRntVector<UnkArgument_l1ad60c>& args, const UnkArgument_l1ad60c& argument) {
    u32 n = args.count;
    u32 capacity = args.capacity;
    if (capacity <= n && args.step != 0)
        capacity = args.GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    args.Reserve(capacity);
    new (&args.data[args.count]) UnkArgument_l1ad60c(argument);
    ++args.count;
}

// Reads the parameters into a new bag.
static inline PropertyBag* ReadParams(CRntFile* file) {
    PropertyBag* params = new (AllocateObject(sizeof(PropertyBag), 5)) PropertyBag;
    fn_71011adbb8(params, file, false);
    return params;
}

// Copies the contents of `other` to `self` and rewinds it.
static inline void CopyStream(const CRntFile* other, CRntFile* self) {
    if (self == other)
        return;
    fn_710007c144(self);
    CRntFile_Allocate(self, other->size);
    __builtin_memcpy(self->data, other->data, other->size);
    self->size = other->size;
    CRntFile_Seek(self, 0, 0);
}

void fn_71011ad60c(ComponentFunction* self, void* context, CRntFile* file) {
    const char* name;
    CRntFile_ReadCString(file, &name);
    CRntFile_Read(file, &self->not_on_reset, 1, 1);
    CRntFile_Read(file, &self->not_on_create, 1, 1);
    self->name.ReleaseAndTake(CStrId(name, true));
    self->params = ReadParams(file);

    ComponentMessage& message = self->message;
    message.component = *static_cast<const CStrId*>(context);
    message.function = self->name;
    message.source = self;
    self->stream_start = 0;
    message.set = true;
    CopyStream(&self->params->stream, &message.stream);

    CRntVector<UnkArgument_l1ad60c>& args = reinterpret_cast<CRntVector<UnkArgument_l1ad60c>&>(message.args);
    args.Reserve(self->params->records.count);
    PropertyBag* params = self->params;
    for (PropertyRecord* it = params->records.begin(); it != params->records.end(); ++it) {
        if (it->kind == kKindReference)
            continue;
        if (it->kind == kKindString) {
            AddArgument(args, UnkArgument_l1ad60c(
                                  CRntString(reinterpret_cast<const char*>(message.stream.data + it->position))));
        } else if (const CType* type = fn_7100094cf0(it->kind)) {
            AddArgument(args, UnkArgument_l1ad60c(type, message.stream.data + it->position));
        }
    }
}
