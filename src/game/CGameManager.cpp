// The game manager (CGameManager): the lookup that replaces a string id by another.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CAnimationResource.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/IDevice.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/UnkInlineStorage256.h"
#include "base/global/UnkTwoStepStrId.h"
#include "base/reflection/CClass.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/UnkSoundMgr.h"
#include "game/CAbilityShinespark.h"
#include "game/CBTObserverComponent.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/CCharClassStartPointComponent.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/CScenario.h"
#include "game/CTriggerComponent.h"
#include "game/CWaterTriggerChangeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkFileRequestArgs.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerDef.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGameManagerNamedDef.h"
#include "game/UnkIdTextData.h"
#include "game/UnkModeFlags.h"
#include "game/UnkMusicMode.h"
#include "game/UnkNamedObject.h"
#include "game/UnkNamedObjectNode.h"
#include "game/UnkNamedUser.h"
#include "game/UnkObject_7101d4b5a0.h"
#include "game/UnkPtrList.h"
#include "game/UnkPtrListNode.h"
#include "game/UnkScenario.h"
#include "game/UnkStepCallback.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2726.h"
#include "game/UnkTU2727.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU341.h"
#include "game/UnkTU500.h"
#include "game/UnkTU57.h"
#include "game/UnkTU63.h"
#include "game/UnkTU83.h"
#include "game/UnkTU99.h"
#include "game/UnkVec3Bits.h"
#include "game/nn/time.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "reflected/base/snd/CSoundSystemATK/CTunableSoundSystemATK.h"
#include "base/UnkVtableList.h"

using base::global::CRntDictionary;
using base::global::CStrId;
using base::reflection::ReflectedObject;

CStrId fn_7100dfbda4(UnkGameManager* self, const CStrId& id) {
    CStrId* it = self->field_0x1000.Find(id);
    if (it != self->field_0x1000.values + self->field_0x1000.count)
        return *it;
    return id;
}

// The current scenario's blackboard section id (src/game/CScenario.cpp), or the empty id when there
// is no scenario. The original tail-calls fn_71011a2fbc with the result slot passed through; the
// generated version called it as a plain function, so on the port the callee built its result over
// the scenario object.
CStrId fn_7100de9c30(UnkGameManager* self) {
    if (self->field_0x608)
        return fn_71011a2fbc(self->field_0x608);
    return base::global::CStrId::Empty();
}

// The object behind +0x498 starts with a pointer-sized field, then a string.
bool fn_7100deabe4(UnkGameManager* self) {
    auto* mode = static_cast<UnkNamedMode*>(self->field_0x498);
    if (mode)
        return CRntString_EqualsCString(&mode->name, "EDITOR");
    return false;
}

// Whether the object behind +0x498 is named "INGAME" and its word at +0x260 is set; false when
// there is none.
bool fn_7100df5c94(UnkGameManager* self) {
    if (self->field_0x498 && CRntString_EqualsCString(&static_cast<UnkNamedMode*>(self->field_0x498)->name, "INGAME"))
        return static_cast<UnkMenu_l18a284*>(self->field_0x498)->field_0x260 != 0;
    return false;
}

// Whether the object behind +0x498 is named "VIEWER"; false when there is none.
bool fn_7100deac04(UnkGameManager* self) {
    auto* mode = static_cast<UnkNamedMode*>(self->field_0x498);
    if (mode)
        return CRntString_EqualsCString(&mode->name, "VIEWER");
    return false;
}

// The four handles at +0x2998 (their target at +0x10).
struct UnkGameManagerHandle {
    u8 pad_0x0[0x10];
    const void* target;
};
struct UnkGameManagerHandles {
    u8 pad_0x0[0x2998];
    UnkGameManagerHandle* handles[4];
};

bool fn_7100df5c38(UnkGameManager* self, const void* object) {
    UnkGameManagerHandle* const* h = reinterpret_cast<UnkGameManagerHandles*>(self)->handles;
    if ((h[0] && h[0]->target == object) || (h[1] && h[1]->target == object) || (h[2] && h[2]->target == object))
        return true;
    return (h[3] ? h[3]->target : nullptr) == object;
}

CCameraComponent* fn_7100defcec(UnkGameManager* self) {
    UnkGameManagerCameraEntity* target = fn_7100decab0(self);
    return target ? target->field_0x248 : nullptr;
}

// The registries the lookup reads (game/UnkGameManager.h gives their addresses in another form).
struct UnkGameManagerRegistries {
    u8 pad_0x0[0x25f8];
    CRntDictionary<CStrId, UnkActor*> field_0x25f8;
    CRntDictionary<CStrId, void*> field_0x2640;
};
static_assert(__builtin_offsetof(UnkGameManagerRegistries, field_0x2640) == 0x2640, "UnkGameManagerRegistries layout");

// The value a dictionary holds under the string whose 64-bit hash is `key`, or null.
template <class T>
static inline T* const* FindByKey(const CRntDictionary<CStrId, T*>& map, u64 key) {
    if (map.buckets.count) {
        u32 index = ((u32)(key >> 32) ^ (u32)key) % map.buckets.capacity;
        auto* bucket = map.buckets.data + index;
        if (bucket) {
            for (auto* node = *bucket; node; node = node->bucket_next) {
                if (node->key.data->Key() == key)
                    return &node->value;
            }
        }
    }
    return nullptr;
}

static inline bool IsNull(const UnkActor* actor) { return actor == nullptr; }
static inline bool IsNull(const ReflectedObject* object) { return object == nullptr; }

// Whether `actor` is on the list.
static inline bool IsListed(const UnkGameManagerListNode* node, const UnkActor* actor) {
    for (; node; node = node->next) {
        if (node->object == actor)
            return true;
    }
    return false;
}

// CLEANUP(steering): the null test of `found` as a ReflectedObject*, though `actor` was just tested: the test kept before the flags are read
// CLEANUP(steering): `found` set again to the same object, cast from `actor`, when the list doesn't hold it: the null test kept after the list
// CLEANUP(steering): `found` set before the return in the second search: the flags read again after that search
ReflectedObject* fn_7100deba8c(UnkGameManager* self, const u64* id, const u32* flags) {
    if (*id == (u64)-1)
        return nullptr;
    auto* registries = reinterpret_cast<const UnkGameManagerRegistries*>(self);
    u64 key = *id;
    UnkActor* actor = nullptr;
    if (auto* value = FindByKey(registries->field_0x25f8, key))
        actor = *value;
    if (IsNull(actor)) {
        if (auto* value = FindByKey(registries->field_0x2640, key))
            actor = static_cast<UnkActor*>(*value);
    }
    void* found = nullptr;
    if (actor) {
        found = actor;
        if (!IsNull(static_cast<ReflectedObject*>(found)) && !(*flags & 8)) {
            if (const UnkGameManagerListNode* list = self->field_0x2778) {
                if (IsListed(list, actor))
                    found = nullptr;
                else
                    found = reinterpret_cast<ReflectedObject*>(actor);
            }
        }
    } else if (*flags & 4) {
        for (const UnkGameManagerListNode* node = self->field_0x2698; node; node = node->next) {
            if (UnkActor* object = static_cast<UnkActor*>(node->object)) {
                if (reinterpret_cast<CStrId*>(object->field_0x30)->data->Key() == key) {
                    found = object;
                    return static_cast<ReflectedObject*>(found);
                }
            }
        }
    }
    if (found)
        return static_cast<ReflectedObject*>(found);
    if ((*flags & 2) && self->field_0x608)
        return static_cast<ReflectedObject*>(fn_71011a3d74(self->field_0x608, id));
    return nullptr;
}

// The rest of the unit: script calls, start-up steps and their helpers.
#include <stdarg.h>

struct lua_State;

// Calls the script function `name` with the arguments `fmt` describes; whether it returned 1.
bool fn_7100e01f08(const char* name, const char* fmt, ...) {
    if (!name)
        return false;
    if (fn_71010c0bb0(g_unk_7172a01d18, name) == 0)
        return false;
    va_list args;
    va_start(args, fmt);
    s32 r = fn_71010bf400(g_unk_7172a01d18, fmt, args);
    char buf[0x100];
    bool result = fn_71010c0d80(g_unk_7172a01d18, r, buf, 0x100, nullptr, nullptr) == 1;
    va_end(args);
    return result;
}

using base::global::CRntString;

struct UnkGameManagerStr {
    const char* data;
    u32 length;
    u8 pad_0xc[0x24];
    UnkInlineStorage256 storage;

    // The string part (its constructor and destructor run by hand).
    CRntString* Str() { return reinterpret_cast<CRntString*>(this); }

    UnkGameManagerStr() {
        CRntString_InitWithAllocator(Str(), reinterpret_cast<base::IAllocator*>(&storage));
        storage.vtable = g_inline_string_256_allocator_vtable + 2;
        storage.field_0x108 = nullptr;
        storage.field_0x110 = 0;
    }
    ~UnkGameManagerStr() {
        CRntString_Clear(Str());
        CRntString_Destroy(Str());
    }
    const char* c_str() const { return data ? data : ""; }
};

// A copy of `s` without its spaces.
static inline UnkGameManagerStr StripSpaces(const UnkGameManagerStr& s) {
    char buf[0x200];
    s32 n = 0;
    const char* p = s.data;
    for (u64 left = s.length; left != 0; --left, ++p) {
        char c = *p;
        if (c != ' ')
            buf[n++] = c;
    }
    buf[n] = 0;
    UnkGameManagerStr out;
    CRntString_AssignCString(out.Str(), buf);
    return out;
}

static inline CRntString Concat(const CRntString& a, const CRntString& b) {
    return CRntString_Concat(&a, &b);
}
static inline void Assign(CRntString* self, const CRntString& other) {
    CRntString_Assign(self, &other);
}

// Calls the script function `name` (spaces removed) of the environment behind +0x608, with the
// arguments `fmt` describes; nothing happens when there is no such object.
void fn_7100def678(UnkGameManager* self, const CRntString& name, const char* fmt, ...) {
    if (!self->field_0x608)
        return;
    UnkGameManagerStr str;
    CRntString_Assign(str.Str(), &name);
    UnkScenario* owner = reinterpret_cast<UnkScenario*>(self->field_0x608);
    ++owner->sScenarioID.data->reads;
    Assign(str.Str(), Concat(CRntString_ConcatCString(&owner->sScenarioID.data->string, "."), *StripSpaces(str).Str()));
    if (fn_71010c0bb0(g_unk_7172a01d18, str.c_str()) != 0) {
        va_list args;
        va_start(args, fmt);
        s32 r = fn_71010bf400(g_unk_7172a01d18, fmt, args);
        char buf[0x100];
        fn_71010c0d80(g_unk_7172a01d18, r, buf, 0x100, nullptr, nullptr);
        va_end(args);
    }
}

#include "base/UnkFilePathList.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"

using base::global::CFilePathStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

// The file device singleton (created on first use) and the sound manager.
struct UnkSoundMgr;

// Requests the file `path` (with 0 and 9; the arguments are zeroed).

static inline base::file::UnkFileDevice* FileDevice() {
    if (!g_unk_7101d4d828) {
        auto* device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    return g_unk_7101d4d828;
}

template <class Id>
static inline const CRntString& IdText(const Id& id) {
    ++reinterpret_cast<UnkIdTextData*>(id.data)->reads;
    return reinterpret_cast<UnkIdTextData*>(id.data)->str;
}
static inline const char* CStr(const CRntString& s) {
    return s.data ? s.data : g_empty_text;
}

// The copy-assignment of a path id (CStrId's, on the file-path pool).
static inline void AssignPath(CFilePathStrId* self, const CFilePathStrId& other) {
    if (self->data != other.data) {
        StringPoolEntry* d = other.data;
        StringPool* pool = g_file_path_pool;
        // The empty id's address computed as an integer (the original compares `d` with it in
        // this operand order).
        StringPoolEntry* empty = reinterpret_cast<StringPoolEntry*>(reinterpret_cast<u64>(pool) + 0x10);
        if (d != empty)
            ++d->ref_count;
        if (self->data != empty) {
            --self->data->ref_count;
            if (self->data->ref_count == 0)
                StringPool_Release(pool, self->data);
        }
        self->data = d;
    }
}

struct UnkGameManagerPaths {
    u8 pad_0x0[0x610];
    CFilePathStrId field_0x610;
};

// Keeps `path` at +0x610 and, with the file device locked, requests every file listed under it and
// passes each to the sound manager.
// NON_MATCHING(minor): in the path assignment the original loads the old id before the new one (the
// two independent loads are scheduled the other way round; 2 instructions).
void fn_7100df026c(UnkGameManager* self, const CFilePathStrId& path) {
    CFilePathStrId* own = &reinterpret_cast<UnkGameManagerPaths*>(self)->field_0x610;
    AssignPath(own, path);
    base::file::UnkFileDevice* device = FileDevice();
    fn_7100089894(device);
    UnkFilePathList files;
    fn_7100089eec(device, own, &files);
    for (UnkListedPath* n = files.head; n; n = n->next) {
        {
            CFilePathStrId id(CStr(IdText(n->id)), true);
            UnkFileRequestArgs args = {};
            fn_7100089754(device, &id, 0, 9, &args);
        }
        UnkSoundMgr* sound = g_unk_7101d4d820;
        CFilePathStrId id(CStr(IdText(n->id)), true);
        fn_7100107b74(sound, &id);
    }
    fn_71000898c4(FileDevice());
}

#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"

using base::global::StrIdBase;

static inline const CGameBBPropID& Qid(UnkGameManagerDef& def) {
    if (def.qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&def.qid, &def, base::global::CStrId::Empty());
    return def.qid;
}

static inline UnkSubId_7100fc4b34 SubId(UnkGameManagerNamedDef& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

// Reads the u32 under `def`'s sub-id `name`.
static inline bool ReadU32(CBlackboard::CSection* section, UnkGameManagerNamedDef& def, const CStrId& name, u32* out) {
    UnkSubId_7100fc4b34 id = SubId(def, name);
    return fn_7100a68fb0(section, &id, out);
}

// The world's object reference at +0xd63f40 (as in src/game/GUI/CIngameMenu/fn_7100b2de48.cpp).
struct UnkGameManagerObjRef {
    u8 pad_0x0[0x10];
    void* obj;
};
struct UnkGameManagerWorld {
    u8 pad_0x0[0xd63f40];
    UnkGameManagerObjRef* field_0xd63f40;
};
void fn_7100b42ff0(void* obj, u32 a, u32 b);

// Whether the presentation cutscene is counted in the section g_unk_7172a0bc98 names (the count
// is read into `*count`).
static inline bool CutsceneSeen(CBlackboard* blackboard, u32* count) {
    CBlackboard::CSection* section = fn_7101047484(blackboard, g_unk_7172a0bc98);
    if (!section)
        return false;
    static CStrId s_cutscene("cutscenes/0040sancemmypresentation_part2a/0040sancemmypresentation_part2a.bmscu", true);
    *count = 0;
    ReadU32(section, g_unk_7172a0bb10, s_cutscene, count);
    return *count != 0;
}

// Sets the GAME_PROGRESS flag g_unk_71727591b8 names, unless the blackboard is locked.
static inline void SetProgressFlag(CBlackboard* blackboard) {
    static CStrId s_progress("GAME_PROGRESS", true);
    const CGameBBPropID& name = Qid(reinterpret_cast<UnkGameManagerDef&>(g_unk_71727591b8));
    bool value = true;
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, s_progress)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = &value;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

// Unless the current scenario's spawn group "SG_ChozoRobotSoldier" is enabled and the
// presentation cutscene has not been counted yet, calls fn_7100b42ff0 on the world's object and
// sets a GAME_PROGRESS flag (unless the blackboard is locked).
void fn_7100e01978(UnkGameManager* self) {
    CBlackboard* blackboard = &self->field_0x968;
    bool enabled = true;
    UnkGameManager* manager = g_unk_7101d47310;
    CStrId scenario = fn_7100dfbda4(manager, static_cast<const CStrId&>(g_unk_71727c8018));
    if (CBlackboard::CSection* section = fn_7101047484(blackboard, scenario)) {
        static CStrId s_enabled("SG_ChozoRobotSoldier:SPAWNGROUP:Enabled", true);
        fn_710006d11c(section, &s_enabled, &enabled);
    }
    {
        u32 count;
        if (!CutsceneSeen(blackboard, &count) && enabled)
            return;
    }
    UnkGameManagerObjRef* ref = static_cast<UnkGameManagerWorld*>(self->field_0x2228)->field_0xd63f40;
    if (ref && ref->obj)
        fn_7100b42ff0(ref->obj, 1, 0);
    SetProgressFlag(blackboard);
}

// The start-up step after loading (fn_7100df19c0) and what it calls.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/sound/CMusicManager.h"

// The singletons it creates on first use.
struct UnkLoadingScreen;  // 0x220 bytes
void fn_7100e100f8(UnkLoadingScreen* self, bool shown);
struct UnkInputHolder;  // 0x48 bytes (src/game/GUI/CIngameMenu/fn_7100b2de48.cpp)
struct UnkMgr_0xf18;

struct UnkTreeNode;  // src/engine/render/anim/CSkeletalAnimTree/fn_710014be78.cpp
struct UnkObj_7100e01680;  // src/game_aca57c/fn_7100e01680.cpp
void* fn_7100e0189c(void* start_point);
struct UnkStruct_71002334fc;  // src/game_lo/fn_71002334fc.cpp
struct UnkCameraCtrl;  // src/game/CBossAIComponent/fn_71003ad014.cpp
void CMetroidCameraCtrl_ResetVectorsAndArmRerunCounter(UnkCameraCtrl* ctrl);
void fn_7100e0203c(UnkGameManager* self);
void fn_7101048af8(CBlackboard* self);
bool fn_7101046e78(CBlackboard* self, CBlackboard* other, bool a, bool b);
struct UnkHandleList_CGameManager {
    UnkGameManagerObjRef** data;
    u32 count;
};

static_assert(sizeof(UnkGameManagerIdTable) == 0x2578, "the table's whole size (its constructor fills it)");

struct UnkLoadedObject {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x1aa];
    bool field_0x1b2;
};
struct UnkLoadedComponent {
    void** vtable;
    u8 pad_0x8[0x38];
    base::math::CVector3D field_0x40;
    void vf_0x1e8(bool value) { reinterpret_cast<void (*)(UnkLoadedComponent*, bool)>(vtable[0x1e8 / 8])(this, value); }
    void vf_0x208(const char* name) { reinterpret_cast<void (*)(UnkLoadedComponent*, const char*)>(vtable[0x208 / 8])(this, name); }
};
struct UnkPlayerObject_CGameManager {
    void** vtable;
    u8 pad_0x8[0x1f8];
    UnkLoadedComponent* field_0x200;
    void vf_0xd0(const base::math::CVector3D* v, bool b) {
        reinterpret_cast<void (*)(UnkPlayerObject_CGameManager*, const base::math::CVector3D*, bool)>(vtable[0xd0 / 8])(this, v, b);
    }
    void vf_0xd8(const base::math::CVector3D* v, bool b) {
        reinterpret_cast<void (*)(UnkPlayerObject_CGameManager*, const base::math::CVector3D*, bool)>(vtable[0xd8 / 8])(this, v, b);
    }
};
struct UnkTriggerView {
    u8 pad_0x0[0x240];
    bool field_0x240;
};
struct UnkCameraCtrlView {
    virtual const base::reflection::CType* vf_0x0();
};
struct UnkBossMusicFlag {
    u8 pad_0x0[0x7c];
    bool field_0x7c;
};

// The game manager's members this step reads (game/UnkGameManager.h leaves them as padding).
struct UnkGameManagerSteps {
    u8 pad_0x0[0x578];
    bool field_0x578;
    u8 pad_0x579[0x537];
    CBlackboard field_0xab0;  // another blackboard (fn_7101046e78)
    u8 pad_0xba0[0x1df8];
    UnkGameManagerObjRef* field_0x2998;
    UnkGameManagerObjRef* field_0x29a0;
    UnkGameManagerObjRef* field_0x29a8;
    UnkGameManagerObjRef* field_0x29b0;
};
static_assert(__builtin_offsetof(UnkGameManagerSteps, field_0x2998) == 0x2998, "UnkGameManagerSteps placeholder layout");
static inline UnkGameManagerSteps* Steps(UnkGameManager* self) {
    return reinterpret_cast<UnkGameManagerSteps*>(self);
}
static inline void* RefObject(UnkGameManagerObjRef* ref) {
    return ref ? ref->obj : nullptr;
}

template <class T, u64 Size, void (*Ctor)(T*)>
static inline T* Singleton(T*& instance) {
    if (!instance) {
        T* p = static_cast<T*>(AllocateObject(Size, 0x3f));
        Ctor(p);
        instance = p;
    }
    return instance;
}

static inline bool IsMode(UnkGameManager* self, const char* name) {
    auto* mode = static_cast<UnkNamedMode*>(self->field_0x498);
    if (mode)
        return CRntString_EqualsCString(&mode->name, name);
    return false;
}

// Hides the loading screen and places the four objects at +0x2998.. (the first one also at the
// start point, or at the origin when there is none, with its triggers reset); then the cameras, the
// sounds and, unless the flag at +0x578 is set, the blackboard's "[MANTAIN]" pass. It keeps the data pointer of
// the id it passes to fn_7100df31b8 in a register across the call only because fn_7100df31b8 is defined in this
// file (below), as in the original's unit: the compiler sees that it does not change its argument.
void fn_7100df19c0(UnkGameManager* self) {
    UnkGameManagerSteps* steps = Steps(self);
    fn_7100e100f8(Singleton<UnkLoadingScreen, 0x220, fn_7100e0f89c>(g_unk_7101d47380), false);
    fn_7100e01f08("Scenario.HideLoadingScreen", "");
    fn_710109d0a0();
    if (steps->field_0x2998) {
        if (UnkPlayerObject_CGameManager* player = static_cast<UnkPlayerObject_CGameManager*>(steps->field_0x2998->obj)) {
            fn_71011a2770(self->field_0x608, player);
            fn_71011a2770(self->field_0x608, RefObject(steps->field_0x29a0));
            fn_71011a2770(self->field_0x608, RefObject(steps->field_0x29a8));
            fn_71011a2770(self->field_0x608, RefObject(steps->field_0x29b0));
            fn_7100df31b8(self, false, true, 1, base::global::CStrId::Empty(), false);
            auto* first = static_cast<UnkLoadedObject*>(RefObject(steps->field_0x2998));
            auto* second = static_cast<UnkLoadedObject*>(RefObject(steps->field_0x29a0));
            if (first && !first->field_0x1b2)
                fn_710023298c(reinterpret_cast<UnkTreeNode*>(first));
            if (second && !second->field_0x1b2)
                fn_710023298c(reinterpret_cast<UnkTreeNode*>(second));
            if (void* start = fn_7100e01680(reinterpret_cast<UnkObj_7100e01680*>(self))) {
                if (void* target = fn_7100e0189c(start)) {
                    fn_710116c5dc(target, player);
                    if (static_cast<UnkBossMusicFlag*>(target)->field_0x7c) {
                        void* music = Singleton<void, 0xf18, fn_7100fd3804>(reinterpret_cast<void*&>(g_unk_71726bc560));
                        CRntString name("s_boss_defeated");
                        UnkMusicMode mode;
                        mode.kind = 2;
                        fn_7100fd90d8(-1.0f, -1.0f, music, &name, 2, &mode, 0, 0, nullptr);
                    }
                }
            } else if (UnkLoadedComponent* c = player->field_0x200) {
                c->field_0x40 = {1.0f, 0.0f, 0.0f};
                c->vf_0x208("");
                {
                    base::math::CVector3D v;
                    v.x = 0.0f;
                    v.y = 0.0f;
                    v.z = 0.0f;
                    player->vf_0xd0(&v, true);
                }
                {
                    base::math::CVector3D v;
                    v.x = 0.0f;
                    v.y = -1.57f;
                    v.z = 0.0f;
                    player->vf_0xd8(&v, true);
                }
                UnkHandleList_CGameManager* triggers = fn_7100a5e1dc();
                for (UnkGameManagerObjRef **it = triggers->data, **end = it + triggers->count; it != end; ++it) {
                    auto* o = static_cast<UnkLoadedObject*>((*it)->obj);
                    auto* t = fn_710009d50c(o->vf_0x0(), fn_7100a5bab0()) ? reinterpret_cast<UnkTriggerView*>(o) : nullptr;
                    t->field_0x240 = false;
                }
                c->vf_0x1e8(true);
            }
            if (steps->field_0x2998 && steps->field_0x2998->obj && !fn_7101196fd8(g_unk_7101d47330))
                fn_71002334fc(static_cast<UnkStruct_71002334fc*>(RefObject(steps->field_0x2998)), true);
            if (steps->field_0x29a0 && steps->field_0x29a0->obj && !fn_7101196fd8(g_unk_7101d47330))
                fn_71002334fc(static_cast<UnkStruct_71002334fc*>(RefObject(steps->field_0x29a0)), true);
            if (CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310)) {
                if (UnkCameraCtrl* ctrl = fn_71010e389c(holder, &GameManagerIdTable().field_0x17e0)) {
                    if (reinterpret_cast<UnkCameraCtrlView*>(ctrl)->vf_0x0() == fn_7100932fa4())
                        CMetroidCameraCtrl_ResetVectorsAndArmRerunCounter(ctrl);
                }
            }
        }
    }
    fn_710109d0a0();
    fn_7100e0203c(self);
    if (!fn_7100deabe4(g_unk_7101d47310) && !IsMode(g_unk_7101d47310, "VIEWER")) {
        fn_71010e4798(fn_7100defcec(self));
        fn_7100000790("Scenario.ActivateDefaultCamera", "b", true);
    }
    fn_710006cea8(Singleton<UnkInputHolder, 0x48, fn_710006cd9c>(g_unk_7101d47340), true);
    UnkSoundMgr* sound = g_unk_7101d4d820;
    const auto& tunable =
        reinterpret_cast<const base::snd::CSoundSystemATK::CTunableSoundSystemATK&>(g_tunable_sound_system_atk);
    f32 volume = tunable.fSfxVolume;
    fn_71000fbe1c(reinterpret_cast<UnkRampTable*>(&sound->field_0x8), 0, volume, 0.0f);
    if (!steps->field_0x578) {
        CBlackboard* blackboard = &self->field_0x968;
        fn_7101048af8(blackboard);
        fn_71010472e0(&g_unk_7101d47310->field_0x968, g_unk_7172a0bc98)->data.field_0x38 = false;
        const CStrId& env = self->field_0x608 ? reinterpret_cast<UnkScenario*>(self->field_0x608)->sScenarioID
                                               : base::global::CStrId::Empty();
        const CRntString& name = IdText(env);
        CRntString tag("[MANTAIN]");
        if (self->field_0x608) {
            fn_7100dfc638(self, blackboard, &name, &tag);
            fn_7101046e78(&steps->field_0xab0, blackboard, true, false);
            fn_7101047178(blackboard);
        }
    }
}

// The screen-mode setters (fn_7100df31b8 and two others).
#include "game/CCentralUnitCannonBeamMovementComponent.h"

struct UnkTgmScreenFlags_b205 {
    bool field_0x0;
    bool field_0x1;
    bool field_0x2;
    bool field_0x3;
    u8 pad_0x4[4];
    u8 field_0x8[0x100];
    bool field_0x108;
};
struct UnkTgmScreen_b205 {
    u8 pad_0x0[0x2328];
    s32 mode;
    u32 value;
    CStrId id;
    UnkTgmScreenFlags_b205 flags;
};
static_assert(__builtin_offsetof(UnkTgmScreen_b205, flags) == 0x2338, "layout");

static inline void SetScreen(UnkTgmScreen_b205* self, s32 mode, u32 value, bool a,
                             bool keep, const CStrId* id, bool c) {
    bool same = self->mode == mode;
    bool either = same | keep;
    bool kept;
    if (same) {
        if (!keep)
            kept = self->flags.field_0x1;
        else
            kept = either;
    } else {
        kept = either;
    }
    self->mode = mode;
    self->value = value;
    self->flags.field_0x0 = a;
    self->flags.field_0x1 = kept;
    self->id = *id;
    self->flags.field_0x2 = c;
}

// The same with the id passed by value, and no extra record.
static inline void SetScreenCopy(UnkTgmScreen_b205* self, s32 mode, u32 value, bool a,
                                 bool keep, CStrId id, bool c) {
    SetScreen(self, mode, value, a, keep, &id, c);
    if (!self->flags.field_0x108)
        fn_7100dec7a0(self);
}

// Sets screen mode 1 with `value`.
void fn_7100df31b8(UnkGameManager* manager, bool a, bool keep, u32 value, CStrId id, bool c) {
    UnkTgmScreen_b205* self = reinterpret_cast<UnkTgmScreen_b205*>(manager);
    SetScreenCopy(self, 1, value, a, keep, id, c);
}

void fn_7100df3300(UnkTgmScreen_b205* self, s32 mode, u32 value, bool a, bool keep, const CStrId* id, bool c, void* x7) {
    SetScreen(self, mode, value, a, keep, id, c);
    if (x7) {
        self->flags.field_0x3 = true;
        fn_7100400364(reinterpret_cast<UnkWeaponDamage_ovb0054*>(self->flags.field_0x8),
                      static_cast<const UnkWeaponDamage_ovb0054*>(x7));
    }
    if (!self->flags.field_0x108)
        fn_7100dec7a0(self);
}

void fn_7100df3418(UnkGameManager* manager, bool a, bool b, void* x3) {
    CStrId id = base::global::CStrId::Empty();
    fn_7100df3300(reinterpret_cast<UnkTgmScreen_b205*>(manager), 2, 0, a, b, &id, false, x3);
}

// The start of a profile save (fn_7100df99f8) and what it calls.
#include "base/UnkDefaultAllocator.h"

// The user data's owner (created on first use; src/game_aca57c/fn_7100dc8828.cpp).
struct UnkUserDataOwner;

// The record of a profile operation (load, delete, save), which its callback gets.
struct UnkProfileOpResult {
    u8 pad_0x0[0xa8];
    UnkProfileOpResult(u32 code) asm("fn_7100dfb050");
    ~UnkProfileOpResult() { fn_7100de8ac4(this); }
};
struct UnkProfileOpCallback {
    void* context;
    void (*fn)(void* context, UnkProfileOpResult* result);
};

// A vector of strings (base::global::CRntVector's layout) whose growth moves the strings across.
struct UnkStrVector {
    CRntString* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkStrVector(u32 step_, u32 flags_)
        : data(nullptr), count(0), capacity(0), step(step_), field_0x14(true), flags(flags_),
          allocator(GetDefaultAllocator()) {}
    void Reserve(u32 n) {
        if (capacity < n) {
            CRntString* p = static_cast<CRntString*>(allocator->Allocate((u64)n * sizeof(CRntString), 8, flags));
            if (CRntString* old = data) {
                CRntString* to = p;
                for (u32 i = 0; i < count; ++i, ++to, ++old) {
                    CRntString_MoveConstruct(to, old);
                    CRntString_Destroy(old);
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    void Free() {
        if (data) {
            for (u32 i = 0; i < count; ++i)
                CRntString_Destroy(&data[i]);
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};
static_assert(sizeof(UnkStrVector) == 0x28, "UnkStrVector layout");

struct UnkStepCallbacks {
    u8 pad_0x0[0x8];
    u32 count;
};

// String equality (the declaration is src/game_s1/fn_71000d4d50.cpp's, over a record of CRntString's size).
struct UnkCompared_0x30;
static inline bool Equal(const CRntString* a, const CRntString* b) {
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(a), reinterpret_cast<const UnkCompared_0x30*>(b));
}

// The game manager's members the profile save reads (game/UnkGameManager.h leaves them as padding).
struct UnkGameManagerLoad {
    u8 pad_0x0[0x478];
    UnkNamedObjectNode* field_0x478;
    u8 pad_0x480[0x2c8];
    UnkProfileOpCallback field_0x748;
    UnkStrVector field_0x758;
    u8 pad_0x780[0x48];
    nn::os::MutexType field_0x7c8;
    u8 pad_0x7e8[0x8];
    CRntString field_0x7f0;
    u8 field_0x820[1];
    u8 pad_0x821[0x147];
    CBlackboard field_0x968;
    u8 pad_0xa58[0x58];
    CBlackboard field_0xab0;
    u8 pad_0xba0[0x58];
    CBlackboard field_0xbf8;
    u8 pad_0xce8[0x1c60];
    UnkStepCallbacks field_0x2948;
};
static_assert(__builtin_offsetof(UnkGameManagerLoad, field_0x7f0) == 0x7f0, "UnkGameManagerLoad placeholder layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad, field_0xbf8) == 0xbf8, "UnkGameManagerLoad placeholder layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad, field_0x2948) == 0x2948, "UnkGameManagerLoad placeholder layout");

// Request a profile save (kind 4) for the id at +0x7f0. Modes 1 and 2 put the savedata board (+0xbf8)
// after the profile board (+0x820). Mode 2 requests UserID = 0 in GAME on the current board (+0x968).
// With +0xb8 clear on the object at g_unk_71726bc570, mode 2 runs callbacks and, with a scenario,
// merges +0x968 into the checkpoint (+0xab0).
// Mode 2 then merges all of +0xab0 into +0xbf8 even if that first merge was skipped.
// Without an id, report 5 to any callback and return 0x7fffffff.
s32 fn_7100df99f8(UnkGameManager* self, u32 mode, const UnkProfileOpCallback* callback, bool flag) {
    auto* load = reinterpret_cast<UnkGameManagerLoad*>(self);
    fn_7101203768(Singleton<UnkUserDataOwner, 0x2b8, fn_710120320c>(g_unk_7101d47308));
    fn_7100dee46c(self);
    if (load->field_0x7f0.data && load->field_0x7f0.data[0]) {
        UnkPtrList blackboards;
        blackboards.PushBack(load->field_0x820);
        switch (mode) {
        case 2: {
            CBlackboard* blackboard = &load->field_0x968;
            {
                UnkGameManagerIdTable& table = GameManagerIdTable();
                const CGameBBPropID& name = Qid(reinterpret_cast<UnkGameManagerDef&>(g_unk_7172758c30));
                s32 value = 0;
                if (CBlackboard::CSection* section = fn_71010472e0(blackboard, table.field_0x1148)) {
                    if (!blackboard->field_0xe8) {
                        UnkTypedValue v;
                        v.type = base::reflection::ValueType<s32>();
                        v.value = &value;
                        fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
                    }
                }
            }
            {
                CRntString save("profilesave");
                CRntString tag("[MANTAIN]");
                if (!g_unk_71726bc570->field_0xb8) {
                    for (u32 i = 0; i < load->field_0x2948.count; ++i) {
                        UnkStepCallback* c = fn_7100dfc428(&load->field_0x2948, i);
                        c->fn(c->context);
                    }
                    if (self->field_0x608) {
                        fn_7100dfc638(self, blackboard, &save, &tag);
                        fn_7101046e78(&load->field_0xab0, blackboard, true, false);
                        fn_7101047178(blackboard);
                    }
                }
            }
            fn_7101046e78(&load->field_0xbf8, &load->field_0xab0, false, false);
            fn_7101047178(&load->field_0xab0);
        }
            [[fallthrough]];
        case 1:
            blackboards.PushBack(&load->field_0xbf8);
            break;
        }
        CRntString* scenario = &load->field_0x7f0;
        const CRntString& text = IdText(*reinterpret_cast<CStrId*>(GameManagerIdTable().pad_0x0 + 0x16a8));
        for (UnkNamedObjectNode* n = load->field_0x478; n; n = n->next) {
            if (Equal(&n->value->name, &text)) {
                if (UnkNamedObject* object = n->value) {
                    UnkNamedUser* user = fn_7101190890(object, *scenario);
                    user->field_0x88 = true;
                }
                break;
            }
        }
        CRntString name(*scenario);
        {
            UnkStrVector empty(1, 0xf);
            empty.Reserve(1);
            fn_710006691c(&load->field_0x7c8);
            fn_71000e0524(&load->field_0x758, &empty);
            UnkProfileOpCallback copy = *callback;
        load->field_0x748.context = copy.context;
        load->field_0x748.fn = copy.fn;
            fn_7100066920(&load->field_0x7c8);
            empty.Free();
        }
        UnkUserDataOwner* owner = Singleton<UnkUserDataOwner, 0x2b8, fn_710120320c>(g_unk_7101d47308);
        CRntString none("");
        return fn_71012034b0(owner, 4, scenario, &name, &blackboards, true, reinterpret_cast<void (*)()>(&fn_7100df7468), flag, &none);
    }
    if (callback->fn) {
        UnkProfileOpResult result(5);
        callback->fn(callback->context, &result);
    }
    return 0x7fffffff;
}

// Requests a change of the game's mode (fn_7100000980 passes "MAINMENU", fn_7100000610 "INGAME").
struct UnkGameManagerModeRequest {
    u8 pad_0x0[0x5c8];
    bool field_0x5c8;  // a mode change is pending
    u8 pad_0x5c9[0x7];
    CRntString field_0x5d0;  // the mode asked for
    u32 field_0x600;
    u32 field_0x604;
};
static_assert(__builtin_offsetof(UnkGameManagerModeRequest, field_0x600) == 0x600, "UnkGameManagerModeRequest placeholder layout");

void fn_7100deac9c(UnkGameManager* manager, const CRntString& mode) {
    auto* request = reinterpret_cast<UnkGameManagerModeRequest*>(manager);
    CRntString_Assign(&request->field_0x5d0, &mode);
    request->field_0x5c8 = true;
    request->field_0x600 = 0;
    request->field_0x604 = 2;
}

// The end of an asynchronous profile operation (fn_7100dee46c) and what it reads.
#include <string.h>

#include "../game_s7/PropertyBagS7.h"
#include "base/UnkHashStream.h"
#include "base/UnkRegistry.h"

// A profile slot as the operation lists it (0x208 bytes).
struct UnkProfileEntry {
    CRntString id;  // the profile id
    u8 pad_0x30[0x90];
    CRntString description;  // +0xc0
    u8 pad_0xf0[0x60];
    bool valid;  // +0x150
    u8 pad_0x151[0x7];
    u8 field_0x158[0xb0];  // the slot's data (fn_7100e0552c copies it)
};
static_assert(sizeof(UnkProfileEntry) == 0x208, "UnkProfileEntry placeholder layout");

// The operation (0xa8 bytes at +0x740 of the game manager; fn_7100dfb050 constructs one with its
// result): whether it is running and done, the callback told when it ends, its strings, the result,
// the kind of operation and the slots it listed, under a recursive mutex.
struct UnkProfileOp {
    bool active;
    bool done;
    u8 pad_0x2[0x6];
    UnkProfileOpCallback callback;  // +0x8
    UnkStrVector strings;      // +0x18
    s32 result;                // +0x40: 2 and 5 are I/O errors
    u8 pad_0x44[0x4];
    s32 kind;  // +0x48: 2 load, 3 delete (also forgets the current profile), 4 save, 5 list the slots
    u8 pad_0x4c[0xc];
    UnkProfileEntry* entries;  // +0x58
    u32 count;                 // +0x60
    u8 pad_0x64[0x24];
    nn::os::MutexType mutex;  // +0x88
};
static_assert(sizeof(UnkProfileOp) == 0xa8, "UnkProfileOp placeholder layout");

struct UnkGameManagerProfile_CGameManager {
    u8 pad_0x0[0x740];
    UnkProfileOp op;
    u8 pad_0x7e8[0x8];
    CRntString field_0x7f0;  // the current profile, which fn_7100df99f8 saves
};
static_assert(__builtin_offsetof(UnkGameManagerProfile_CGameManager, field_0x7f0) == 0x7f0, "UnkGameManagerProfile_CGameManager placeholder layout");

// The main menu's three slots (the named object "MAINMENU" on the game manager's list).
template <class T>
struct UnkCopiedVector;
struct UnkWordsValue;
struct UnkStruct_0x28;
void fn_7100e0552c(void* self, const void* other);
struct UnkMainMenuSlot {
    PropertyBag bag;
    u8 field_0x88[0xb8];
};
struct UnkMainMenu {
    u8 pad_0x0[0x8];
    CRntString name;
    u8 pad_0x38[0x40];
    UnkMainMenuSlot slot0;
    UnkMainMenuSlot slot1;
    UnkMainMenuSlot slot2;
};

// The property bag's copy-assignment.
static inline void AssignBag(PropertyBag* self, const PropertyBag* other) {
    fn_7100e05764(reinterpret_cast<UnkCopiedVector<UnkWordsValue>*>(&self->records),
                  reinterpret_cast<const UnkCopiedVector<UnkWordsValue>*>(&other->records));
    if (self != other) {
        fn_710007c144(&self->stream);
        CRntFile_Allocate(&self->stream, other->stream.size);
        memcpy(self->stream.data, other->stream.data, other->stream.size);
        self->stream.size = other->stream.size;
        CRntFile_Seek(&self->stream, 0, 0);
    }
    fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(&self->names), reinterpret_cast<const UnkStruct_0x28*>(&other->names));
}
static inline void AssignSlot(UnkMainMenuSlot* slot, const PropertyBag* bag, const u8* data) {
    AssignBag(&slot->bag, bag);
    fn_7100e0552c(slot->field_0x88, data);
}
// Copies a slot's bag and data into the main menu's slot `index`.
static inline void SetMenuSlot(UnkMainMenu* menu, u32 index, const PropertyBag* bag, const u8* data) {
    switch (index) {
    case 0:
        AssignSlot(&menu->slot0, bag, data);
        break;
    case 1:
        AssignSlot(&menu->slot1, bag, data);
        break;
    case 2:
        AssignSlot(&menu->slot2, bag, data);
        break;
    }
}

// The named objects at +0x478 (UnkNamedObjectNode) seen as `T`s.
template <class T>
struct UnkNamedNodeOf {
    T* value;
    UnkNamedNodeOf* next;
};
template <class T>
static inline T* FindNamed(UnkGameManager* manager, const CRntString& name) {
    auto* n = reinterpret_cast<UnkNamedNodeOf<T>*>(reinterpret_cast<UnkGameManagerLoad*>(manager)->field_0x478);
    for (; n; n = n->next) {
        if (Equal(&n->value->name, &name))
            return n->value;
    }
    return nullptr;
}

// The id at `offset` in the id table.
static inline const CStrId& TableId(u32 offset) {
    return *reinterpret_cast<CStrId*>(GameManagerIdTable().pad_0x0 + offset);
}
static inline bool EqualText(const CRntString& a, const CRntString& b) {
    return Equal(&a, &b);
}

static inline void ResetOp(UnkProfileOp* op) {
    fn_710006691c(&op->mutex);
    op->result = 0x7fffffff;
    op->active = false;
    op->done = false;
    op->callback.context = nullptr;
    op->callback.fn = nullptr;
    for (u64 i = 0; i < op->strings.count; ++i)
        CRntString_Destroy(&op->strings.data[i]);
    op->strings.count = 0;
    fn_7100066920(&op->mutex);
}

// Ends the running profile operation once: an I/O error is reported to the script and the
// registry; otherwise the callback is told and the script hears of the load, delete or save, or
// gets the three slots (also copied into the main menu's) as tables.
void fn_7100dee46c(UnkGameManager* self) {
    UnkProfileOp* op = &reinterpret_cast<UnkGameManagerProfile_CGameManager*>(self)->op;
    fn_710006691c(&op->mutex);
    if (!op->active || op->done) {
        fn_7100066920(&op->mutex);
        return;
    }
    fn_710006691c(&op->mutex);
    op->done = true;
    fn_7100066920(&op->mutex);
    s32 result = op->result;
    if (result == 5 || result == 2) {
        fn_7100000790("guicallbacks.OnASyncOpIOError", "ii", op->kind, result);
        // The registry the operation reports an I/O error to (created on first use) and the empty id it
        // compares the current entry's name with (a static of the registry's unit, built from "").
        // The object at the registry's +0x50: its vf_0x18 gives the current entry's name.
        auto* current = reinterpret_cast<UnkObject_7101d4b5a0*>(
            Singleton<UnkRegistry_0x70, 0x70, fn_7100087388>(g_unk_7101d4b5a0)->field_0x50);
        CStrId name(current ? current->vf_0x18() : g_unk_7101d592c8);
        void* entry = name.data == g_unk_7101d592c8.data ? nullptr : fn_7100087740(Singleton<UnkRegistry_0x70, 0x70, fn_7100087388>(g_unk_7101d4b5a0), &name);
        fn_7100087dc8(Singleton<UnkRegistry_0x70, 0x70, fn_7100087388>(g_unk_7101d4b5a0), entry, 4);
    } else {
        if (op->callback.fn)
            op->callback.fn(op->callback.context, reinterpret_cast<UnkProfileOpResult*>(op));
        switch (op->kind) {
        case 2:
            fn_7100000790("guicallbacks.OnASyncLoadProfileFinished", "si", CStr(op->entries->id), op->result);
            break;
        case 3: {
            fn_7100000790("slots.SetDirtyByProfileID", "s", CStr(op->entries->id));
            CRntString* current = &reinterpret_cast<UnkGameManagerProfile_CGameManager*>(self)->field_0x7f0;
            if (Equal(&op->entries->id, current))
                CRntString_AssignCString(current, g_empty_text);
            break;
        }
        case 4:
            fn_7100000790("slots.SetDirtyByProfileID", "s", CStr(op->entries->id));
            break;
        case 5: {
            PropertyBag bags[4];
            u32 n = op->count;
            for (u64 i = 0; i < n; ++i) {
                UnkProfileEntry* e = &op->entries[i];
                u32 slot;
                if (EqualText(e->id, CRntString(IdText(TableId(0x1ca8)))))
                    slot = 0;
                else if (EqualText(e->id, CRntString(IdText(TableId(0x1cb0)))))
                    slot = 1;
                else if (EqualText(e->id, CRntString(IdText(TableId(0x1cb8)))))
                    slot = 2;
                else
                    continue;
                PropertyBag* bag = &bags[slot];
                fn_710050e4dc(bag, CStrId("ProfileID", true), CStr(e->id));
                fn_710050e4dc(bag, CStrId("Description", true), CStr(e->description));
                fn_710050f4ac(bag, CStrId("ValidData", true), e->valid);
                UnkMainMenu* menu = FindNamed<UnkMainMenu>(g_unk_7101d47310, CRntString("MAINMENU"));
                if (menu)
                    SetMenuSlot(menu, slot, bag, e->field_0x158);
            }
            fn_7100000790("slots.OnRetrieveSlotsInfoFinished", "t", bags);
            break;
        }
        }
    }
    ResetOp(op);
    fn_7100066920(&op->mutex);
}

// The profile values written to the blackboard (fn_7100dfc638) and what it reads.
#include "../game_aca57c/UnkBufferString.h"
#include "base/global/StringPoolInternals.h"
#include "game/UnkSubId_7100fc4b34.h"

extern u32 g_unk_7101a20300;  // the build number (fn_7100000980's first store)
// The definitions of the values written (polymorphic property objects, game/UnkTUProperty.h).

struct UnkEnumType;
UnkEnumType* fn_710009fb38();  // refl_GetType<base::global::TRntString128>
s32 fn_7100dfb930();

// The current checkpoint (an object reference at +0x29b8): three words that name its start point.
struct UnkCheckpointRef {
    u8 pad_0x0[0x10];
    UnkActor* obj;
};
struct UnkStartPointKey {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};
struct UnkStartPoint_CGameManager {
    u8 pad_0x0[0x30];
    CStrId name;
};
// The start point the key names, or null.
UnkStartPoint_CGameManager* CScenario_FindNearestNonDebugActorToPoint(UnkGameManagerSub_0x608* points, const UnkStartPointKey* key);
static inline UnkStartPoint_CGameManager* FindStartPoint(UnkGameManagerSub_0x608* points, const UnkStartPointKey& key) {
    return CScenario_FindNearestNonDebugActorToPoint(points, &key);
}

// The game manager's members the pass reads (game/UnkGameManager.h leaves them as padding).
struct UnkGameManagerProfileValues {
    u8 pad_0x0[0x730];
    f32 field_0x730;
    f32 field_0x734;
    f32 field_0x738;
    u8 pad_0x73c[0x227c];
    UnkCheckpointRef* field_0x29b8;
};
static_assert(__builtin_offsetof(UnkGameManagerProfileValues, field_0x29b8) == 0x29b8, "UnkGameManagerProfileValues placeholder layout");

static inline const CGameBBPropID& DefId(UnkPropertyEx<>& def) {
    return Qid(reinterpret_cast<UnkGameManagerDef&>(def));
}
// Sets the value `name` names in the section `section` names (created when there is none) to
// `value` of type `type`, unless the blackboard is locked.
template <class T>
static inline void SetValue(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                            const base::reflection::CType* (*type)(), const T& value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = type();
            v.value = const_cast<T*>(&value);
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}
static inline const base::reflection::CType* TRntString128Type() {
    return reinterpret_cast<const base::reflection::CType*>(fn_710009fb38());
}
static inline void GetFloat(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name, f32* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395b34(s, &name, out);
}
static inline f32 Value730(UnkGameManager* self) {
    return reinterpret_cast<UnkGameManagerProfileValues*>(self)->field_0x730;
}
static inline f32 Value734(UnkGameManager* self) {
    return reinterpret_cast<UnkGameManagerProfileValues*>(self)->field_0x734;
}
static inline CStrId ScenarioSection(UnkGameManager* self) {
    return self->field_0x608 ? fn_71011a2fbc(self->field_0x608) : base::global::CStrId::Empty();
}

// Whether the two names are `first` and `second`.
static inline bool AreBoth(const CRntString* name, const CRntString* start, const char* first, const char* second) {
    return CRntString_EqualsCString(name, first) && CRntString_EqualsCString(start, second);
}
static inline bool AreNotBoth(const CRntString* name, const CRntString* start, const char* first, const char* second) {
    return !AreBoth(name, start, first, second);
}

// Writes values to `blackboard` (callers pass "profilesave" or the scenario's name as `name` and
// "[MANTAIN]" as `start`): the build number; `name` unless it is "[MANTAIN]" (only when it differs
// from the stored one); `start`, or without one the start point of the current checkpoint, unless
// it is "[MANTAIN]"; three floats when they moved by 1 or more (the first not for the CooldownX and
// Commander boss start points); an int and a string; then lets the object at +0x1af8 add its own.
void fn_7100dfc638(UnkGameManager* self, CBlackboard* blackboard, const CRntString* name, const CRntString* start) {
    if (!blackboard)
        return;
    auto* values = reinterpret_cast<UnkGameManagerProfileValues*>(self);
    SetValue(blackboard, TableId(0x1148), DefId(g_unk_7172758bb0), base::reflection::ValueType<s32>, *reinterpret_cast<s32*>(&g_unk_7101a20300));
    UnkBufferString<0x80, g_unk_7101a1b750> start_name;
    CRntString_Assign(start_name.Str(), start);
    if (!start_name.Str()->data || !start_name.Str()->data[0]) {
        if (values->field_0x29b8) {
            if (UnkActor* checkpoint = values->field_0x29b8->obj) {
                if (UnkStartPoint_CGameManager* point = FindStartPoint(
                        self->field_0x608,
                        reinterpret_cast<const UnkStartPointKey&>(static_cast<const UnkVec3Bits&>(
                            UnkVec3Bits::CopyBits(checkpoint->field_0x44, checkpoint->field_0x54, checkpoint->field_0x64)))))
                    CRntString_Assign(start_name.Str(), &IdText(point->name));
            }
        }
    }
    CStrId section = TableId(0x1bd0);
    if (StringBuffer_Differs(reinterpret_cast<char*>(const_cast<CRntString*>(name)), "[MANTAIN]")) {
        UnkBufferString<0x100, g_inline_string_256_allocator_vtable> current(g_empty_text);
        const CGameBBPropID& id = DefId(g_unk_7172759a90);
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
            fn_7100395c38(s, &id, current.Str());
        if (CRntString_KeysDiffer(current.Str(), name))
            SetValue(blackboard, section, DefId(g_unk_7172759a90), base::reflection::ValueType<CRntString>, *name);
    }
    if (StringBuffer_Differs(reinterpret_cast<char*>(start_name.Str()), "[MANTAIN]"))
        SetValue(blackboard, section, DefId(g_unk_7172759a50), TRntString128Type, start_name);
    const bool cooldown =
        AreBoth(name, start, "SP_CooldownX_cooldownxboss_startcombat", "SP_Checkpoint_CooldownX");
    const bool not_commander =
        AreNotBoth(name, start, "SP_ChozoCommander_chozocommander_startcombat", "SP_Checkpoint_Commander");
    if (not_commander & !cooldown) {
        f32 stored = 0.0f;
        GetFloat(blackboard, TableId(0x1148), DefId(g_unk_7172758cf0), &stored);
        if (__builtin_fabsf(values->field_0x730 - stored) >= 1.0f)
            SetValue(blackboard, TableId(0x1148), DefId(g_unk_7172758cf0), base::reflection::ValueType<f32>, Value730(self));
    }
    f32 stored_0x734 = 0.0f;
    GetFloat(blackboard, TableId(0x1148), DefId(g_unk_7172758d30), &stored_0x734);
    if (__builtin_fabsf(values->field_0x734 - stored_0x734) >= 1.0f)
        SetValue(blackboard, TableId(0x1148), DefId(g_unk_7172758d30), base::reflection::ValueType<f32>, Value734(self));
    f32 stored_0x738 = 0.0f;
    GetFloat(blackboard, TableId(0x1148), DefId(g_unk_7172758d70), &stored_0x738);
    f32 value_0x738 = values->field_0x738;
    if (__builtin_fabsf(value_0x738 - stored_0x738) >= 1.0f)
        SetValue(blackboard, TableId(0x1148), DefId(g_unk_7172758d70), base::reflection::ValueType<f32>, value_0x738);
    SetValue(blackboard, TableId(0x1148), DefId(g_unk_7172758db0), base::reflection::ValueType<s32>, fn_7100dfb930());
    SetValue(blackboard, TableId(0x1148), DefId(g_unk_7172758cb0), base::reflection::ValueType<CRntString>, fn_7100dfb330(self));
    fn_7100ca7a60(self->field_0x1af8, blackboard, &static_cast<const CStrId&>(ScenarioSection(self)));
}

// The object fn_7100deba8c finds for `id` (with a copy of the flags), if it is of the class
// fn_7100d70c20 gives; else null.
UnkWeakTarget* fn_7100debbc8(UnkGameManager* self, const u64* id, const u32* flags) {
    alignas(8) u32 copy = *flags;
    auto* object = static_cast<base::reflection::ReflectedObject*>(fn_7100deba8c(self, id, &copy));
    if (object && !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20()))
        object = nullptr;
    return reinterpret_cast<UnkWeakTarget*>(object);
}

// The empty list returned for an id no object is registered under.

UnkGameManagerIdList* fn_7100de94cc(UnkGameManager* self, const u64* id) {
    UnkGameManagerIdLists& lists = self->field_0x2450;
    UnkGameManagerIdList* found = lists.Find(*id);
    return found != lists.values + lists.count ? found : &g_unk_71727bebc0;
}

// Requesting a scenario load (fn_7100df28d0) and resetting the scenario state (fn_7100dfe560). The reset calls
// fn_7100df28d0 and fn_7100df31b8, and its code depends on the compiler seeing both bodies in this file.
#include "game/CDropComponent.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU39.h"

struct UnkRecord_df25a0;
struct UnkReflRecord_ovb0106;
struct UnkTunable;

UnkRecord_df25a0* fn_7100df25a0(UnkRecord_df25a0* self, const UnkRecord_df25a0* other);
void fn_7100ad8550(UnkReflRecord_ovb0106* self);
void fn_7100ad8864(UnkReflRecord_ovb0106* self);

// The load record's members this function sets.
struct UnkLoadRecordFields_df28d0 {
    u8 pad_0x0[0x18];
    CRntString field_0x18;
    CRntString field_0x48;
    CRntString field_0x78;
    CStrId field_0xa8;
    u8 pad_0xb0[0x24];
    u32 field_0xd4;
    u8 field_0xd8;
    u8 field_0xd9;
    u8 pad_0xda[6];
    CRntString field_0xe0;
    u32 field_0x110;
    u32 pad_0x114;
    void* field_0x118;
    f32 field_0x120;
};
static_assert(__builtin_offsetof(UnkLoadRecordFields_df28d0, field_0xe0) == 0xe0, "layout");
static_assert(__builtin_offsetof(UnkLoadRecordFields_df28d0, field_0x120) == 0x120, "layout");

// A load record on the stack, built and destroyed by its out-of-line constructor and destructor.
struct UnkLoadRecord_df28d0 {
    alignas(8) u8 raw[0x128];

    UnkLoadRecord_df28d0() { fn_7100ad8550(reinterpret_cast<UnkReflRecord_ovb0106*>(this)); }
    ~UnkLoadRecord_df28d0() { fn_7100ad8864(reinterpret_cast<UnkReflRecord_ovb0106*>(this)); }
    UnkLoadRecordFields_df28d0& Fields() { return *reinterpret_cast<UnkLoadRecordFields_df28d0*>(raw); }
};

// The manager's pending load record (+0x4a0) and the flag set once a load was requested.
struct UnkGameManagerLoad_df28d0 {
    u8 pad_0x0[0x4a0];
    bool pending;  // 0x4a0
    u8 pad_0x4a1[0xf];
    bool field_0x4b0;
    u8 pad_0x4b1[7];
    CRntString scenario;  // 0x4b8
    CRntString field_0x4e8;
    u8 pad_0x518[0x60];
    u8 field_0x578;
    u8 field_0x579;
    u8 pad_0x57a[0x4d6];
    bool load_requested;  // 0xa50
};
static_assert(__builtin_offsetof(UnkGameManagerLoad_df28d0, field_0x578) == 0x578, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_df28d0, load_requested) == 0xa50, "layout");

static inline const char* Text(const CRntString& s) { return s.data ? s.data : g_empty_text; }

// Requests a scenario load: fills a load record with the scenario's strings, ids and values, copies it into the
// manager's pending record, marks it pending and tells the GUI scripts.
void fn_7100df28d0(UnkGameManager* manager, const CRntString& a, const CRntString& b, const CRntString& c,
                   const CStrId& id, u32 flag, const CRntString& d, const CStrId& e, u32 f, void* g, f32 h) {
    UnkGameManagerLoad_df28d0* self = reinterpret_cast<UnkGameManagerLoad_df28d0*>(manager);
    UnkLoadRecord_df28d0 record;
    UnkLoadRecordFields_df28d0& r = record.Fields();
    CRntString_Assign(&r.field_0x18, &a);
    CRntString_Assign(&r.field_0x48, &b);
    CRntString_Assign(&r.field_0x78, &c);
    r.field_0xa8 = e;
    r.field_0xd4 = flag;
    CRntString_Assign(&r.field_0xe0, &d);
    r.field_0x110 = f;
    r.field_0x118 = g;
    r.field_0x120 = h;
    r.field_0xd8 = self->field_0x578;
    r.field_0xd9 = self->field_0x579;
    fn_7100df25a0(reinterpret_cast<UnkRecord_df25a0*>(&self->pending),
                  reinterpret_cast<const UnkRecord_df25a0*>(&record));
    self->pending = true;
    self->field_0x4b0 = false;
    fn_7100000790("guicallbacks.OnLoadScenarioRequest", "sssb", Text(self->scenario), Text(self->field_0x4e8),
                  "Samus", self->field_0x578);
    self->load_requested = true;
    g_tunable_drop_component.bForceXParasiteDrop = false;
}

#include "game/UnkTU2523.h"

struct UnkPlayerInfo_lf0bf10;
void fn_7100f0bf10(UnkPlayerInfo_lf0bf10* self);
void fn_7100df2b68(void* self);
void fn_7100dff948(void* manager, u32 index);
void fn_71007c5b1c();

struct UnkBlackboardSlot_ldfe560 {
    CBlackboard blackboard;
    u8 pad_0xf0[0x58];
};
static_assert(sizeof(UnkBlackboardSlot_ldfe560) == 0x148, "layout");

struct UnkHandle_ldfe560 {
    u8 pad_0x0[0x10];
    UnkEntityGuarded* target;
};

struct UnkResetManager_ldfe560 {
    u8 pad_0x0[0x38];
    char field_0x38[1];
    u8 pad_0x39[0x608 - 0x39];
    UnkGameManagerSub_0x608* field_0x608;
    u8 pad_0x610[0x968 - 0x610];
    UnkBlackboardSlot_ldfe560 slots[21];  // 0x968
    u8 pad_0x2450[0x2478 - 0x2450];
    u8 field_0x2478[8];
    u8 pad_0x2480[0x2998 - 0x2480];
    UnkHandle_ldfe560* field_0x2998;
    UnkHandle_ldfe560* field_0x29a0;
    UnkHandle_ldfe560* field_0x29a8;
    UnkHandle_ldfe560* field_0x29b0;
    UnkHandle_ldfe560* field_0x29b8;
};
static_assert(__builtin_offsetof(UnkResetManager_ldfe560, slots) == 0x968, "layout");
static_assert(__builtin_offsetof(UnkResetManager_ldfe560, field_0x29b8) == 0x29b8, "layout");

static inline UnkEntityGuarded* TargetOf(UnkHandle_ldfe560* handle) {
    return handle ? handle->target : nullptr;
}

// Hands the players the blackboard they start from, resets the player's info and tells the watchers.
static inline void ResetPlayers(UnkResetManager_ldfe560* self, CBlackboard* blackboard) {
    UnkEntityGuarded* a = TargetOf(self->field_0x29b8);
    UnkEntityGuarded* c = a == TargetOf(self->field_0x2998) ? TargetOf(self->field_0x29a0) : TargetOf(self->field_0x2998);
    if (a)
        fn_7100d7b238(a, blackboard);
    if (c)
        fn_7100d7b238(c, blackboard);
    fn_7100f0bf10(reinterpret_cast<UnkPlayerInfo_lf0bf10*>(self->field_0x38));
    bool on = true;
    fn_71000303c0(reinterpret_cast<base::DeferredSet<base::DeferredCallback<bool>>*>(self->field_0x2478), &on);
}

static inline UnkMgr_0xf18* MusicManager() {
    UnkMgr_0xf18* manager = g_unk_71726bc560;
    if (!manager) {
        manager = static_cast<UnkMgr_0xf18*>(AllocateObject(0xf18, 0x3f));
        fn_7100fd3804(manager);
        g_unk_71726bc560 = manager;
    }
    return manager;
}

// Reads the string the property `def` names in the blackboard section `section` into `out`.
static inline bool ReadString_ldfe560(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                      CRntString* out) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), CStrId::Empty());
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        return fn_7100395c38(s, &qid.id, out);
    return false;
}

// Resets the scenario state: detaches the players from the scenario, restarts the music, resets the player info
// and, when the blackboard at `index` has the game section, reads three strings from it and loads that scenario.
void fn_7100dfe560(UnkResetManager_ldfe560* self, u32 index) {
    auto* manager = reinterpret_cast<UnkGameManager*>(self);
    CBlackboard* chosen = &self->slots[index].blackboard;
    fn_7100dff948(self, index);
    fn_7100df31b8(manager, false, true, 1, CStrId::Empty(), false);
    if (self->field_0x608) {
        if (self->field_0x2998 && self->field_0x2998->target)
            fn_71011a2a24(self->field_0x608, self->field_0x2998->target);
        if (self->field_0x29a0 && self->field_0x29a0->target)
            fn_71011a2a24(self->field_0x608, self->field_0x29a0->target);
    }
    fn_7100fdbd84(MusicManager(), 0);
    fn_7100fdb9e0(MusicManager(), 1, false, -1.0f, 0.5f);

    ResetPlayers(self, &self->slots[0].blackboard);
    fn_71007c5b1c();

    if (!fn_7101047208(chosen, GameManagerIdTable().field_0x1148))
        return;
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> scenario(g_empty_text);
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> spawn(g_empty_text);
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> target(g_empty_text);
    CStrId section = GameManagerIdTable().field_0x1bd0;
    bool ok = section.data->Key() != ~0ull && ReadString_ldfe560(chosen, section, g_unk_71727599d0, scenario.Str()) &&
              ReadString_ldfe560(chosen, section, g_unk_7172759a10, spawn.Str()) &&
              ReadString_ldfe560(chosen, section, g_unk_7172759a50, target.Str());
    fn_7100df2b68(self);
    if (ok)
        fn_7100df28d0(manager, *scenario.Str(), *spawn.Str(), *target.Str(), CStrId::Empty(), 1, CRntString(g_empty_text),
                      CStrId::Empty(), 0, nullptr, 0.0f);
}
