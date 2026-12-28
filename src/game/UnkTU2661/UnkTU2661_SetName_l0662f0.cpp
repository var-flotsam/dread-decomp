// Unit 2661 (CCutscene::CTunableCutscene): when the entry's key is the given one and the source's char
// class has a name, stores the source's string id into the entry and creates the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

// As src/game/UnkTU2661/fn_7101066438.cpp declares it.
struct UnkCutsceneEntry_b0181;
void* fn_7101066438(UnkCutsceneEntry_b0181* entry);

struct UnkNamedEntry_l0662f0 {
    u8 pad_0x0[0x10];
    CStrId key;  // 0x10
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
    CStrId name;  // 0x30
};

struct UnkCharClassObj_l0662f0 {
    u8 pad_0x0[0x98];
    CStrId field_0x98;
};

static inline UnkCharClassObj_l0662f0* CharClass(ReflectedObject* obj) {
    return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71011abbd4())
               ? reinterpret_cast<UnkCharClassObj_l0662f0*>(obj)
               : nullptr;
}

bool fn_71010662f0(UnkNamedHolder_l0662f0* self, UnkNameSource_l0662f0* src, const CStrId& key) {
    if (self->entry->key.data != key.data)
        return false;
    CStrId id(CharClass(src->char_class)->field_0x98);
    if (id.data == &g_string_pool->empty)
        return false;
    self->entry->name = src->name;
    self->object = fn_7101066438(reinterpret_cast<UnkCutsceneEntry_b0181*>(self));
    return true;
}
