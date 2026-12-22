// Unit 2661 (CCutscene::CTunableCutscene by reflection): builds a cutscene actor's holder. It loads the
// actor's lights definition (cutscenes/<cutscene>/actors/<actor>/lights.bldef) into the lighting component
// of the actor's character class, then creates the actor's entity from that class. Names and layouts are
// placeholders.
#include "base/UnkRegistry.h"
#include "base/UnkTunableLine.h"
#include "base/animation/CAnimationResource.h"
#include "base/core/CAsset.h"
#include "base/file/IDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU112.h"
#include "game/UnkTU2661.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU57.h"
#include "game/UnkTU63.h"
#include "types.h"

#include <stdio.h>

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

// A zero whose constructor isn't constexpr, so the static is guarded.
struct UnkQueryZero_l01a39c {
    u32 value;
    UnkQueryZero_l01a39c() : value(0) {}
};

inline const UnkQueryZero_l01a39c& UnkQueryZero() {
    static UnkQueryZero_l01a39c s_value asm("g_unk_7101d4e560");
    return s_value;
}

// The complement of that zero's low five bits.
inline u32 UnkQueryDefaultMask() {
    static u32 s_mask asm("g_unk_7101d4e550") = ~UnkQueryZero().value & 0x1f;
    return s_mask;
}

// What the registry's lookup (vf_0x20) fills in.
struct UnkRegistryLookup_l0774b0 {
    bool found;
    u32 field_0x4;
    u64 size;  // 0x8
    u8 unk_0x10[0x20];
};

// The registry's namer (at +0x58 of the registry): vf_0x18 gives the id the entries go by.
struct UnkRegistryNamer_l065c4c;
struct UnkRegistryNamerVtable_l065c4c {
    void* slots[3];
    const CStrId* (*name)(UnkRegistryNamer_l065c4c* self);
};
struct UnkRegistryNamer_l065c4c {
    const UnkRegistryNamerVtable_l065c4c* vtable;
};

// The registry's entry: vf_0x38 finds a file path, filling in the result.
struct UnkRegistryEntry_l065c4c;
struct UnkRegistryEntryVtable_l065c4c {
    void* slots[7];
    void (*find)(UnkRegistryEntry_l065c4c* self, const CFilePathStrId* path, UnkRegistryLookup_l0774b0* out,
                 const u32* flags);
};
struct UnkRegistryEntry_l065c4c {
    const UnkRegistryEntryVtable_l065c4c* vtable;
};

// A counted reference to an actor definition (returned in memory: it has a destructor).
struct UnkRef_caed8 {
    base::core::CAsset* def;
    ~UnkRef_caed8() {
        if (def && --def->ref_count == 0)
            fn_710001737c(def);
    }
};

struct UnkActorDefEntry_A1b71;
struct UnkActorDef_A1b71;
struct UnkAnimTreeNode_ovb0097;
struct UnkAnimComponent_617c;
struct UnkAnimFactory_l065c4c;

UnkActorDefEntry_A1b71* CActorDef_FindComponentByType(const UnkActorDef_A1b71* self, const char* name);
// The creation flags, passed by value (the caller's copy goes by address: the class is not trivially copyable).
struct UnkCreateFlags_l065c4c {
    u32 bits;
    explicit UnkCreateFlags_l065c4c(u32 value) : bits(value) {}
    UnkCreateFlags_l065c4c(const UnkCreateFlags_l065c4c& other) : bits(other.bits) {}
};
bool fn_710117617c(UnkAnimComponent_617c* self, void* factory);
void fn_71002d589c(UnkAnimTreeNode_ovb0097* self, void* entity);
void fn_71002df844(UnkAnimTreeNode_ovb0097* self);
extern UnkAnimFactory_l065c4c g_unk_7172a0ae48;
// The actor factory's create call as made here: the flags go by value (a temporary).
using CreateActor_l065c4c = ReflectedObject* (*)(UnkActorDefFactory*, const CRntString*, base::core::CAsset*,
                                                 UnkCreateFlags_l065c4c, void*);

// The lighting component of a character class: the lights definition's path at +0x58.
struct UnkLightingComponent_l065c4c : ReflectedObject {
    u8 pad_0x8[0x50];
    CFilePathStrId lights_path;  // 0x58
};
static_assert(__builtin_offsetof(UnkLightingComponent_l065c4c, lights_path) == 0x58, "layout");

struct UnkAnimation_l065c4c {
    u8 pad_0x0[0x40];
    UnkAnimTreeNode_ovb0097* tree;  // 0x40
};

struct UnkHolder_b0181;
struct UnkActorLights_l065c4c;

struct UnkEntity_l065c4c : ReflectedObject {
    u8 pad_0x8[0xc0];
    UnkActorLights_l065c4c* holder;  // 0xc8
    u8 pad_0xd0[0x150];
    UnkAnimation_l065c4c* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkEntity_l065c4c, holder) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkEntity_l065c4c, animation) == 0x220, "layout");

// The cutscene's actor entry: its name and its character class's path.
struct UnkActorEntry_l065c4c {
    CStrId name;
    CFilePathStrId char_class_path;  // 0x8
};

// The cutscene (only its name is read).
struct UnkCutsceneInfo_l065c4c {
    u8 pad_0x0[0x18];
    CStrId name;  // 0x18
};

struct UnkActorLights_l065c4c {
    void* vtable;
    bool field_0x8;
    UnkActorEntry_l065c4c* actor;  // 0x10
    UnkEntity_l065c4c* entity;     // 0x18
    u8 state[11];                  // 0x20
};

// The id's string, counting the read.
inline const CRntString* CountedString(const CStrId& id) {
    ++id.data->reads;
    return &id.data->string;
}

// The string's text, or the empty text for none.
inline const char* TextOf(const CRntString& str) {
    return str.data ? str.data : g_empty_text;
}

template <const base::reflection::CClass* (*GetClass)(), class T>
inline bool IsKindOf(const T* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), GetClass());
}

// The definition when it is a character class, else null.
inline base::core::CAsset* AsCharClass(base::core::CAsset* def) {
    return def && IsKindOf<fn_71011abbd4>(def) ? def : nullptr;
}

void fn_7101065c4c(UnkHolder_b0181* slot, void* a, void* b) {
    UnkActorLights_l065c4c* self = reinterpret_cast<UnkActorLights_l065c4c*>(slot);
    UnkActorEntry_l065c4c* actor = static_cast<UnkActorEntry_l065c4c*>(a);
    UnkCutsceneInfo_l065c4c* cutscene = static_cast<UnkCutsceneInfo_l065c4c*>(b);

    self->vtable = g_unk_7101cac988 + 2;
    self->field_0x8 = false;
    self->actor = actor;
    for (u8& s : self->state)
        s = 0;

    UnkRef_caed8 def = fn_71011934b0(g_unk_71726a0220,
        reinterpret_cast<UnkKey_caed8* const*>(&static_cast<const CFilePathStrId&>(CFilePathStrId(actor->char_class_path))));

    UnkLightingComponent_l065c4c* lighting = reinterpret_cast<UnkLightingComponent_l065c4c*>(
        CActorDef_FindComponentByType(reinterpret_cast<const UnkActorDef_A1b71*>(def.def), "CLightingComponent"));
    if (lighting && IsKindOf<fn_71008e6bd0>(lighting)) {
        // The actor's name without the cutscene's prefix.
        const CStrId& actor_name = self->actor->name;
        UnkTunableLine name;
        CRntString_AssignStrId(name.Str(), &actor_name);
        name = ReplaceAllSubstrings(name.Str(), TextOf(CRntString_ConcatCString(CountedString(cutscene->name), "_")),
                                    g_empty_text);
        char path_text[0x100];
        sprintf(path_text, "cutscenes/%s/actors/%s/lights.bldef", cutscene->name.Text(), name.CStr());
        CFilePathStrId path(path_text, true);

        UnkRegistry_0x70* reg = g_unk_7101d4b5a0;
        if (!reg) {
            reg = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
            fn_7100087388(reg);
            g_unk_7101d4b5a0 = reg;
        }
        UnkRegistryNamer_l065c4c* namer = reinterpret_cast<UnkRegistryNamer_l065c4c*>(reg->field_0x58);
        const CStrId* reg_name = namer ? namer->vtable->name(namer) : &g_unk_7101d592c8;
        UnkRegistryEntry_l065c4c* entry = static_cast<UnkRegistryEntry_l065c4c*>(fn_7100087740(reg, reg_name));
        UnkRegistryLookup_l0774b0 result;
        result.found = false;
        result.field_0x4 = 0;
        alignas(8) u32 flags = UnkQueryDefaultMask();
        entry->vtable->find(entry, &path, &result, &flags);
        if (result.found)
            lighting->lights_path = path;
    }

    UnkActorDefFactory* factory = g_unk_71726a0220;
    const CRntString* actor_string = CountedString(self->actor->name);
    base::core::CAsset* char_class = AsCharClass(def.def);
    ReflectedObject* created = reinterpret_cast<CreateActor_l065c4c>(&fn_7101193f88)(
        factory, actor_string, char_class, UnkCreateFlags_l065c4c(0x13c), nullptr);
    if (created && IsKindOf<fn_7100d70c20>(created)) {
        self->entity = static_cast<UnkEntity_l065c4c*>(created);
        if (UnkAnimation_l065c4c* animation = self->entity->animation) {
            fn_710117617c(reinterpret_cast<UnkAnimComponent_617c*>(animation), &g_unk_7172a0ae48);
            fn_71002d589c(animation->tree, self->entity);
            fn_71002df844(animation->tree);
        }
        self->entity->holder = self;
    } else {
        self->entity = nullptr;
    }
}
