// CSubAreaManager's unit (tools/tu_map.py unit 2577): releases what a sub-area change drops. The interface and
// the entities forget the change's ids, which leave the manager's own lists; the rumble, the main camera's
// animated controller and the render passes are reset; then the change's files are released and the new ones
// loaded. Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimatedCameraCtrl.h"
#include "game/CBombGun.h"
#include "game/CCameraComponent.h"
#include "game/CSpawnGroupComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModelManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSubAreaEntity.h"
#include "game/UnkSubAreaEntityList.h"
#include "game/UnkSubAreaGuiCache.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU315.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;
using base::input::UnkRumbleManager;
using base::reflection::ReflectedObject;

struct UnkSubAreaMgr_lee8ea4 {
    u8 pad_0x0[0x338];
    CRntVector<CStrId> field_0x338;
    CRntVector<CFilePathStrId> field_0x360;
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee8ea4, field_0x360) == 0x360, "layout");

struct UnkIdSet_lee8ea4 {
    CRntVector<CStrId> field_0x0;
    u8 pad_0x28[0x50];
    CRntVector<CFilePathStrId> field_0x78;
};
static_assert(__builtin_offsetof(UnkIdSet_lee8ea4, field_0x78) == 0x78, "layout");

struct UnkSubAreaMgrPaths_lee9488;
struct UnkSubAreaSetup_lee9488;
struct UnkSubAreaMgr_b190_ee96f0;
struct UnkIdSource_b190;
struct UnkSubAreaMgrPaths_lee98d4;
struct UnkSubAreaSetup_lee98d4;
struct UnkCamComponent_l0e3940;
struct UnkGameManagerSub_0x608;

bool fn_710119e684(UnkSubAreaGuiCache* self, const base::UnkStrIdMember* id, bool flag);
bool fn_710119d9b8(UnkSubAreaGuiCache* self, const base::UnkStrIdMember* id, bool flag);
void fn_710111b138(base::reflection::ReflectedObject* component, const base::UnkStrIdMember* id);
void fn_71010e3940(UnkCamComponent_l0e3940* self);
void fn_71011a2e1c(UnkGameManagerSub_0x608* env);
void fn_7100ee9488(UnkSubAreaMgrPaths_lee9488* self, UnkSubAreaSetup_lee9488* setup);
void fn_7100ee96f0(UnkSubAreaMgr_b190_ee96f0* self, UnkIdSource_b190* source);
void fn_7100ee98d4(UnkSubAreaMgrPaths_lee98d4* self, UnkSubAreaSetup_lee98d4* setup);
void fn_7100ee7134(UnkIdSet* self);
void fn_7100ee8ea4(CSubAreaManager* self, UnkIdSet* set);

// The singleton, created on first use.
template <class T>
static inline T* Instance(T*& instance, void (*construct)(T*)) {
    if (!instance) {
        T* object = static_cast<T*>(AllocateObject(sizeof(T), 0x3f));
        construct(object);
        instance = object;
    }
    return instance;
}

// Releases the id at `index` and moves the later ones down.
template <class Id>
static inline void EraseId(CRntVector<Id>& ids, u32 index) {
    if (index < ids.count) {
        ids.data[index].~Id();
        for (u32 i = index; i < ids.count - 1; ++i) {
            Id::MoveConstruct(ids.data + i, *(ids.data + i + 1));
            (ids.data + i + 1)->~Id();
        }
        ids.count = ids.count - 1;
    }
}

template <class Id>
static inline void RemoveId(CRntVector<Id>& ids, const Id& id) {
    u32 count = ids.count;
    for (u64 i = 0; i != count; ++i) {
        if (ids.data[i] == id) {
            EraseId(ids, i);
            break;
        }
    }
}

static inline const base::UnkStrIdMember* Member(const CStrId* id) {
    return reinterpret_cast<const base::UnkStrIdMember*>(id);
}

// Resets the camera's animated controller, stopping it when it is the current one, and drops finished ones.
static inline void ResetCamera(void* camera) {
    UnkCameraCtrl* ctrl = fn_71010e389c(camera, &GameManagerIdTable().field_0x7c8);
    if (ctrl && ctrl->vf_0x0() == fn_71010e7f90() && fn_71010e2080(camera) == ctrl) {
        fn_71010ea4fc(ctrl);
        reinterpret_cast<void (*)(UnkCameraCtrl*)>(ctrl->vtable[0x38 / 8])(ctrl);
    }
    fn_71010e3940(static_cast<UnkCamComponent_l0e3940*>(camera));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100ee8ea4(CSubAreaManager* manager, UnkIdSet* change) {
    UnkSubAreaMgr_lee8ea4* self = reinterpret_cast<UnkSubAreaMgr_lee8ea4*>(manager);
    UnkIdSet_lee8ea4* set = reinterpret_cast<UnkIdSet_lee8ea4*>(change);
    UnkGameManager* gm = g_unk_7101d47310;
    UnkSubAreaGuiCache* cache = Instance(g_unk_71727254f8, fn_710119d484);
    UnkModelManager* models = Instance(g_unk_71726b0cd8, fn_71011a870c);
    fn_71011aa820(models);

    void* gui = g_unk_7101d47330;
    for (const CFilePathStrId& path : set->field_0x78) {
        fn_710119a110(gui, reinterpret_cast<const base::UnkStrIdMemberOf<g_file_path_pool>*>(&path));
        RemoveId(self->field_0x360, path);
    }
    for (const CStrId& id : set->field_0x0) {
        fn_710119e684(cache, Member(&id), true);
        RemoveId(self->field_0x338, id);
    }
    fn_7100de6ee8(gm);
    for (const CStrId& id : set->field_0x0)
        fn_710119d9b8(cache, Member(&id), true);
    fn_7100de6ee8(gm);

    UnkSubAreaEntityList* entities = fn_7101119514();
    for (u32 i = 0; i < entities->count; ++i) {
        UnkSubAreaEntity* entity = entities->data[i];
        ReflectedObject* group = entity ? entity->field_0x10 : nullptr;
        if (group && !fn_710009d50c(group->refl_GetDynamicClass(), fn_7101117478()))
            group = nullptr;
        for (const CStrId& id : set->field_0x0)
            fn_710111b138(group, Member(&id));
    }
    fn_71011aa820(models);

    fn_7100073f48(Instance(g_unk_7101d47348, fn_71000733e4), true, false);
    void* camera = fn_7100defcec(g_unk_7101d47310);
    if (camera && !fn_7100deac04(g_unk_7101d47310))
        ResetCamera(camera);
    if (UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608)
        fn_71011a2e1c(scenario);
    UnkRenderManager* render = g_unk_7101d47300;
    fn_7100219210(reinterpret_cast<char*>(render));
    fn_71002191a4(render, 4);

    fn_7100ee9488(reinterpret_cast<UnkSubAreaMgrPaths_lee9488*>(self), reinterpret_cast<UnkSubAreaSetup_lee9488*>(set));
    fn_7100ee96f0(reinterpret_cast<UnkSubAreaMgr_b190_ee96f0*>(self), reinterpret_cast<UnkIdSource_b190*>(set));
    fn_7100ee98d4(reinterpret_cast<UnkSubAreaMgrPaths_lee98d4*>(self), reinterpret_cast<UnkSubAreaSetup_lee98d4*>(set));
    fn_7100ee7134(change);
}
