// Unit 94 (base::serialization::CTypedRefWriter's unit, see src/base/serialization/CTypedRefWriter.cpp): two
// queries on the writer's context stack (a count and entries of 0xd8 bytes, each a context in use or
// storage for one held in place, with the type of what the storage holds).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkHeldType_f29a0.h"
#include "game/UnkTU94.h"
#include "game/UnkTypedRefEntry_f29a0.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::AttributeKey;
using base::reflection::UnkReflValue;

struct UnkTypedRefWriter_ovb0243;
bool fn_71000f07fc(UnkTypedRefWriter_ovb0243* self);

static_assert(sizeof(UnkTypedRefEntry_f29a0) == 0xd8, "entry layout");

struct UnkTypedRefWriter_ovb0243 {
    u32 field_0x0;
    u32 count;
    alignas(8) u8 storage[sizeof(UnkTypedRefEntry_f29a0)];

    UnkTypedRefEntry_f29a0* entries() { return reinterpret_cast<UnkTypedRefEntry_f29a0*>(storage); }
};

bool fn_71000f29a0(UnkTypedRefWriter_ovb0243* self) {
    u32 count = self->count - 1;
    if (count < self->count) {
        for (u64 i = count; i < self->count; ++i) {
            UnkTypedRefEntry_f29a0& entry = self->entries()[i];
            if (entry.storage_type) {
                entry.storage_type->destroy(entry.storage);
                entry.storage_type = nullptr;
            }
        }
    } else {
        for (u64 i = self->count; i < count; ++i) {
            self->entries()[i].context = nullptr;
            self->entries()[i].storage_type = nullptr;
        }
    }
    self->count = count;
    fn_71000f07fc(self);
    return true;
}

// The class descriptor of SBaseContext (src/game_s1/fn_71000f3150.cpp builds it).
struct UnkReflType;

// What a context held in place keeps at +0x20 of its storage: an object whose +0x80 is a class
// descriptor with attributes.
struct UnkBaseContext_f2af4 {
    u8 pad_0x0[0x20];
    struct Source {
        u8 pad_0x0[0x80];
        void* field_0x80;
    }* source;  // 0x20
};

UnkReflValue fn_71000e8044(void* cls, const AttributeKey& key);

// Whether the class of the innermost context's source has the attribute "bBinaryDumpable" set.
bool fn_71000f2af4(UnkTypedRefWriter_ovb0243* self) {
    u8 result = 0;
    if (u32 count = self->count) {
        u32 top = count - 1;
        UnkTypedRefEntry_f29a0& entry = self->entries()[top];
        if (fn_710009d50c(reinterpret_cast<const CType*>(entry.storage_type),
                          reinterpret_cast<const CType*>(&g_unk_7101d67d80))) {
            auto* context = reinterpret_cast<UnkBaseContext_f2af4*>(entry.storage);
            if (context->source) {
                UnkReflValue value = fn_71000e8044(context->source->field_0x80, base::reflection::attr::bBinaryDumpable());
                if (value.type) {
                    if (fn_710009d50c(value.type, base::reflection::ValueType<bool>())) {
                        void* address = value.by_reference == 1 || value.type->m_size > 8
                                            ? value.data
                                            : &value;
                        result = *static_cast<u8*>(address);
                    }
                }
                fn_71000a1c60(&value);
            }
        }
    }
    return result != 0;
}
