// Unit 2661 (CCutscene::CTunableCutscene): when the entry's key is the given one and the source's char
// class has a name, stores the source's string id into the entry and creates the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkNamedEntry_l0662f0 {
    u8 pad_0x0[0x10];
    u64 key;  // 0x10
    CStrId name;  // 0x18
};

struct UnkNamedHolder_l0662f0 {
    u8 pad_0x0[0x10];
    UnkNamedEntry_l0662f0* entry;  // 0x10
    u8 pad_0x18[0x8];
    void* object;  // 0x20
};

struct UnkNameSource_l0662f0 {
    u8 pad_0x0[0x28];
    ReflectedObject* char_class;  // 0x28
    u8 pad_0x30_[0x0];
    CStrId name;  // 0x30
};

struct UnkCharClassObj_l0662f0 {
    u8 pad_0x0[0x98];
    CStrId field_0x98;
};

void* fn_7101066438(UnkNamedHolder_l0662f0* self);

bool fn_71010662f0(UnkNamedHolder_l0662f0* self, UnkNameSource_l0662f0* src, const u64* key) {
    bool done = false;
    if (self->entry->key == *key) {
        ReflectedObject* obj = src->char_class;
        UnkCharClassObj_l0662f0* cc =
            fn_710009d50c(obj->refl_GetDynamicClass(), fn_71011abbd4())
                ? reinterpret_cast<UnkCharClassObj_l0662f0*>(obj)
                : nullptr;
        CStrId id(cc->field_0x98);
        if (id.data != &g_string_pool->empty) {
            self->entry->name = src->name;
            self->object = fn_7101066438(self);
            done = true;
        }
    }
    return done;
}
