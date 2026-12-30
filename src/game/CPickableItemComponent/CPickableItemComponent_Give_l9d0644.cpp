// CPickableItemComponent's unit (tools/tu_map.py unit 1493): gives the item to the player: raises its amount in the
// inventory, or the field it names of the player's component, refills the current amount as its kind says, runs the
// item's script and tells the listeners.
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
#include "reflected/CPickableItemComponent.h"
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
        for (u32 i = 0; i < count; ++i)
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
    return const_cast<UnkItemClass_l9d0644*>(
        reinterpret_cast<const UnkItemClass_l9d0644*>(object->refl_GetDynamicClass()));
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

inline bool IsEmpty_l9d0644(const CStrId& id) { return id.data == &g_string_pool->empty; }

void fn_71009d0644(CPickableItemComponent* self) {
    self->picked_up = true;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (self->field_0x129) {
        if (!IsEmpty_l9d0644(self->field_0x98) && __builtin_fabsf(self->field_0xa8) > 1.1920929e-07f) {
            UnkStrIdHandle item(self->field_0x98);
            if (UnkInventory* inventory = reinterpret_cast<UnkPlayer_l9d0644*>(player)->inventory) {
                if (self->field_0x128) {
                    fn_71009d45d8(reinterpret_cast<UnkManager_l9d0644*>(g_unk_7101d47310)->on_item, &item);
                    f32 owned = fn_7101142928(inventory, PropId_l9d0644(item));
                    fn_7101142a28(inventory, PropId_l9d0644(item), self->field_0xa8 + __builtin_fabsf(owned), true,
                                  true, true, 0.0f);
                    fn_7100b30454(fn_7100deac84(g_unk_7101d47310), item);
                } else {
                    fn_7101144104(inventory, PropId_l9d0644(item), self->field_0xa8, true);
                }
                if (!IsEmpty_l9d0644(self->field_0xa0)) {
                    UnkStrIdHandle current(self->field_0xa0);
                    switch (self->field_0xb0) {
                    case 2: {
                        // To the maximum: the item of the same name with "MAX" for "CURRENT".
                        UnkStrIdHandle max(CStrId(
                            *ReplaceAllSubstrings(&StringOf_l9d0644(current.id), "CURRENT", "MAX").Str(), true));
                        fn_7101142a28(inventory, PropId_l9d0644(current), fn_7101142928(inventory, PropId_l9d0644(max)),
                                      true, true, true, 0.0f);
                        break;
                    }
                    case 1:
                        fn_7101144104(inventory, PropId_l9d0644(current), self->field_0xa8, true);
                        break;
                    case 3:
                        fn_7101144104(inventory, PropId_l9d0644(current), self->field_0xac, true);
                        break;
                    }
                }
            }
        }
    } else {
        ReflectedObject* component = fn_710023341c(player, self->field_0xb8);
        if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_71010c23d0())) {
            f32 most;
            GetField_l9d0644(component, self->field_0x98.data->Key(), &most);
            SetField_l9d0644(component, self->field_0x98.data->Key(), most + self->field_0xa8);
            switch (self->field_0xb0) {
            case 2:
                SetField_l9d0644(component, self->field_0xa0.data->Key(), most + self->field_0xa8);
                break;
            case 1: {
                f32 current = 0.0f;
                GetField_l9d0644(component, self->field_0xa0.data->Key(), &current);
                current = self->field_0xa8 + current;
                SetField_l9d0644(component, self->field_0xa0.data->Key(), current);
                break;
            }
            }
        }
    }

    UnkNamed_l9d0644* actor = reinterpret_cast<UnkNamed_l9d0644*>(fn_7100dec788(g_unk_7101d47310));
    if (self->field_0x12a && actor)
        fn_7100000790(self->field_0xf0.data, "ss", actor->name.Text(),
                      reinterpret_cast<UnkNamed_l9d0644*>(self->entity)->name.Text());
    if (void* ability = fn_7100df5440(g_unk_7101d47310))
        fn_71002fdbc0(static_cast<CAbilityComponent*>(ability), true);
    fn_71009d1b8c(reinterpret_cast<UnkPickableItem_l9d1b8c*>(self), &g_unk_7101d47310->field_0x968, true);
    fn_710082d0ac(reinterpret_cast<UnkPickList_ovb0094*>(&self->field_0x1d0), self);
    fn_710082d0ac(reinterpret_cast<UnkPickList_ovb0094*>(g_unk_717273fe60), self);
    if (self->field_0x128 && fn_7100dfbe3c(g_unk_7101d47310)) {
        UnkGameManager* manager = g_unk_7101d47310;
        CRntString name("AfterNewAbilityAcquired");
        fn_7100dfaf88(manager, &name, StringOf_l9d0644(self->sStartPoint), true);
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
