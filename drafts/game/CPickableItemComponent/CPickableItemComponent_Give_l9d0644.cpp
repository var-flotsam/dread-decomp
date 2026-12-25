// CPickableItemComponent's unit (tools/tu_map.py unit 1493): gives the item to the player: raises its amount in the
// inventory, or the field it names of the player's component, refills the current amount as its kind says, runs the
// item's script and tells the listeners.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/CInventoryComponent.h"
#include "game/CPickableItemComponent.h"
#include "game/CPullableGrapplePointComponent.h"
#include "game/GUI/CIngameMenu.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU0.h"
#include "game/UnkTU112.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;

class CAbilityComponent;
struct UnkPickableItem_l9d1b8c;
struct UnkPickList_ovb0094;
struct UnkClone_fn_71009d45d8;
void fn_7101144104(UnkInventory* inventory, const CGameBBPropID& item, f32 amount, bool flag);
void fn_71009d1b8c(UnkPickableItem_l9d1b8c* self, CBlackboard* board, bool found);
bool fn_71002fdbc0(CAbilityComponent* self, bool);
// Calls the listeners of `set` with `arg`.
void fn_71009d45d8(void* set, const void* arg);

// How a picked item refills the current amount.
enum UnkRefillKind_l9d0644 : s32 {
    kRefillNone = 0,
    kRefillTank = 1,
    kRefillFull = 2,
    kRefillCustom = 3,
};

// Anything with a name at 0x30 (the player, the item's owner).
struct UnkNamed_l9d0644 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkPlayer_l9d0644 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
};

// The manager's listeners of a new item.
struct UnkManager_l9d0644 {
    u8 pad_0x0[0x1d28];
    u8 on_item[0x8];  // 0x1d28
};

struct UnkPickableItem_l9d0644 {
    u8 pad_0x0[0x30];
    UnkNamed_l9d0644* owner;  // 0x30
    u8 pad_0x38[0x98 - 0x38];
    CStrId item_id;            // 0x98
    CStrId current_amount_id;  // 0xa0
    f32 quantity;              // 0xa8
    f32 custom_refill;         // 0xac
    s32 refill_kind;           // 0xb0
    CStrId component_name;     // 0xb8
    u8 pad_0xc0[0xf0 - 0xc0];
    CRntString on_picked_script;  // 0xf0
    CStrId tag;                   // 0x120
    bool announced;               // 0x128
    bool goes_to_inventory;       // 0x129
    bool has_on_picked_script;    // 0x12a
    u8 pad_0x12b[0x1b2 - 0x12b];
    bool picked_up;  // 0x1b2
    u8 pad_0x1b3[0x1d0 - 0x1b3];
    u8 on_item_picked[0x8];  // 0x1d0
};
static_assert(__builtin_offsetof(UnkPickableItem_l9d0644, on_picked_script) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkPickableItem_l9d0644, on_item_picked) == 0x1d0, "layout");

// A reflected field (0xb0 bytes), and a class as the lookup sees it: its fields and their name hashes.
struct UnkItemField_l9d0644 {
    u8 pad_0x0[0xb0];
};

struct UnkItemClass_l9d0644 {
    u8 pad_0x0[0xe8];
    UnkItemField_l9d0644* fields;  // 0xe8
    u64* keys;                     // 0xf0
    u32 count;                     // 0xf8

    UnkItemField_l9d0644* End() { return fields + count; }
    UnkItemField_l9d0644* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    // The field with that name hash, null when there is none.
    UnkItemField_l9d0644* FindField(u64 key) {
        UnkItemField_l9d0644* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

struct UnkItemValue_l9d0644 {
    const base::reflection::CType* type;
    void* value;
};

static inline UnkItemClass_l9d0644* ClassOf_l9d0644(ReflectedObject* object) {
    return const_cast<UnkItemClass_l9d0644*>(reinterpret_cast<const UnkItemClass_l9d0644*>(object->refl_GetDynamicClass()));
}

// Reads the object's float field of that name.
static inline bool GetField_l9d0644(ReflectedObject* object, u64 key, f32* out) {
    UnkItemClass_l9d0644* cls = ClassOf_l9d0644(object);
    UnkReflTypedPtr typed;
    typed.type = reinterpret_cast<char*>(ClassOf_l9d0644(object));
    typed.ptr = object;
    UnkItemValue_l9d0644 value = {base::reflection::ValueType<f32>(), out};
    if (UnkItemField_l9d0644* field = cls->FindField(key)) {
        ReadReflectedFieldIntoTypedRef(reinterpret_cast<UnkReflField*>(field),
                                       reinterpret_cast<const UnkReflFieldObject*>(&typed),
                                       reinterpret_cast<UnkReflValueArg*>(&value));
        return true;
    }
    return false;
}

// Sets the object's float field of that name.
static inline bool SetField_l9d0644(ReflectedObject* object, u64 key, const f32& number) {
    UnkItemClass_l9d0644* cls = ClassOf_l9d0644(object);
    UnkReflTypedPtr typed;
    typed.type = reinterpret_cast<char*>(ClassOf_l9d0644(object));
    typed.ptr = object;
    UnkItemValue_l9d0644 value = {base::reflection::ValueType<f32>(), const_cast<f32*>(&number)};
    if (UnkItemField_l9d0644* field = cls->FindField(key)) {
        SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field),
                               reinterpret_cast<const UnkReflFieldObject*>(&typed),
                               reinterpret_cast<UnkReflValueArg*>(&value));
        return true;
    }
    return false;
}

static inline const CGameBBPropID& PropId_l9d0644(const UnkStrIdHandle& handle) {
    return reinterpret_cast<const CGameBBPropID&>(handle);
}

// The id's text as a string; reading it counts a use of the string.
static inline const CRntString& StringOf_l9d0644(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

static inline bool IsEmpty_l9d0644(const CStrId& id) { return &g_string_pool->empty == id.data; }

void fn_71009d0644(UnkPickableItem_l9d0644* self) {
    self->picked_up = true;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (self->goes_to_inventory) {
        if (!IsEmpty_l9d0644(self->item_id) && __builtin_fabsf(self->quantity) > 1.1920929e-07f) {
            UnkStrIdHandle item(self->item_id);
            if (UnkInventory* inventory = reinterpret_cast<UnkPlayer_l9d0644*>(player)->inventory) {
                if (self->announced) {
                    fn_71009d45d8(reinterpret_cast<UnkManager_l9d0644*>(g_unk_7101d47310)->on_item, &item);
                    f32 owned = fn_7101142928(inventory, PropId_l9d0644(item));
                    fn_7101142a28(inventory, PropId_l9d0644(item), true, true, true,
                                  self->quantity + __builtin_fabsf(owned), 0.0f);
                    fn_7100b30454(fn_7100deac84(g_unk_7101d47310), item);
                } else {
                    fn_7101144104(inventory, PropId_l9d0644(item), self->quantity, true);
                }
                if (!IsEmpty_l9d0644(self->current_amount_id)) {
                    UnkStrIdHandle current(self->current_amount_id);
                    switch (self->refill_kind) {
                    case kRefillFull: {
                        // To the maximum: the item of the same name with "MAX" for "CURRENT".
                        UnkStrIdHandle max(CStrId(
                            *ReplaceAllSubstrings(&StringOf_l9d0644(current.id), "CURRENT", "MAX").Str(), true));
                        fn_7101142a28(inventory, PropId_l9d0644(current), true, true, true,
                                      fn_7101142928(inventory, PropId_l9d0644(max)), 0.0f);
                        break;
                    }
                    case kRefillTank:
                        fn_7101144104(inventory, PropId_l9d0644(current), self->quantity, true);
                        break;
                    case kRefillCustom:
                        fn_7101144104(inventory, PropId_l9d0644(current), self->custom_refill, true);
                        break;
                    }
                }
            }
        }
    } else {
        ReflectedObject* component = fn_710023341c(player, self->component_name);
        if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_71010c23d0())) {
            f32 most;
            GetField_l9d0644(component, self->item_id.data->Key(), &most);
            SetField_l9d0644(component, self->item_id.data->Key(), most + self->quantity);
            switch (self->refill_kind) {
            case kRefillFull:
                SetField_l9d0644(component, self->current_amount_id.data->Key(), most + self->quantity);
                break;
            case kRefillTank: {
                f32 current = 0.0f;
                GetField_l9d0644(component, self->current_amount_id.data->Key(), &current);
                current = self->quantity + current;
                SetField_l9d0644(component, self->current_amount_id.data->Key(), current);
                break;
            }
            }
        }
    }

    UnkNamed_l9d0644* actor = reinterpret_cast<UnkNamed_l9d0644*>(fn_7100dec788(g_unk_7101d47310));
    if (self->has_on_picked_script && actor)
        fn_7100000790(self->on_picked_script.data, "ss", actor->name.Text(), self->owner->name.Text());
    if (void* ability = fn_7100df5440(g_unk_7101d47310))
        fn_71002fdbc0(static_cast<CAbilityComponent*>(ability), true);
    fn_71009d1b8c(reinterpret_cast<UnkPickableItem_l9d1b8c*>(self), &g_unk_7101d47310->field_0x968, true);
    fn_710082d0ac(reinterpret_cast<UnkPickList_ovb0094*>(self->on_item_picked), self);
    fn_710082d0ac(reinterpret_cast<UnkPickList_ovb0094*>(g_unk_717273fe60), self);
    if (self->announced && fn_7100dfbe3c(g_unk_7101d47310)) {
        UnkGameManager* manager = g_unk_7101d47310;
        CRntString name("AfterNewAbilityAcquired");
        fn_7100dfaf88(manager, &name, StringOf_l9d0644(self->tag), true);
    }
}
