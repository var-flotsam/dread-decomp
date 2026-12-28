// CAccessPointComponent's unit (tools/tu_map.py unit 1581): starts the use of an access point: its names, its two
// sounds, its linked doors and the scenario's flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CAbilityShinespark.h"
#include "game/CAccessPointCommanderComponent.h"
#include "game/CAccessPointComponent.h"
#include "game/CBlackboard.h"
#include "game/CDoorShieldLifeComponent.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkLink_71007b0e04.h"
#include "game/UnkSoundHandle_ovb0126.h"
#include "game/UnkTU101.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2615.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/UnkTU83.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

struct CDoorLifeComponent;
struct UnkAccessPointPair_A6_b62;
struct UnkAp_la6faf0;
struct UnkDoorLife_b48;
struct UnkEntityWithSound;
struct UnkThermalComponent_ovb0097;

void fn_7100a74650(UnkAp_la6faf0* self);
bool fn_71008d9b24(CDoorLifeComponent* self);
void CDoorLifeComponent_SetControlledByUsable(UnkDoorLife_b48* self, bool controlled);
UnkThermalComponent_ovb0097* fn_7100a29260(UnkWeakTarget* entity);
base::snd::SoundHandle fn_7100d7c3b0(UnkEntityWithSound* self, const u32* params, bool a, bool b, bool c);
extern UnkPropertyEx<> g_unk_7172759378;  // "ShowSamusShip"

// The files of the access point's two sounds.
static CFilePathStrId g_unk_717274f540("props/emmydoor/emmydoor_loophigh.wav", true);
static CFilePathStrId g_unk_717274f548("props/fakeadam/FakeAdam_Loop.wav", true);

// A callback: an object and a function to call on it, taken by value; its copy constructor makes a caller
// pass a copy's address.
struct UnkApCallback_la6faf0 {
    UnkAp_la6faf0* object;
    void (*function)(UnkAp_la6faf0*);
    UnkApCallback_la6faf0(UnkAp_la6faf0* o, void (*f)(UnkAp_la6faf0*)) : object(o), function(f) {}
    UnkApCallback_la6faf0(const UnkApCallback_la6faf0& other) : object(other.object), function(other.function) {}
};

struct UnkApComposition_la6ef4c {
    u8 pad_0x0[0xb4];
    bool busy;  // 0xb4
};

struct UnkGuiRef_la6ef4c {
    u8 pad_0x0[0x10];
    UnkApComposition_la6ef4c* composition;  // 0x10
};

// One sound's settings, and the time it fades in over.
struct UnkApSoundTune_la6ef4c {
    f32 volume;
    f32 field_0x4;
    f32 field_0x8;
    f32 fade_time;
};

// The component's tunables.
struct UnkApTunable_la6ef4c {
    u8 pad_0x0[0x24];
    UnkApSoundTune_la6ef4c first;   // 0x24
    UnkApSoundTune_la6ef4c second;  // 0x34
    f32 field_0x44;
};

struct UnkApKey_la6ef4c {
    u8 pad_0x0[0x30];
    u32 id_lo;  // 0x30
    u32 id_hi;  // 0x34
};

struct UnkApMapNode_la6ef4c {
    const UnkApKey_la6ef4c* key;
    CRntVector<CStrId> names;  // 0x8
    u8 pad_0x30[0x10];
    UnkApMapNode_la6ef4c* next;  // 0x40
};

// Names by key, chained in buckets (base/UnkChainedMap.h's layout).
struct UnkApMap_la6ef4c {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;
    CRntVector<UnkApMapNode_la6ef4c*> buckets;  // 0x10
    UnkApMapNode_la6ef4c* head;
    UnkApMapNode_la6ef4c* tail;

    UnkApMapNode_la6ef4c* Find(const UnkApKey_la6ef4c* key) {
        if (!buckets.count)
            return nullptr;
        UnkApMapNode_la6ef4c** bucket = (key->id_lo ^ key->id_hi) % buckets.capacity + buckets.data;
        if (!bucket)
            return nullptr;
        for (UnkApMapNode_la6ef4c* node = *bucket; node; node = node->next)
            if (node->key == key)
                return node;
        return nullptr;
    }
    bool Contains(const UnkApKey_la6ef4c* key) { return Find(key) != nullptr; }
    CRntVector<CStrId>& At(const UnkApKey_la6ef4c* key) { return Find(key)->names; }
};
static_assert(sizeof(UnkApMap_la6ef4c) == 0x48, "layout");

struct UnkApValue_la6ef4c {
    UnkPropertyName name;
    u64 field_0x8;
};

// A table of values keyed by property name.
struct UnkApTable_la6ef4c {
    UnkApValue_la6ef4c* values;
    u64* keys;
    u32 count;

    // The value stored under `property`'s name (one past the end when there is none).
    UnkApValue_la6ef4c* Find(const UnkProperty& property) {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* k = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return &values[index];
    }
};

struct UnkApDoor_la6ef4c {
    u8 pad_0x0[0x408];
    bool field_0x408;
    u32 field_0x40c;
};

struct UnkApThermal_la6ef4c {
    u8 pad_0x0[0x59d];
    bool heated;  // 0x59d
};

struct UnkApOwner_la6ef4c {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkAccessPoint_la6ef4c {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkApOwner_la6ef4c* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkEntityWithSound* entity;  // 0x30
    u8 pad_0x38[0x4d0 - 0x38];
    UnkApTable_la6ef4c used_flags;  // 0x4d0
    u8 pad_0x4e8[0x540 - 0x4e8];
    UnkAccessLink_la6e354 device;  // 0x540
    u8 pad_0x580[0x10];
    bool used;  // 0x590
    u8 pad_0x591[7];
    const UnkApKey_la6ef4c* key;  // 0x598
    UnkApMap_la6ef4c names;       // 0x5a0
    u8 pad_0x5e8[0x898 - 0x5e8];
    UnkLinkList_71007b0e04 doors;  // 0x898
    u8 pad_0x8a4[0x8e8 - 0x8a4];
    base::snd::SoundHandle first_sound;   // 0x8e8
    base::snd::SoundHandle second_sound;  // 0x8f8
    u8 pad_0x908[0x91c - 0x908];
    bool waiting;  // 0x91c
    u8 pad_0x91d[0x938 - 0x91d];
    UnkApTable_la6ef4c opened_flags;  // 0x938

    // The scenario's blackboard section the component keeps its flags in (slot 0x2d8).
    CStrId Section() { return reinterpret_cast<CStrId (*)(UnkAccessPoint_la6ef4c*)>(vtable[0x2d8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkAccessPoint_la6ef4c, device.handle) == 0x578, "layout");
static_assert(__builtin_offsetof(UnkAccessPoint_la6ef4c, doors) == 0x898, "layout");
static_assert(__builtin_offsetof(UnkAccessPoint_la6ef4c, opened_flags) == 0x938, "layout");

// What a link's handle refers to.
struct UnkApHandle_la6ef4c {
    u8 pad_0x0[0x10];
    UnkWeakTarget* object;  // 0x10
};

// What the link refers to, or null; its handle is resolved on first use.
static inline UnkWeakTarget* LinkTarget_la6ef4c(UnkAccessLink_la6e354* link) {
    if (link->state == 1) {
        {
            base::UnkRefPtrMember ref = fn_7100353be8(link->source);
            fn_710031d208(&link->handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link->state = 2;
    }
    auto* handle = reinterpret_cast<UnkApHandle_la6ef4c*>(link->handle.ptr);
    return handle ? handle->object : nullptr;
}

// The manager the names go to (0xa0 bytes), created on first use.
static inline void* NamesManager_la6ef4c() {
    void* manager = g_unk_717274ea80;
    if (!manager) {
        manager = AllocateObject(0xa0, 0x3f);
        fn_7100fb790c(manager);
        g_unk_717274ea80 = manager;
    }
    return manager;
}

// Plays `desc` with `file` and the settings of `tune` on the component's entity, fading it in.
static inline void PlaySound_la6ef4c(UnkAccessPoint_la6ef4c* self, base::snd::SoundHandle& handle, UnkSoundDesc& desc,
                                     const CFilePathStrId& file, const UnkApSoundTune_la6ef4c& tune) {
    desc.field_0x8.field_0x0 = 2;
    desc.path = file;
    desc.field_0x38 = tune.volume;
    desc.field_0x4c = tune.field_0x4;
    desc.field_0x50 = tune.field_0x8;
    desc.field_0x6c = true;
    handle = fn_7100d7c3b0(self->entity, reinterpret_cast<const u32*>(&desc), false, true, true);
    if (UnkInterp_7100105d34* sound = reinterpret_cast<const UnkSoundHandle_ovb0126&>(handle).Get())
        fn_7100105ef4(reinterpret_cast<UnkSound*>(sound), tune.fade_time, tune.field_0x4, true);
}

// Stores the bool at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionBool_la6ef4c(CBlackboard* blackboard, const CStrId& section, bool* value,
                                          UnkPropertyName* name) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

// Sets the flag `def` names in the blackboard section `section`.
static inline void RaiseFlag_la6ef4c(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), CStrId::Empty());
    bool on = true;
    SetSectionBool_la6ef4c(blackboard, section, &on, reinterpret_cast<UnkPropertyName*>(&qid.id));
}

static inline bool NameIs_la6ef4c(const CStrId& id, const CRntString& name) {
    ++id.data->reads;
    return id.data->String().key == name.key;
}

// CLEANUP(steering): padding: the unit's unwritten 0xc bytes of statics between the sounds' guards and their settings
void fn_7100a6ef4c(UnkAccessPointPair_A6_b62* pair) {
    UnkAccessPoint_la6ef4c* self = reinterpret_cast<UnkAccessPoint_la6ef4c*>(pair);
    UnkGuiRef_la6ef4c* gui = static_cast<UnkGuiRef_la6ef4c*>(g_unk_7101d47310->field_0x2258);
    if (gui && gui->composition)
        self->waiting = gui->composition->busy;
    if (!self->waiting) {
        CRntVector<CStrId> names(0xf);
        if (self->names.Contains(self->key))
            fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(&names),
                          reinterpret_cast<const UnkStruct_0x28*>(&self->names.At(self->key)));
        void* manager = NamesManager_la6ef4c();
        const UnkApTunable_la6ef4c* tunable = reinterpret_cast<const UnkApTunable_la6ef4c*>(&g_tunable_access_point_component);
        fn_7100fb7a1c(tunable->field_0x44, tunable->second.fade_time, manager, &names, 0, 1, nullptr,
                      UnkApCallback_la6faf0(reinterpret_cast<UnkAp_la6faf0*>(self), fn_7100a74650));
        static UnkSoundDesc s_first;
        PlaySound_la6ef4c(self, self->first_sound, s_first, g_unk_717274f540, tunable->first);
        static UnkSoundDesc s_second;
        PlaySound_la6ef4c(self, self->second_sound, s_second, g_unk_717274f548, tunable->second);
        names.Free();
    }

    UnkGameManager* manager = g_unk_7101d47310;
    auto* scenario = manager->field_0x608;
    CBlackboard* blackboard = &manager->field_0x968;
    for (u32 i = 0; i < self->doors.count; ++i) {
        UnkDoorLock* door = fn_71002af860(LinkTarget_la6ef4c(fn_71007b0e04(&self->doors, i)));
        if (door && fn_71008d9b24(reinterpret_cast<CDoorLifeComponent*>(door)) && fn_71008d5e08(door))
            continue;
        if (door && fn_71008d1e10(door)) {
            if (!LinkTarget_la6ef4c(&self->device))
                continue;
            auto* thermal = reinterpret_cast<UnkApThermal_la6ef4c*>(fn_7100a29260(LinkTarget_la6ef4c(&self->device)));
            if (!thermal || !thermal->heated)
                continue;
            UnkApDoor_la6ef4c* state = reinterpret_cast<UnkApDoor_la6ef4c*>(door);
            state->field_0x40c = 1;
            state->field_0x408 = true;
            CDoorLifeComponent_SetControlledByUsable(reinterpret_cast<UnkDoorLife_b48*>(door), false);
            fn_71008db4e4(reinterpret_cast<UnkDoorShieldStore_A4_b76*>(door));
            if (scenario) {
                CStrId section = self->Section();
                UnkApValue_la6ef4c* flag = self->opened_flags.Find(g_unk_717274ec10);
                bool opened = true;
                SetSectionBool_la6ef4c(blackboard, section, &opened, &flag->name);
            }
        } else {
            fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(
                              fn_71002af860(LinkTarget_la6ef4c(fn_71007b0e04(&self->doors, i)))),
                          false, false, false);
        }
    }

    self->used = true;
    if (!scenario)
        return;
    {
        CStrId section = self->Section();
        UnkApValue_la6ef4c* flag = self->used_flags.Find(*reinterpret_cast<UnkProperty*>(g_unk_7172753148));
        SetSectionBool_la6ef4c(blackboard, section, &self->used, &flag->name);
    }
    if (NameIs_la6ef4c(self->owner->name, CRntString("PRP_CV_AccessPoint001")))
        RaiseFlag_la6ef4c(blackboard, GameManagerIdTable().field_0x1150, g_unk_7172759378);
    if (NameIs_la6ef4c(self->owner->name, CRntString("PRP_CV_AccessPoint002")))
        RaiseFlag_la6ef4c(blackboard, GameManagerIdTable().field_0x1150, g_unk_71727593b8);
}

// Statics of this TU that aren't reconstructed: padding that puts the two sounds' settings at their original offset in
// the TU's merged globals: two floats and a flag (0x717274f560) that the unit's initializer sets to -1, -1 and true.
namespace {
alignas(4) char unk_statics_0[0xc];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0xc bytes of statics between the sounds' guards and their settings
void refl_UnkStaticsUse_7100a6ef4c(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}
