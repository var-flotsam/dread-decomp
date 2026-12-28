// CSpawnPointComponent's unit (tools/tu_map.py unit 2704): spawns the point's actor, tells the group and the
// actor's parts of it, and sometimes makes it come from an X cell (an X parasite that turns into it). Returns
// the actor, or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBlackboard.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDropComponent.h"
#include "game/CScenario.h"
#include "game/CSpawnPointComponent.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU127.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkXParasiteAI.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassDropComponent.h"
#include "types.h"

#include <cstdio>
#include <cstdlib>

using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::reflection::ReflectedObject;

struct UnkRefl_fn_71004daf78;
extern template base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_71004daf78>(void*);

extern CStrId g_unk_7172a086b0 __attribute__((visibility("hidden")));  // "xparasite"

// What the spawn point's owner and the group it belongs to share.
struct UnkSpawnOwner_l129b08 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x1a8 - 0x38];
    void* field_0x1a8;
};
static_assert(__builtin_offsetof(UnkSpawnOwner_l129b08, field_0x1a8) == 0x1a8, "placeholder layout");

// The spawn point's count of the actors it has made.
struct UnkSpawnCounter_l129b08 {
    u8 pad_0x0[0x388];
    s32 generated;  // 0x388
};

// The names a spawn goes by. The group and the script can change them, or call the spawn off.
struct UnkSpawnNames_l129b08 {
    StringPoolEntry* group;
    StringPoolEntry* owner;
    StringPoolEntry* actor;
    StringPoolEntry* definition;
    bool valid;         // 0x20

    UnkSpawnNames_l129b08(const CStrId& owner, const CStrId& group, const CStrId& actor, const CStrId& definition);
    ~UnkSpawnNames_l129b08();  // fn_710112b684
};

struct UnkDropRecord_l129b08 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkModelHolder_l129b08 {
    u8 pad_0x0[0x50];
    UnkAnimEffect* effect;  // 0x50
};

struct UnkSpawnedAI_l129b08 {
    void** vtable;
    void vf_0x508() { reinterpret_cast<void (*)(UnkSpawnedAI_l129b08*)>(vtable[0x508 / 8])(this); }
};

// How the factory treats the actor: passed by value, through a copy.
struct UnkSpawnFlags_l129b08 {
    u32 bits;

    explicit UnkSpawnFlags_l129b08(u32 bits) : bits(bits) {}
    UnkSpawnFlags_l129b08(const UnkSpawnFlags_l129b08& other) : bits(other.bits) {}
};

struct UnkRefPtr_b50;
void fn_7101126d28(CSpawnPointComponent* self, UnkSpawnNames_l129b08* names);
void fn_710112b0c0(CSpawnPointComponent* self, UnkActor* actor);
void AssignWeakHandleAt0x398(void* actor, void* self);
void CSpawnPointComponent_OnEntityGenerated(CSpawnPointComponent* self, void* actor);
void fn_71006eba00(UnkXParasiteAI* self, u32 value, bool flag);
void fn_71006eb700(char* owner, const UnkRefPtr_b50& value);
s32 fn_71007c43b4(const char* text);

inline UnkSpawnNames_l129b08::UnkSpawnNames_l129b08(const CStrId& owner_name, const CStrId& group_name,
                                                    const CStrId& actor_name, const CStrId& definition_name) {
    group = group_name.data;
    StringPoolEntry* empty = &g_string_pool->empty;
    if (empty != group)
        ++group->ref_count;
    owner = owner_name.data;
    if (empty != owner)
        ++owner->ref_count;
    actor = actor_name.data;
    if (empty != actor)
        ++actor->ref_count;
    definition = definition_name.data;
    if (empty != definition)
        ++definition->ref_count;
}

static inline bool IsEntity(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20());
}

// Asks the actor factory (fn_710119438c) for the actor `id` names. The factory takes the flags by value.
static inline ReflectedObject* CreateActor(UnkActorDefFactory* factory, CStrId& id, UnkSpawnFlags_l129b08 flags,
                                           void* extra) {
    using Create = ReflectedObject* (*)(UnkActorDefFactory*, const CRntString&, CStrId*, UnkSpawnFlags_l129b08, void*);
    ++id.data->reads;
    return reinterpret_cast<Create>(fn_710119438c)(factory, id.data->string, &id, flags, extra);
}

static inline UnkActor* AsEntity(ReflectedObject* object) {
    return object && IsEntity(object) ? reinterpret_cast<UnkActor*>(object) : nullptr;
}

// The object the first actor blueprint holds, or null.
static inline void* FirstBlueprint(CSpawnPointComponent* self) {
    if (self->voActorBlueprint.count) {
        base::reflection::UnkReflValue* value = &self->voActorBlueprint.data->value;
        if (value->type)
            return value->by_reference == 1 || value->type->m_size > 8 ? value->data : value;
    }
    return nullptr;
}

static inline CCharClassDropComponent* DropComponent(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71007be344())
               ? reinterpret_cast<CCharClassDropComponent*>(object)
               : nullptr;
}

// The item's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

static inline void GetBool(CBlackboard* set, const CStrId& section, const CGameBBPropID& name, bool* out) {
    if (CBlackboard::CSection* s = fn_7101047270(set, section))
        fn_710006d11c(s, &name.id, out);
}

static inline f32 Random01() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }

static inline bool Chance(const f32& probability) {
    f32 roll = Random01();
    return probability > roll;
}

UnkObj_7101129240* fn_7101129b08(UnkObj_7101129240* component, bool flag) {
    CSpawnPointComponent* self = reinterpret_cast<CSpawnPointComponent*>(component);
    self->ResolveField0x60();
    UnkSpawnOwner_l129b08* group = reinterpret_cast<UnkSpawnOwner_l129b08*>(self->field_0x60.Target());

    char text[0x200];
    sprintf(text, "%s_%s", self->Owner<UnkSpawnOwner_l129b08>()->name.Text(), self->field_0x48.Text());
    CStrId name(text, true);
    UnkSpawnNames_l129b08 names(self->Owner<UnkSpawnOwner_l129b08>()->name, group ? group->name : CStrId::Empty(),
                                name, self->field_0x48);
    names.valid = true;
    fn_7101126d28(self, &names);

    UnkActor* actor = nullptr;
    if (names.valid) {
        void* blueprint = FirstBlueprint(self);
        actor = AsEntity(CreateActor(g_unk_71726a0220, reinterpret_cast<CStrId&>(names.definition),
                                     UnkSpawnFlags_l129b08(g_unk_7172a0ba4c), blueprint));
        if (actor) {
            fn_710112b0c0(self, actor);
            AssignWeakHandleAt0x398(actor, self);
            if ((group && group->field_0x1a8) ||
                (!group && self->Owner<UnkSpawnOwner_l129b08>()->field_0x1a8))
                fn_71011a2770(g_unk_7101d47310->field_0x608, actor);
            if (UnkModelHolder_l129b08* holder = static_cast<UnkModelHolder_l129b08*>(actor->field_0x228))
                if (holder->effect)
                    fn_7100143618(holder->effect, true, 0.0f);
            if (UnkSpawnedAI_l129b08* ai = static_cast<UnkSpawnedAI_l129b08*>(actor->field_0x240))
                ai->vf_0x508();
            CSpawnPointComponent_OnEntityGenerated(self, actor);
            ++reinterpret_cast<UnkSpawnCounter_l129b08*>(self)->generated;
            AssignRef(reinterpret_cast<WeakHandle**>(&self->field_0x40),
                      GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(actor)));
            self->field_0x2b8 = false;
            reinterpret_cast<void (*)(CSpawnPointComponent*)>(self->vtable[0x170 / 8])(self);

            bool from_x_cell = false;
            if ((!flag && Chance(self->fSpawnFromXCellProbability) && !self->field_0x330) ||
                (self->field_0x330 && self->field_0x332)) {
                GetBool(&g_unk_7101d47310->field_0x968, GameManagerIdTable().field_0x1150, Qid(g_unk_7172759178),
                        &from_x_cell);
                if (!from_x_cell)
                    from_x_cell = g_tunable_drop_component.bForceXParasiteDrop;
                if (from_x_cell) {
                    UnkActor* parasite;
                    bool reused;
                    if (self->field_0x332 && self->field_0x348 && self->field_0x348->target) {
                        parasite = reinterpret_cast<UnkActor*>(self->field_0x348->target);
                        reused = true;
                    } else {
                        using Create = ReflectedObject* (*)(UnkActorDefFactory*, const CRntString&, CStrId*,
                                                            UnkSpawnFlags_l129b08, void*);
                        UnkActorDefFactory* factory = g_unk_71726a0220;
                        ++g_unk_7172a086b0.data->reads;
                        parasite = AsEntity(reinterpret_cast<Create>(fn_710119438c)(
                            factory, g_unk_7172a086b0.data->string, &g_unk_7172a086b0,
                            UnkSpawnFlags_l129b08(g_unk_7172a0ba48), nullptr));
                        reused = false;
                    }
                    UnkDropRecord_l129b08* record = reinterpret_cast<UnkDropRecord_l129b08*>(fn_71004dad10(actor));
                    if (record && record->component) {
                        CCharClassDropComponent* drop = DropComponent(record->component);
                        if (parasite && drop) {
                            AssignWeakHandleAt0x398(parasite, self);
                            UnkXParasiteAI* ai = reinterpret_cast<UnkXParasiteAI*>(
                                base::reflection::refl_FindTyped<UnkRefl_fn_71004daf78>(parasite));
                            if (ai) {
                                s32 mode = 4;
                                if (self->field_0x332) {
                                    fn_71006eba00(ai, self->field_0x334, self->field_0x338);
                                    if (self->field_0x340 && self->field_0x340->target) {
                                        using Add = void (*)(UnkXParasiteAI*, UnkRefPtr);
                                        reinterpret_cast<Add>(fn_71006eb700)(
                                            ai, reinterpret_cast<const UnkRefPtr&>(self->field_0x340));
                                        mode = 5;
                                    }
                                } else {
                                    ai->weights.weight_0 = drop->oDropProbabilities.fXParasiteYellowTypeProbability;
                                    ai->weights.weight_1 = drop->oDropProbabilities.fXParasiteRedTypeProbability;
                                    ai->weights.weight_3 = drop->oDropProbabilities.fXParasiteOrangeTypeProbability;
                                    ai->weights.weight_2 = drop->oDropProbabilities.fXParasiteGreenTypeProbability;
                                    ai->weights.mask = fn_71007c43b4(drop->sXParasiteTypeMask.Text());
                                    fn_71006ea3fc(ai, false);
                                    if (self->tXCellTransformTargets.count) {
                                        fn_71006ea584(ai, &self->tXCellTransformTargets);
                                        mode = 5;
                                    }
                                }
                                if (mode == 4)
                                    fn_71006e9fcc(ai, actor);
                                else
                                    fn_71006ea824(ai, actor);
                                if (reused) {
                                    fn_71006e9384(ai, reinterpret_cast<const UnkXParasiteMode_A3_b75*>(&mode));
                                } else {
                                    s32 waiting = 8;
                                    fn_71006e9384(ai, reinterpret_cast<const UnkXParasiteMode_A3_b75*>(&waiting));
                                    fn_71006e9778(ai, &mode, -1.0f);
                                }
                            }
                        }
                    }
                }
            }
            if (!from_x_cell)
                self->fSpawnFromXCellProbability = self->fSpawnFromXCellProbabilityAfterFirst;
        }
    }
    return reinterpret_cast<UnkObj_7101129240*>(actor);
}
