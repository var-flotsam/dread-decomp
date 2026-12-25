// Unit 2541 (the amiibo rewards): gives the reward of a scanned figure. The two "plus" figures raise the
// maximum life or the missiles the first time; every figure refills one of them by a drawn amount, unless
// its last scan's snapshot shows it was used already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CInventoryComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkBlob_u71.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkProfileSaveArg.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTypedValue.h"
#include "reflected/GUI/CAmiiboComposition.h"
#include "reflected/GUI/CIngameMenu.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::reflection::ReflectedObject;

extern "C" int rand();

struct UnkStrIdHandle;
void fn_7100ae986c(UnkStrIdHandle* self, const CStrId& id);
void fn_7101144104(UnkInventory* inventory, const CGameBBPropID& item, f32 amount, bool flag);

// Opens the message `text` in the amiibo menu.
void fn_7100af1c90(GUI::CAmiiboComposition* self, CStrId text);

// The player's life component.
struct UnkRefl_fn_7100a58cac;
template <>
ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100a58cac>(void*);

// Reads the block under the property `name` names into `out`.
struct UnkClone_fn_7100db20c4;
template <>
bool base::refl_GetKeyedValue<UnkClone_fn_7100db20c4>(char*, const base::UnkStrIdMember*, void*);

void fn_71000947d4(UnkBlob_u71* self);
char* fn_710006bc44(char* p0);
void fn_710006bc7c(char* p0);
u64 fn_710006bfa4(char* p0);  // the record's data

struct UnkRecordSource;
// Whether the record differs from the one the block `source` holds.
bool fn_7100db18e4(UnkNoArg, char* other, UnkRecordSource* source);

// The items the refills add to: ITEM_WEAPON_MISSILE_MAX and ITEM_WEAPON_MISSILE_CURRENT.
extern CStrId g_unk_71727bc9e8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727bc9f0 __attribute__((visibility("hidden")));

struct UnkAmiiboRewards_laf1044;

struct UnkPlayerItems_ldaf6dc {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
};

struct UnkPlayerLife_ldaf6dc {
    void** vtable;
    u8 pad_0x8[0x48];
    f32 max_life;  // 0x50
    f32 life;      // 0x54
    u8 pad_0x58[0x4c2];
    bool field_0x51a;

    void SetMaxLife(f32 value) {
        reinterpret_cast<void (*)(UnkPlayerLife_ldaf6dc*, f32)>(vtable[0x170 / 8])(this, value);
    }
};

// The record of the scan being rewarded (0xd0 bytes, on the heap).
struct UnkScanRecord_ldaf6dc {
    char* field_0x0;

    UnkScanRecord_ldaf6dc() { fn_710006bc44(Handle()); }
    ~UnkScanRecord_ldaf6dc() { fn_710006bc7c(Handle()); }
    char* Handle() { return reinterpret_cast<char*>(this); }
    const void* Data() { return reinterpret_cast<const void*>(fn_710006bfa4(Handle())); }
};

// A record as the block holds it.
struct UnkRecordBytes_ldaf6dc {
    u8 bytes[0xd0];
};

// A custom-data block, released when it goes out of scope.
struct UnkBlock_ldaf6dc {
    UnkBlob_u71 blob;

    UnkBlock_ldaf6dc() { fn_71000947d4(&blob); }
    ~UnkBlock_ldaf6dc() { Free(); }
    void Free() {
        if (blob.owns && blob.data) {
            fn_7100083c30(blob.data);
            blob.data = nullptr;
        }
    }
    void Allocate(u32 size) {
        Free();
        blob.data = nullptr;
        blob.size = 0;
        blob.owns = true;
        blob.data = AllocateArray(size, 0xf);
        blob.size = size;
    }
    void Store(UnkScanRecord_ldaf6dc& record) {
        Allocate(0xd0);
        auto* to = static_cast<UnkRecordBytes_ldaf6dc*>(blob.data);
        *to = *static_cast<const UnkRecordBytes_ldaf6dc*>(record.Data());
    }
};

// An item's qualified id as fn_7100ae986c builds it in place; only the id is released.
struct UnkItemHandle_ldaf6dc {
    StringPoolEntry* id;
    void* object;

    explicit UnkItemHandle_ldaf6dc(const CStrId& name) {
        fn_7100ae986c(reinterpret_cast<UnkStrIdHandle*>(this), name);
    }
    ~UnkItemHandle_ldaf6dc() {
        if (StringPool* pool = g_string_pool) {
            if (id && id != &pool->empty) {
                --id->ref_count;
                if (id->ref_count == 0) {
                    StringPool_Release(pool, id);
                    pool = g_string_pool;
                }
            }
            id = &pool->empty;
        }
    }
    const CGameBBPropID& Id() const { return *reinterpret_cast<const CGameBBPropID*>(this); }
};

template <class T>
static inline T* CastTo(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), T::refl_GetClass()) ? reinterpret_cast<T*>(object) : nullptr;
}

static inline const CStrId& Section() {
    return GameManagerIdTable().field_0x5a0;
}

static inline const CGameBBPropID& DefId(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    return qid;
}

// Reads the flag `name` of the section `section` into `out` (left as it is when the section is missing).
static inline void GetFlag(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name, bool* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &name.id, out);
}

// Reads the block `name` of the section `section` into `out`.
static inline void GetBlob(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                           UnkBlob_u71* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        base::refl_GetKeyedValue<UnkClone_fn_7100db20c4>(
            reinterpret_cast<char*>(s), reinterpret_cast<const base::UnkStrIdMember*>(&name.id), out);
}

// Sets the flag `name` of the section `section`, unless the blackboard is locked.
static inline void SetFlag(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name) {
    bool value = true;
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = &value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

// Stores the block `value` under `name` in the section `section`, unless the blackboard is locked.
static inline void SetBlob(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                           UnkBlob_u71* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = static_cast<const base::reflection::CType*>(fn_710000ffd0());
            v.value = value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

static inline f32 ItemAmount(UnkInventory* inventory, UnkPropertyEx<>& item) {
    return fn_7101142988(inventory, DefId(item), 0.0f);
}

static inline void AddItem(CStrId item, f32 amount) {
    UnkInventory* inventory = reinterpret_cast<UnkPlayerItems_ldaf6dc*>(fn_7100dec788(g_unk_7101d47310))->inventory;
    fn_7101144104(inventory, UnkItemHandle_ldaf6dc(item).Id(), amount, false);
}

static inline f32 RandomIn(f32 min, f32 max) {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)) * (max - min) + min;
}

// Draws one of three amounts, with the chances 30, 60 and 10 in a hundred.
static inline void DrawAmount(f32 small, f32 medium, f32 large, f32* amount) {
    *amount = 0.0f;
    f32 roll = RandomIn(0.0f, 100.0f);
    roll -= 30.0f;
    if (roll < 0.0f) {
        *amount = small;
        return;
    }
    roll -= 60.0f;
    if (roll < 0.0f) {
        *amount = medium;
        return;
    }
    roll -= 10.0f;
    if (roll < 0.0f)
        *amount = large;
}

// What of `amount` fits under `max`.
static inline f32 Fitting(f32 current, f32 amount, f32 max) {
    return current + amount > max ? max - current : amount;
}

static inline void SaveProfile() {
    UnkProfileSaveArg arg = {nullptr, nullptr};
    fn_7100df99f8(g_unk_7101d47310, 0, &arg, false);
}

// Returns 1 when the scan was taken, 0 when it was used already or there is nothing to give it to.
u32 fn_7100daf6dc(UnkAmiiboRewards_laf1044*, u32 reward) {
    u32 taken = 0;
    GUI::CIngameMenu* menu =
        CastTo<GUI::CIngameMenu>(reinterpret_cast<ReflectedObject*>(fn_7100deac84(g_unk_7101d47310)));
    ReflectedObject* object = reinterpret_cast<ReflectedObject*>(menu->amiibo_menu);
    GUI::CAmiiboComposition* composition = object ? CastTo<GUI::CAmiiboComposition>(object) : nullptr;
    if (composition) {
        UnkGameManager* manager = g_unk_7101d47310;
        UnkPlayer* player = fn_7100dec788(manager);
        if (!player)
            return 0;
        UnkInventory* inventory = reinterpret_cast<UnkPlayerItems_ldaf6dc*>(player)->inventory;
        if (inventory) {
            CBlackboard* archive = &manager->field_0x820;
            UnkScanRecord_ldaf6dc record;
            UnkBlock_ldaf6dc last;
            UnkRecordSource* last_source = reinterpret_cast<UnkRecordSource*>(&last.blob);
            taken = 1;

            switch (reward) {
            case 0:
                GetBlob(archive, Section(), DefId(g_unk_717275b188), &last.blob);
                if (fn_7100db18e4(UnkNoArg(), record.Handle(), last_source)) {
                    bool used = false;
                    UnkGameManager* game = g_unk_7101d47310;
                    GetFlag(archive, Section(), DefId(g_unk_717275b108), &used);
                    if (!used) {
                        fn_7100af1c90(composition,
                                      CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_ENERGY_REFILL_PLUS_TANK", true));
                        SetFlag(&game->field_0x968, Section(), DefId(g_unk_717275b108));
                        SetFlag(archive, Section(), DefId(g_unk_717275b108));
                        auto* life = reinterpret_cast<UnkPlayerLife_ldaf6dc*>(
                            base::reflection::refl_FindTyped<UnkRefl_fn_7100a58cac>(player));
                        if (life) {
                            life->field_0x51a = false;
                            f32 max = life->max_life + 100.0f;
                            f32 current = life->life + 100.0f;
                            life->SetMaxLife(max);
                            fn_7101160348(life, 100.0f);
                            life->field_0x51a = true;
                            f32 amount;
                            DrawAmount(50.0f, 100.0f, 200.0f, &amount);
                            f32 refill = Fitting(current, amount, max);
                            if (refill <= 0.0f) {
                                fn_7100af1c90(composition,
                                              CStrId("#GUI_AMIIBO_STATE_EFFECTS_ALREADY_ENERGY_FILLED", true));
                            } else {
                                if (amount == 50.0f)
                                    fn_7100af1c90(composition,
                                                  CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_ENERGY_REFILL_1", true));
                                else if (amount == 100.0f)
                                    fn_7100af1c90(composition,
                                                  CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_ENERGY_REFILL_2", true));
                                else if (amount == 200.0f)
                                    fn_7100af1c90(composition,
                                                  CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_ENERGY_REFILL_3", true));
                                fn_7101160348(life, refill);
                                UnkBlock_ldaf6dc scan;
                                scan.Store(record);
                                SetBlob(archive, Section(), DefId(g_unk_717275b188), &scan.blob);
                            }
                        }
                        SaveProfile();
                        return 1;
                    }
                }
                break;
            case 1:
                GetBlob(archive, Section(), DefId(g_unk_717275b1c8), &last.blob);
                if (fn_7100db18e4(UnkNoArg(), record.Handle(), last_source)) {
                    bool used = false;
                    UnkGameManager* game = g_unk_7101d47310;
                    GetFlag(archive, Section(), DefId(g_unk_717275b148), &used);
                    if (!used) {
                        fn_7100af1c90(composition,
                                      CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_AMMO_REFILL_PLUS_TANK", true));
                        SetFlag(&game->field_0x968, Section(), DefId(g_unk_717275b148));
                        SetFlag(archive, Section(), DefId(g_unk_717275b148));
                        AddItem(g_unk_71727bc9e8, 10.0f);
                        AddItem(g_unk_71727bc9f0, 10.0f);
                        f32 amount;
                        DrawAmount(15.0f, 30.0f, 60.0f, &amount);
                        f32 max = ItemAmount(inventory, g_unk_717275a218);
                        f32 current = ItemAmount(inventory, g_unk_717275a1d8);
                        f32 refill = Fitting(current, amount, max);
                        if (refill <= 0.0f) {
                            fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_ALREADY_AMMO_FILLED", true));
                        } else {
                            if (amount == 15.0f)
                                fn_7100af1c90(composition,
                                              CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_AMMO_REFILL_1", true));
                            else if (amount == 30.0f)
                                fn_7100af1c90(composition,
                                              CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_AMMO_REFILL_2", true));
                            else if (amount == 60.0f)
                                fn_7100af1c90(composition,
                                              CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_AMMO_REFILL_3", true));
                            AddItem(g_unk_71727bc9f0, refill);
                            UnkBlock_ldaf6dc scan;
                            scan.Store(record);
                            SetBlob(archive, Section(), DefId(g_unk_717275b1c8), &scan.blob);
                        }
                        SaveProfile();
                        return 1;
                    }
                }
                break;
            case 2:
                GetBlob(archive, Section(), DefId(g_unk_717275b208), &last.blob);
                break;
            case 3:
                GetBlob(archive, Section(), DefId(g_unk_717275b248), &last.blob);
                break;
            case 4:
                GetBlob(archive, Section(), DefId(g_unk_717275b288), &last.blob);
                break;
            case 5:
                GetBlob(archive, Section(), DefId(g_unk_717275b2c8), &last.blob);
                break;
            case 6:
                GetBlob(archive, Section(), DefId(g_unk_717275b308), &last.blob);
                break;
            case 7:
                GetBlob(archive, Section(), DefId(g_unk_717275b348), &last.blob);
                break;
            }

            if (fn_7100db18e4(UnkNoArg(), record.Handle(), last_source)) {
                UnkBlock_ldaf6dc scan;
                scan.Store(record);
                switch (reward) {
                case 0:
                case 2:
                case 4:
                case 6: {
                    f32 amount;
                    DrawAmount(50.0f, 100.0f, 200.0f, &amount);
                    f32 max = ItemAmount(inventory, g_unk_717275a058);
                    f32 current = ItemAmount(inventory, g_unk_717275a118);
                    f32 refill = Fitting(current, amount, max);
                    if (refill <= 0.0f) {
                        fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_ALREADY_ENERGY_FILLED", true));
                    } else {
                        if (amount == 50.0f)
                            fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_ENERGY_REFILL_1", true));
                        else if (amount == 100.0f)
                            fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_ENERGY_REFILL_2", true));
                        else if (amount == 200.0f)
                            fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_ENERGY_REFILL_3", true));
                        void* life = base::reflection::refl_FindTyped<UnkRefl_fn_7100a58cac>(player);
                        if (refill > 0.0f && life)
                            fn_7101160348(life, refill);
                        switch (reward) {
                        case 0:
                            SetBlob(archive, Section(), DefId(g_unk_717275b188), &scan.blob);
                            break;
                        case 2:
                            SetBlob(archive, Section(), DefId(g_unk_717275b208), &scan.blob);
                            break;
                        case 4:
                            SetBlob(archive, Section(), DefId(g_unk_717275b288), &scan.blob);
                            break;
                        case 6:
                            SetBlob(archive, Section(), DefId(g_unk_717275b308), &scan.blob);
                            break;
                        }
                        SaveProfile();
                    }
                    break;
                }
                case 1:
                case 3:
                case 5:
                case 7: {
                    f32 amount;
                    DrawAmount(15.0f, 30.0f, 60.0f, &amount);
                    f32 max = ItemAmount(inventory, g_unk_717275a218);
                    f32 current = ItemAmount(inventory, g_unk_717275a1d8);
                    f32 refill = Fitting(current, amount, max);
                    if (refill <= 0.0f) {
                        fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_ALREADY_AMMO_FILLED", true));
                    } else {
                        if (amount == 15.0f)
                            fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_AMMO_REFILL_1", true));
                        else if (amount == 30.0f)
                            fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_AMMO_REFILL_2", true));
                        else if (amount == 60.0f)
                            fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_AMMO_REFILL_3", true));
                        AddItem(g_unk_71727bc9f0, refill);
                        switch (reward) {
                        case 1:
                            SetBlob(archive, Section(), DefId(g_unk_717275b1c8), &scan.blob);
                            break;
                        case 3:
                            SetBlob(archive, Section(), DefId(g_unk_717275b248), &scan.blob);
                            break;
                        case 5:
                            SetBlob(archive, Section(), DefId(g_unk_717275b2c8), &scan.blob);
                            break;
                        case 7:
                            SetBlob(archive, Section(), DefId(g_unk_717275b348), &scan.blob);
                            break;
                        }
                        SaveProfile();
                    }
                    break;
                }
                }
            } else {
                fn_7100af1c90(composition, CStrId("#GUI_AMIIBO_STATE_EFFECTS_APPLY_ALREADY_USED", true));
                taken = 0;
            }
        }
    }
    return taken;
}
