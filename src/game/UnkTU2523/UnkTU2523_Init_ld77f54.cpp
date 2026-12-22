// Unit 2523 (CEntity's unit): an entity's initialisation. Takes the source's flags, copies the character
// class's values and keeps a copy of every sound path the sound system takes. Names and layouts are placeholders.
#include <new>

#include "base/UnkLinkedList.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::reflection::ReflectedObject;

// As src/game/UnkTU341/UnkTU341_Actor_ovb0226.cpp defines them.
struct UnkActor_7100232160;
struct UnkSource_7100232160;
bool fn_7100232160(UnkActor_7100232160* self, const UnkSource_7100232160* other);
void fn_71002337c4(UnkActor_7100232160* self, bool flag);

// A sound path the character class lists.
struct UnkPathNode_CEntity_2 {
    CFilePathStrId path;
    UnkPathNode_CEntity_2* next;
};

// The character class's members read here.
struct UnkCharClass_ld77f54 {
    u8 pad_0x0[0x110];
    UnkPathNode_CEntity_2* paths;  // 0x110
    u8 pad_0x118[0x13c - 0x118];
    u32 field_0x13c;
    u32 field_0x140;
    u32 field_0x144;
    u32 field_0x148;
    struct __attribute__((packed)) Pair {
        u64 a;
        u32 b;
    };
    Pair field_0x14c;  // 0x14c
    u32 field_0x158;
};
static_assert(__builtin_offsetof(UnkCharClass_ld77f54, field_0x158) == 0x158, "layout");

struct UnkSource_ld77f54 {
    u8 pad_0x0[0x10];
    bool field_0x10;
    bool field_0x11;
};

struct UnkEntity_ld77f54 {
    u8 pad_0x0[0x28];
    ReflectedObject* def;  // 0x28
    u8 pad_0x30[0x94 - 0x30];
    u32 field_0x94;
    u32 field_0x98;
    u32 field_0x9c;
    u8 pad_0xa0[0x350 - 0xa0];
    base::UnkLinkedList<UnkPathNode_CEntity_2> paths;  // 0x350
    u8 pad_0x378[0x37c - 0x378];
    u32 field_0x37c;
    u32 field_0x380;
    u32 field_0x384;
    UnkCharClass_ld77f54::Pair field_0x388;
    u32 field_0x394;
    u8 pad_0x398[0x3d0 - 0x398];
    bool field_0x3d0;
};
static_assert(__builtin_offsetof(UnkEntity_ld77f54, paths) == 0x350, "layout");
static_assert(__builtin_offsetof(UnkEntity_ld77f54, field_0x3d0) == 0x3d0, "layout");

static inline UnkCharClass_ld77f54* AsCharClass(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(),
                         reinterpret_cast<const base::reflection::CType*>(fn_71011abbd4()))
               ? reinterpret_cast<UnkCharClass_ld77f54*>(object)
               : nullptr;
}

// fn_710010808c, which base/snd/CSoundSystem.h declares void: the original reads its result, whether
// the sound system took the path.
static inline bool TakePath(UnkPathNode_CEntity_2* node) {
    using TakeFn = bool (*)(UnkSoundMgr*, UnkPathNode_CEntity_2*);
    return reinterpret_cast<TakeFn>(fn_710010808c)(g_unk_7101d4d820, node);
}

bool fn_7100d77f54(UnkEntity_ld77f54* self, const UnkSource_ld77f54* source) {
    bool ok = fn_7100232160(reinterpret_cast<UnkActor_7100232160*>(self),
                            reinterpret_cast<const UnkSource_7100232160*>(source));
    if (ok) {
        fn_71002337c4(reinterpret_cast<UnkActor_7100232160*>(self), source->field_0x10);
        self->field_0x3d0 = source->field_0x11;
        if (UnkCharClass_ld77f54* cls = AsCharClass(self->def)) {
            self->field_0x37c = cls->field_0x13c;
            self->field_0x380 = cls->field_0x140;
            self->field_0x384 = cls->field_0x148;
            u64 pair_a = cls->field_0x14c.a;
            u32 pair_b = cls->field_0x14c.b;
            self->field_0x388.a = pair_a;
            self->field_0x388.b = pair_b;
            self->field_0x394 = cls->field_0x158;
            u32 v = cls->field_0x144;
            self->field_0x94 = v;
            self->field_0x98 = v;
            self->field_0x9c = v;
        }
        for (UnkPathNode_CEntity_2* node = AsCharClass(self->def)->paths; node; node = node->next) {
            if (!TakePath(node))
                continue;
            void* mem = self->paths.allocator->Allocate(sizeof(UnkPathNode_CEntity_2), 8, self->paths.flags);
            if (mem)
                self->paths.PushBackTailFirst(new (mem) UnkPathNode_CEntity_2{node->path, nullptr});
        }
    }
    return ok;
}
