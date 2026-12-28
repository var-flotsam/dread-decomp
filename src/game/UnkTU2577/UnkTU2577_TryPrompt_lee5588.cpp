// CSubAreaManager's unit (tools/tu_map.py unit 2577): starts the player's sub-area action when nothing forbids
// it. The game must be in its INGAME mode with no animated or free camera, and the player free, standing where
// the navigation mesh has nothing in the way; the cell found is kept.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CForcedMovementAreaComponent.h"
#include "game/CGrabComponent.h"
#include "game/CInputComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU367.h"
#include "game/UnkTU372.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct CSubAreaManager;
struct UnkGrappleComponent;
struct UnkMagnetGloveState3;
bool fn_710081b434(UnkGrappleComponent* self);
bool fn_71009ae954(UnkMagnetGloveState3* self);
ReflectedObject* fn_71008a86a8(void* owner);

struct UnkSubAreaMgr_lee5588 {
    u8 pad_0x0[0xae1];
    bool field_0xae1;
    u16 field_0xae2;  // the navigation cell the player stood on
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee5588, field_0xae2) == 0xae2, "layout");

struct UnkGameManager_lee5588 {
    u8 pad_0x0[0x4a0];
    bool field_0x4a0;
};

struct UnkGameMode_lee5588 {
    void** vtable;
    char name[1];

    bool vf_0x68() { return reinterpret_cast<bool (*)(UnkGameMode_lee5588*)>(vtable[0x68 / 8])(this); }
};

// A reference through a handle that holds the object at +0x10.
template <class T>
struct UnkHandle_lee5588 {
    u8 pad_0x0[0x10];
    T* object;
};
template <class T>
struct UnkRef_lee5588 {
    UnkHandle_lee5588<T>* handle;

    T* Get() const { return handle ? handle->object : nullptr; }
    T* operator->() const { return handle->object; }
};

struct UnkGrappleLink_lee5588 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
};
struct UnkGrapple_lee5588 {
    u8 pad_0x0[0x490];
    UnkGrappleLink_lee5588* field_0x490;
};
struct UnkGrappleGun_lee5588 {
    u8 pad_0x0[0x1888];
    UnkRef_lee5588<UnkGrapple_lee5588> field_0x1888;
};

struct UnkMoveMode_lee5588 {
    u8 pad_0x0[0x10];
    u32 kind;
};
// Where the first mode of `kind` is, or null.
static inline UnkMoveMode_lee5588** FindKind(UnkMoveMode_lee5588** first, UnkMoveMode_lee5588** last, u32 kind) {
    for (; first != last; ++first) {
        if ((*first)->kind == kind)
            return first;
    }
    return nullptr;
}

// An array with its elements in place, after the count.
struct UnkMoveModes_lee5588 {
    u32 count;
    u8 storage[0xe * 8];

    UnkMoveMode_lee5588** begin() { return reinterpret_cast<UnkMoveMode_lee5588**>(storage); }
    UnkMoveMode_lee5588** end() { return begin() + count; }

    UnkMoveMode_lee5588* Find(u32 kind) {
        if (kind > 0xe)
            return nullptr;
        UnkMoveMode_lee5588** slot = FindKind(begin(), end(), kind);
        return slot ? *slot : nullptr;
    }
};

struct UnkMovement_lee5588 {
    void** vtable;
    u8 pad_0x8[0x7b1];
    bool field_0x7b9;
    u8 pad_0x7ba[0x254e];
    UnkMoveMode_lee5588* mode;
    u8 pad_0x2d10[0x8];
    UnkMoveModes_lee5588 modes;

    bool vf_0x178() { return reinterpret_cast<bool (*)(UnkMovement_lee5588*)>(vtable[0x178 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkMovement_lee5588, field_0x7b9) == 0x7b9, "layout");
static_assert(__builtin_offsetof(UnkMovement_lee5588, mode) == 0x2d08, "layout");
static_assert(__builtin_offsetof(UnkMovement_lee5588, modes) == 0x2d18, "layout");

struct UnkShape_lee5588 {
    void** vtable;
    u8 pad_0x8[0x38];
    base::math::CVector2D min;
    base::math::CVector2D max;
    u8 pad_0x50[0x10];
    bool dirty;

    void vf_0x98() { reinterpret_cast<void (*)(UnkShape_lee5588*)>(vtable[0x98 / 8])(this); }
};

struct UnkPrompt_lee5588 {
    void** vtable;

    void vf_0x180(bool a, bool b) {
        reinterpret_cast<void (*)(UnkPrompt_lee5588*, bool, bool)>(vtable[0x180 / 8])(this, a, b);
    }
};

struct UnkPlayer_lee5588 {
    u8 pad_0x0[0x1c0];
    UnkPrompt_lee5588* field_0x1c0;
    u8 pad_0x1c8[0x10];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x20];
    UnkMovement_lee5588* movement;  // 0x200
    u8 pad_0x208[0x18];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x38];
    void* grab;  // 0x260
    u8 pad_0x268[0x40];
    UnkAuraGunOwner* guns;  // 0x2a8
};
static_assert(__builtin_offsetof(UnkPlayer_lee5588, guns) == 0x2a8, "layout");

// An entity standing on a tile.
struct UnkTileEntity_lee5588 {
    u8 pad_0x0[0x1b2];
    bool field_0x1b2;
    u8 pad_0x1b3[0x6d];
    UnkAnimationComponent* animation;  // 0x220
};
struct UnkTileEntityRef_lee5588 {
    u8 pad_0x0[0x8];
    UnkRef_lee5588<UnkTileEntity_lee5588> entity;
    u8 pad_0x10[0x8];
};
struct UnkTile_lee5588 {
    u8 pad_0x0[0x124];
    u32 count;
    u8 storage[sizeof(UnkTileEntityRef_lee5588)];  // the entities, in place

    UnkTileEntityRef_lee5588* begin() { return reinterpret_cast<UnkTileEntityRef_lee5588*>(storage); }
    UnkTileEntityRef_lee5588* end() { return begin() + count; }
};
struct UnkCell_lee5588 {
    u8 pad_0x0[0x68];
    UnkTile_lee5588* tile;
};
struct UnkTileQuery_lee5588 {
    u8 pad_0x0[0x40];
    f32 field_0x40;
};

struct UnkDoorPart_lee5588 {
    u8 pad_0x0[0x118];
    f32 field_0x118;
    u8 pad_0x11c[0x128];
    f32 field_0x244;
    f32 field_0x248;
    f32 field_0x24c;
};

struct UnkModeOwner_lee5588 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
};
struct UnkModeGlobals_lee5588 {
    u8 pad_0x0[0x18];
    UnkModeOwner_lee5588* field_0x18;
    u8 pad_0x20[0x98];
    bool field_0xb8;
};

// The id table's "open" slot, inside a gap of its placeholder layout.
struct UnkIdTableOpen_lee5588 {
    u8 pad_0x0[0x1b28];
    CStrId open;
};

template <const base::reflection::CClass* (*GetClass)()>
static inline bool IsA(void* object) {
    return fn_710009d50c(static_cast<ReflectedObject*>(object)->refl_GetDynamicClass(), GetClass());
}

static inline UnkNavMeshManager* NavMeshManager() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return g_unk_71726a4510;
}

static inline bool NameContains(const CStrId& id, const char* text) {
    ++id.data->reads;
    const CRntString& name = id.data->String();
    return id.data != &g_string_pool->empty && CRntString_Contains(&name, text);
}

void fn_7100ee5588(CSubAreaManager* manager) {
    UnkSubAreaMgr_lee5588* self = reinterpret_cast<UnkSubAreaMgr_lee5588*>(manager);
    if (reinterpret_cast<UnkGameManager_lee5588*>(g_unk_7101d47310)->field_0x4a0)
        return;
    if (CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310)) {
        if (ReflectedObject* ctrl = fn_71010e37f4(camera)) {
            if (IsA<fn_71010e7f90>(ctrl))
                return;
            if (IsA<fn_71010eee94>(ctrl))
                return;
        }
    }
    UnkGameMode_lee5588* mode = static_cast<UnkGameMode_lee5588*>(g_unk_7101d47310->field_0x498);
    if (!mode || StringBuffer_Differs(mode->name, "INGAME") || mode->vf_0x68())
        return;
    if (fn_7101196fd8(g_unk_7101d47330))
        return;
    UnkPlayer_lee5588* player = reinterpret_cast<UnkPlayer_lee5588*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    if (player->input && fn_710087238c(player->input))
        return;
    if (player->grab && fn_710113d83c(player->grab))
        return;

    u16 cell = 0xffff;
    if (UnkMovement_lee5588* movement = player->movement) {
        UnkShape_lee5588* shape =
            reinterpret_cast<UnkShape_lee5588*>(fn_7100976588(reinterpret_cast<UnkFlagged*>(movement)));
        if (shape) {
            if (IsA<fn_71009dda1c>(movement)) {
                if (movement->vf_0x178())
                    return;
                if (UnkAuraGunOwner* guns = player->guns) {
                    UnkGrappleGun_lee5588* gun = reinterpret_cast<UnkGrappleGun_lee5588*>(
                        fn_710030c5fc(guns, GameManagerIdTable().field_0x1240));
                    UnkGrapple_lee5588* grapple = gun ? gun->field_0x1888.Get() : nullptr;
                    if (grapple && !(grapple->field_0x490 && grapple->field_0x490->field_0x10 == 1) &&
                        !fn_710081b434(reinterpret_cast<UnkGrappleComponent*>(grapple)))
                        return;
                }
                UnkMoveMode_lee5588* glove = movement->modes.Find(fn_71009a60fc());
                if (glove && movement->mode == glove && fn_71009ae954(reinterpret_cast<UnkMagnetGloveState3*>(glove)))
                    return;
            } else if (IsA<fn_710093b204>(movement)) {
                UnkAnimationComponent* animation = player->animation;
                if (animation && fn_710117b348(animation, fn_7100c4041c()))
                    return;
            }
            if (UnkNavMesh* mesh = NavMeshManager()->navmesh) {
                if (shape->dirty)
                    shape->vf_0x98();
                base::math::CVector2D center = (shape->min + shape->max) * 0.5f;
                cell = CNavMesh_FindCellIndexAtPoint(mesh, &center, 1);
                if (cell != 0xffff) {
                    if (IsA<fn_71010d68bc>(movement) && movement->field_0x7b9)
                        return;
                    UnkNavMeshCell* nav_cell = fn_710027a328(mesh, cell);
                    if (fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(nav_cell), 0x10))
                        return;
                    if (UnkTile_lee5588* tile = reinterpret_cast<UnkCell_lee5588*>(nav_cell)->tile) {
                        if (fn_71002b007c(nav_cell)) {
                            UnkTileQuery_lee5588* query = reinterpret_cast<UnkTileQuery_lee5588*>(fn_71002b37d8(tile));
                            if (query && query->field_0x40 > 0.0f)
                                return;
                        }
                        if (tile->count != 0) {
                            for (UnkTileEntityRef_lee5588 *it = tile->begin(), *last = tile->end(); it != last; ++it) {
                                UnkTileEntity_lee5588* entity = it->entity.Get();
                                if (!entity)
                                    continue;
                                if (!entity->field_0x1b2 || fn_71007ea250(reinterpret_cast<UnkWeakTarget*>(entity)))
                                    return;
                                UnkDoorPart_lee5588* door =
                                    reinterpret_cast<UnkDoorPart_lee5588*>(fn_71008a86a8(it->entity.Get()));
                                if (door) {
                                    if (!IsNear(door->field_0x244, 0.0f) || !IsNear(door->field_0x248, 0.0f) ||
                                        !IsNear(door->field_0x24c, 0.0f) || !IsNear(door->field_0x118, 0.0f))
                                        return;
                                    UnkAnimationComponent* animation = it->entity->animation;
                                    if (animation &&
                                        fn_710117ae38(animation,
                                                      reinterpret_cast<UnkIdTableOpen_lee5588&>(GameManagerIdTable())
                                                          .open.data->Key(),
                                                      true))
                                        return;
                                }
                                if (ReflectedObject* block =
                                        reinterpret_cast<ReflectedObject*>(fn_710054a2cc(it->entity.Get()))) {
                                    void** vtable = *reinterpret_cast<void***>(block);
                                    if (reinterpret_cast<bool (*)(ReflectedObject*)>(vtable[0x180 / 8])(block))
                                        return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (NameContains(*fn_7100de9bf8(g_unk_7101d47310), "_gym"))
        return;
    UnkModeGlobals_lee5588* globals = reinterpret_cast<UnkModeGlobals_lee5588*>(g_unk_71726bc570);
    if (globals->field_0xb8 && globals->field_0x18 && globals->field_0x18->field_0x10 == 3)
        return;
    if (UnkPrompt_lee5588* prompt = player->field_0x1c0) {
        self->field_0xae1 = true;
        self->field_0xae2 = cell;
        prompt->vf_0x180(true, false);
    }
}
