// Unit 2563 (CMinimapData hint): collects the scenario's minimap icons: its doors, spawn groups, usable objects,
// pickups, launchers, platforms and the ship, each with a position, a box and an icon id, and the labels and
// connections some of them have.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CDoorEmmyFXComponent.h"
#include "game/CElectricReactionComponent.h"
#include "game/CEmmyWakeUpComponent.h"
#include "game/CSpawnGroupComponent.h"
#include "reflected/CBossSpawnGroupComponent.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU341.h"
#include "game/UnkTU55.h"
#include "game/UnkTU811.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::global::StrIdBase;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;

// The icon ids and names this function picks from, beside those of game/UnkTU2564.h.
extern CStrId g_unk_71727c8048;
extern CStrId g_unk_71727c8060;
extern CStrId g_unk_71727c8388;
extern CStrId g_unk_71727c83b8;
extern CStrId g_unk_71727c83d0;
extern StrIdBase g_unk_71727c4660;  // "SG_Scorpius"
extern StrIdBase g_unk_71727c4668;  // "SG_Scorpius_ItemCube"
__attribute__((visibility("hidden"))) extern CStrId g_unk_71727c7228;  // "LM_Samus_Ship"

// An icon on the map: where it is, its box and its id.
struct UnkIcon_le41f80 {
    f32 x, y;          // 0x0
    f32 min_x, min_y;  // 0x8
    f32 max_x, max_y;  // 0x10
    CStrId icon;       // 0x18
    bool flip_x;       // 0x20
    bool flip_y;       // 0x21

    void SetPosition(const Vector3& position) {
        fn_710007b444(this, reinterpret_cast<const UnkVec3*>(&position));
    }
    // A box 2 * half wide and height tall, standing on the icon's position.
    void SetBounds(f32 half, f32 height) { SetBounds(-half, half, height); }
    void SetBounds(f32 left, f32 right, f32 height) {
        f32 x1 = x + left;
        f32 y1 = y;
        f32 x2 = x + right;
        f32 y2 = y + height;
        min_y = y1;
        min_x = x1;
        max_x = x2;
        max_y = y2;
    }
    // A square box around the icon's position.
    void SetSquareBounds(f32 half) {
        f32 x1 = x - half;
        f32 y1 = y - half;
        f32 x2 = x + half;
        f32 y2 = y + half;
        min_x = x1;
        min_y = y1;
        max_x = x2;
        max_y = y2;
    }
};
static_assert(__builtin_offsetof(UnkIcon_le41f80, icon) == 0x18, "icon");

struct UnkEmptyBoundsItem;
struct UnkEmptyBoundsArray;
UnkEmptyBoundsItem* fn_7100e45270(UnkEmptyBoundsArray* self, const CStrId* key);
struct UnkMinimapBoundsEntry;
void fn_7100e4fba4(UnkMinimapBoundsEntry* self);
template <class Item, class Key = base::global::CStrId>
struct UnkMinimapKeyedItems;
struct UnkMinimapKeyedItem2;
UnkMinimapKeyedItem2* fn_7100e5a4a0(UnkMinimapKeyedItems<UnkMinimapKeyedItem2>* self, const CStrId* key,
                                    UnkMinimapKeyedItem2* item);
void* fn_7100e453f8(void* self, const void* key);
struct UnkMinimapRect_CMinimapData;
void fn_7100e3d8a8(UnkMinimapRect_CMinimapData* self);
template <class T>
struct UnkKeyedArray_b62a1;
template <base::global::StringPool*& Pool>
struct UnkMovedId_b62a1;
using UnkMovedStrId_b62a1 = UnkMovedId_b62a1<g_string_pool>;
void fn_71000d97fc(UnkKeyedArray_b62a1<UnkMovedStrId_b62a1>* self, u32 capacity);

// Values with a string id each, in two parallel arrays.
template <class T>
struct UnkKeyedMap_le41f80 {
    T* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
};

struct UnkIconMap_le41f80 : UnkKeyedMap_le41f80<UnkIcon_le41f80> {
    // Appends an empty icon under `key`.
    UnkIcon_le41f80* Add(const StrIdBase& key) {
        return reinterpret_cast<UnkIcon_le41f80*>(
            fn_7100e45270(reinterpret_cast<UnkEmptyBoundsArray*>(this), static_cast<const CStrId*>(&key)));
    }
};

struct UnkLabelMap_le41f80 : UnkKeyedMap_le41f80<CStrId> {
    void Grow() {
        if (count == capacity)
            fn_71000d97fc(reinterpret_cast<UnkKeyedArray_b62a1<UnkMovedStrId_b62a1>*>(this), step + count);
    }
    void Add(const CStrId& key, const CStrId& label) {
        Grow();
        new (&keys[count]) CStrId(key);
        new (&values[count]) CStrId(label);
        ++count;
    }
    void Add(const CStrId& key, CStrId&& label) {
        Grow();
        new (&keys[count]) CStrId(key);
        CStrId::MoveConstruct(&values[count], label);
        ++count;
    }
};

// A door's record: its position, box, second box and two ids; empty at first.
struct UnkDoorFields_le41f80 {
    f32 x, y;          // 0x0
    f32 min_x, min_y;  // 0x8
    f32 max_x, max_y;  // 0x10
    u8 pad_0x18[0x10];
    base::global::StringPoolEntry* icon;  // 0x28
    u8 pad_0x30[0x30];

    CStrId& Icon() { return reinterpret_cast<CStrId&>(icon); }

    UnkDoorFields_le41f80() { fn_7100e4fba4(reinterpret_cast<UnkMinimapBoundsEntry*>(this)); }
    ~UnkDoorFields_le41f80() { fn_7100e4a1d0(reinterpret_cast<UnkRecord60*>(this)); }
};
struct UnkDoor_le41f80 {
    UnkDoorFields_le41f80 fields;
};
static_assert(sizeof(UnkDoor_le41f80) == 0x60, "UnkDoor_le41f80 layout");

struct UnkDoorMap_le41f80 : UnkKeyedMap_le41f80<UnkDoor_le41f80> {
    // Appends an empty record under `key`.
    UnkDoorFields_le41f80* Add(const CStrId& key) {
        UnkDoor_le41f80 door = UnkDoor_le41f80();
        return reinterpret_cast<UnkDoorFields_le41f80*>(
            fn_7100e5a4a0(reinterpret_cast<UnkMinimapKeyedItems<UnkMinimapKeyedItem2>*>(this), &key,
                          reinterpret_cast<UnkMinimapKeyedItem2*>(&door)));
    }
};

// A line from one place to another, with the id of the scenario it leads to.
struct UnkConnection_le41f80 {
    CVector2D start;  // 0x0
    CVector2D end;    // 0x8
    CStrId target;    // 0x10
    u8 pad_0x18[0x60];
    f32 field_0x78;
};

struct UnkConnectionMap_le41f80 : UnkKeyedMap_le41f80<UnkConnection_le41f80> {
    UnkConnection_le41f80* Add(const CStrId& key) {
        return static_cast<UnkConnection_le41f80*>(fn_7100e453f8(this, &key));
    }
};

struct UnkMinimapData_le41f80 {
    u8 pad_0x0[0x6140];
    UnkDoorMap_le41f80 doors;               // 0x6140
    UnkIconMap_le41f80 lights;              // 0x6168
    UnkIconMap_le41f80 usables;             // 0x6190
    UnkIconMap_le41f80 items;               // 0x61b8
    UnkIconMap_le41f80 props;               // 0x61e0
    UnkIconMap_le41f80 centralUnits;        // 0x6208
    UnkIconMap_le41f80 bosses;              // 0x6230
    u8 pad_0x6258[0x50];
    UnkConnectionMap_le41f80 connections;   // 0x62a8
    UnkLabelMap_le41f80 bossLabels;         // 0x62d0
    UnkLabelMap_le41f80 itemLabels;         // 0x62f8
};
static_assert(__builtin_offsetof(UnkMinimapData_le41f80, bosses) == 0x6230, "bosses");
static_assert(__builtin_offsetof(UnkMinimapData_le41f80, itemLabels) == 0x62f8, "itemLabels");

struct UnkActor_le41f80 {
    u8 pad_0x0[0x28];
    ReflectedObject* definition;  // 0x28
    CStrId id;                    // 0x30
    Transform transform;          // 0x38

    Vector3 Position() const { return transform.GetTranslation(); }
};
static_assert(__builtin_offsetof(UnkActor_le41f80, transform) == 0x38, "transform");

struct UnkComponent_le41f80 : ReflectedObject {
    u8 pad_0x8[0x10];
    UnkActor_le41f80* owner;  // 0x18
};

struct UnkBossGroup_le41f80 : UnkComponent_le41f80 {
    u8 pad_0x20[0x400];
    CStrId label;  // 0x420
};

struct UnkSwarmGroup_le41f80 : UnkComponent_le41f80 {
    u8 pad_0x20[0x48];
    UnkSwifterMember_ovb0114* leader;  // 0x68
};

struct UnkCentralUnit_le41f80 {
    u8 pad_0x0[0x438];
    u8 link[1];  // 0x438
};

struct UnkActorDef_le41f80 : ReflectedObject {
    u8 pad_0x8[0x90];
    CStrId name;  // 0x98
};

struct UnkUsable_le41f80 : ReflectedObject {
    u8 pad_0x8[0x540];
    s32 train_side;     // 0x548
    s32 elevator_side;  // 0x54c
    u8 pad_0x550[0x8];
    CStrId train_target;     // 0x558
    CStrId elevator_target;  // 0x560
};

struct UnkLabelledItem_le41f80 : UnkComponent_le41f80 {
    u8 pad_0x20[0x3b0];
    CStrId id;     // 0x3d0
    CStrId label;  // 0x3d8
};

struct UnkSlidingBlock_le41f80 {
    u8 pad_0x0[0x10];
    ReflectedObject* definition;  // 0x10
};

struct UnkSlidingBlockDef_le41f80 : ReflectedObject {
    u8 pad_0x8[0x54];
    bool hidden;  // 0x5c
};

struct UnkNamed_le41f80 {
    CStrId name;
};

// A counted reference to an object.
struct UnkObjectRef_le41f80 {
    u8 pad_0x0[0x10];
    UnkComponent_le41f80* object;  // 0x10
};

struct UnkActorNode_le41f80 {
    void* previous;
    UnkActor_le41f80* actor;     // 0x8
    UnkActorNode_le41f80* next;  // 0x10
};

struct UnkActorGroup_le41f80 {
    u8 pad_0x0[0x50];
    UnkActorNode_le41f80* first;  // 0x50
    u8 pad_0x58[0x8];
};
static_assert(sizeof(UnkActorGroup_le41f80) == 0x60, "UnkActorGroup_le41f80 layout");

struct UnkScenario_le41f80 {
    u8 pad_0x0[0x28];
    UnkActorGroup_le41f80* groups;  // 0x28
    void* field_0x30;
    u32 group_count;  // 0x38
};

// The scenario's components of one class.
struct UnkComponentList_le41f80 : UnkCentralUnitList {
    UnkCentralUnitEntry** begin() const { return data; }
    UnkCentralUnitEntry** end() const { return data + count; }
};

struct UnkDoorEntries_dae8a4;
UnkDoorEntries_dae8a4* fn_71008cdf6c();
struct UnkSpawnGroupHolders_ovb0065;
void fn_710111952c(const u64* id, CRntVector<UnkSpawnGroupHolders_ovb0065*>* out);
struct UnkMinimapIconSelf;
struct UnkMinimapIconOut;
void fn_7100e3cee0(UnkMinimapIconSelf* self, UnkMinimapIconOut* out);
struct UnkMinimapSource_e3c6a0;
struct UnkMinimapMarker_e3c6a0;
void fn_7100e3c6a0(UnkMinimapSource_e3c6a0* self, UnkMinimapMarker_e3c6a0* marker);
struct UnkLockOnBlock;
UnkLockOnBlock* fn_71008846dc(void* object);
struct UnkFootstepPlatform_l7e8374;
UnkFootstepPlatform_l7e8374* fn_71007e895c(void* object);
struct UnkActivatableEntity;
struct UnkActivatableComponent;
UnkActivatableComponent* fn_7100b96bb8(UnkActivatableEntity* entity);
void* fn_71008c3f34(void* object);
void* fn_7100887b50(void* target);
void* fn_7100887c30(void* target);

// Fill a door's record and a usable object's icon.
void fn_7100e3d080(UnkActor_le41f80* actor, UnkDoorFields_le41f80* door);
void fn_7100e3c9d0(UnkUsable_le41f80* usable, UnkIcon_le41f80* icon);
// An actor's component of one class, or null.
UnkLabelledItem_le41f80* fn_7100e455c8(void* actor);
void* fn_71002a597c(void* actor);
void* fn_7100e456a4(void* actor);
void* fn_7100e45780(void* actor);
struct UnkEmmyValve_A5_b64;
UnkEmmyValve_A5_b64* fn_7100bd46ac(void* actor);
void* fn_7100e4585c(void* actor);
void* fn_7100e45938(void* actor);

inline UnkComponent_le41f80* ComponentOf(UnkCentralUnitEntry* entry) {
    return entry ? static_cast<UnkComponent_le41f80*>(entry->object) : nullptr;
}

// The object as a T, or null when it is not of the class that the getter gives.
template <class T, auto GetClass>
inline T* CastTo(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), GetClass()) ? static_cast<T*>(object) : nullptr;
}

inline CVector2D Sum(const CVector2D& a, const CVector2D& b) { return {a.x + b.x, a.y + b.y}; }
inline CVector2D Scaled(const CVector2D& a, f32 scale) { return {a.x * scale, a.y * scale}; }

inline void Shift(f32& value, f32 by) { value += by; }

inline CVector2D Flat(const Vector3& position) {
    CVector2D flat;
    fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&position));
    return flat;
}

inline void SetFlat(CVector2D& to, const Vector3& position) {
    CVector2D flat;
    fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&position));
    to.x = flat.x;
    to.y = flat.y;
}

// `v` rounded to a whole number of cells.
inline f32 Snap(f32 v, f32 cell) {
    f32 cells = v / cell;
    return cell * (f32)(s32)(cells + (cells > 0.0f ? 0.5f : -0.5f));
}

inline const f32* MatrixOf(UnkActor_le41f80* actor) { return actor->transform.GetMatrix().m; }

void fn_7100e41f80(UnkMinimapData_le41f80* self) {
    for (UnkCentralUnitEntry* entry : *reinterpret_cast<UnkComponentList_le41f80*>(fn_71008cdf6c())) {
        UnkComponent_le41f80* component = ComponentOf(entry);
        UnkDoorFields_le41f80* door = self->doors.Add(component->owner->id);
        fn_7100e3d080(component->owner, door);
    }

    for (UnkCentralUnitEntry* entry : *reinterpret_cast<UnkComponentList_le41f80*>(fn_71007b5d90())) {
        UnkComponent_le41f80* component = ComponentOf(entry);
        UnkDoorFields_le41f80* door = self->doors.Add(component->owner->id);
        Vector3 position = component->owner->Position();
        fn_710007b444(door, reinterpret_cast<const UnkVec3*>(&position));
        door->Icon() = g_unk_71727c81b0;
        f32 x = door->x;
        f32 y = door->y;
        door->min_y = y;
        door->min_x = x - 100.0f;
        door->max_x = x + 100.0f;
        door->max_y = y + 400.0f;
    }

    {
        u64 class_id = 0x677e777525a90746;
        CRntVector<UnkSpawnGroupHolders_ovb0065*> groups(0xf);
        fn_710111952c(&class_id, &groups);
        for (UnkSpawnGroupHolders_ovb0065* entry : groups) {
            auto* group = reinterpret_cast<UnkSwarmGroup_le41f80*>(entry);
            auto* leader = *reinterpret_cast<UnkObjectRef_le41f80**>(
                fn_71003df2d0(group->leader));
            if (!leader || !leader->object)
                continue;
            UnkComponent_le41f80* component = leader->object;
            UnkIcon_le41f80* icon = self->props.Add(group->owner->id);
            icon->icon = g_unk_71727c83d0;
            icon->flip_y = component->owner->transform.GetAngle().x > 0.0f;
            icon->flip_x = component->owner->transform.GetAngle().y > 0.0f;
            icon->SetPosition(component->owner->Position());
            icon->SetBounds(150.0f, 400.0f);
            if (icon->flip_y) {
                icon->min_x += 0.0f;
                icon->min_y += -400.0f;
                icon->max_x += 0.0f;
                icon->max_y += -400.0f;
            }
        }
        groups.Free();
    }

    for (UnkCentralUnitEntry* entry : *reinterpret_cast<UnkComponentList_le41f80*>(fn_7101119514())) {
        if (!entry || !entry->object)
            continue;
        auto* group = static_cast<UnkBossGroup_le41f80*>(entry->object);
        if (!fn_710009d50c(group->refl_GetDynamicClass(), CBossSpawnGroupComponent::refl_GetClass()))
            continue;
        UnkIcon_le41f80* icon = self->bosses.Add(group->owner->id);
        icon->SetPosition(group->owner->Position());
        icon->SetBounds(150.0f, 400.0f);
        icon->icon = g_unk_71727c8048;
        self->bossLabels.Add(group->owner->id, group->label);
        if (group->owner->id.data == g_unk_71727c4660.data) {
            UnkIcon_le41f80* item = self->items.Add(g_unk_71727c4668);
            item->SetPosition(group->owner->Position());
            item->SetBounds(150.0f, 400.0f);
            item->icon = g_unk_71727c8320;
        }
    }

    auto* scenario = reinterpret_cast<UnkScenario_le41f80*>(g_unk_7101d47310->field_0x608);
    for (UnkActorGroup_le41f80 *group = scenario->groups, *end = group + scenario->group_count; group != end; ++group) {
        for (UnkActorNode_le41f80* node = group->first; node; node = node->next) {
            UnkActor_le41f80* actor = node->actor;
            if (auto* unit = reinterpret_cast<UnkCentralUnit_le41f80*>(fn_71007d74b0(actor))) {
                auto* ref = *reinterpret_cast<UnkObjectRef_le41f80**>(
                    fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(unit->link)));
                if (!ref || !ref->object)
                    continue;
                UnkIcon_le41f80* icon = self->centralUnits.Add(actor->id);
                icon->icon = g_unk_71727c8058;
                icon->SetPosition(actor->Position());
                icon->SetBounds(100.0f, 300.0f);
            } else if (auto* light = fn_71007cfcb0(actor)) {
                fn_7100e3cee0(reinterpret_cast<UnkMinimapIconSelf*>(light),
                              reinterpret_cast<UnkMinimapIconOut*>(self->lights.Add(actor->id)));
            } else if (auto* usable = reinterpret_cast<UnkUsable_le41f80*>(
                           fn_71007cfd8c(reinterpret_cast<UnkSmartObjectActor*>(actor)))) {
                static const CStrId s_central_unit("centralunitproto", true);
                if (CastTo<UnkActorDef_le41f80, fn_7100254b14>(actor->definition)->name == s_central_unit)
                    continue;
                fn_7100e3c9d0(usable, self->usables.Add(actor->id));
                if (fn_710009d50c(usable->refl_GetDynamicClass(), fn_7100a98cd0())) {
                    UnkConnection_le41f80* line = self->connections.Add(actor->id);
                    s32 side = usable->train_side;
                    line->start = Sum(Flat(actor->Position()), {0.0f, 200.0f});
                    line->end = Sum(line->start, {side == 0 ? -7000.0f : 7000.0f, 0.0f});
                    line->target = usable->train_target;
                    fn_7100e3d8a8(reinterpret_cast<UnkMinimapRect_CMinimapData*>(line));
                } else if (fn_710009d50c(usable->refl_GetDynamicClass(), fn_7100a811f0())) {
                    UnkConnection_le41f80* line = self->connections.Add(actor->id);
                    s32 side = usable->elevator_side;
                    f32 direction = side == 0 ? 1.0f : -1.0f;
                    f32 length = side == 1 ? 2200.0f : 3000.0f;
                    SetFlat(line->start, actor->Position());
                    line->end = Sum(line->start, Scaled({0.0f, direction}, length));
                    line->target = usable->elevator_target;
                    fn_7100e3d8a8(reinterpret_cast<UnkMinimapRect_CMinimapData*>(line));
                    static const CStrId s_sanctuary_elevator("elevator_sanctuary_000", true);
                    const CStrId& current = *fn_7100de9bf8(g_unk_7101d47310);
                    bool from_sanctuary =
                        (current.data == g_unk_71727c8020.data) & (actor->id == s_sanctuary_elevator);
                    line->field_0x78 = from_sanctuary ? 600.0f : 0.0f;
                }
            } else if (UnkLabelledItem_le41f80* item = fn_7100e455c8(actor)) {
                UnkIcon_le41f80* icon = self->items.Add(item->id);
                icon->SetPosition(item->owner->Position());
                icon->SetBounds(50.0f, 100.0f);
                icon->icon = g_unk_71727c8318;
                self->itemLabels.Add(item->id, item->label);
            } else if (void* pickup = fn_71002a597c(actor)) {
                fn_7100e3c6a0(static_cast<UnkMinimapSource_e3c6a0*>(pickup),
                              reinterpret_cast<UnkMinimapMarker_e3c6a0*>(self->items.Add(actor->id)));
                if (reinterpret_cast<UnkNamed_le41f80*>(fn_7100232fcc(actor))->name ==
                    CStrId("powerup_ghostaura", true)) {
                    self->itemLabels.Add(actor->id, CStrId("#GUI_SAMUSMENU_SHORTLABEL_GHOST_DASH", true));
                } else if (reinterpret_cast<UnkNamed_le41f80*>(fn_7100232fcc(actor))->name ==
                           CStrId("powerup_sonar", true)) {
                    self->itemLabels.Add(actor->id, CStrId("#GUI_SAMUSMENU_SHORTLABEL_SONAR", true));
                }
            } else if (fn_7100e456a4(actor)) {
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                icon->SetPosition(actor->Position());
                icon->y -= 200.0f;
                icon->SetBounds(150.0f, 400.0f);
                icon->icon = MatrixOf(actor)[2] < 0.0f ? g_unk_71727c8358 : g_unk_71727c8360;
            } else if (fn_71008c3f34(actor)) {
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                icon->SetPosition(actor->Position());
                icon->y -= 50.0f;
                bool right = MatrixOf(actor)[0] > 0.0f;
                icon->SetBounds(right ? -50.0f : -150.0f, right ? 150.0f : 50.0f, 100.0f);
                icon->icon = right ? g_unk_71727c8368 : g_unk_71727c8370;
            } else if (fn_7100e45780(actor)) {
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                icon->SetPosition(actor->Position());
                icon->y -= 200.0f;
                icon->SetBounds(150.0f, 400.0f);
                icon->icon = MatrixOf(actor)[10] > 0.0f ? g_unk_71727c83a0 : g_unk_71727c8398;
            } else if (fn_7100887b50(actor)) {
                bool special = fn_7100de9bf8(g_unk_7101d47310)->data == g_unk_71727c7ff0.data;
                if (special && actor->id == CStrId("mblauncher_launcher_gen_002", true))
                    continue;
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                Vector3 position = actor->Position();
                icon->x = Snap(position.x, g_unk_710164be30);
                icon->y = Snap(position.y, g_unk_710164be30);
                if (special) {
                    if (actor->id == CStrId("mblauncher_launcher_gen_003", true))
                        Shift(icon->x, -100.0f);
                }
                icon->SetSquareBounds(50.0f);
                icon->icon = g_unk_71727c8378;
            } else if (fn_7100887c30(actor)) {
                bool special = fn_7100de9bf8(g_unk_7101d47310)->data == g_unk_71727c7ff0.data;
                if (special && actor->id == CStrId("mblauncher_exit_gen_002", true))
                    continue;
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                Vector3 position = actor->Position();
                icon->x = Snap(position.x, g_unk_710164be30);
                icon->y = Snap(position.y, g_unk_710164be30);
                if (special) {
                    if (actor->id == CStrId("mblauncher_exit_gen_003", true))
                        Shift(icon->x, -55.0f);
                }
                icon->SetSquareBounds(50.0f);
                icon->icon = g_unk_71727c8380;
            } else if (fn_7100bd46ac(actor)) {
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                icon->SetPosition(actor->Position());
                icon->SetSquareBounds(50.0f);
                icon->icon = g_unk_71727c8388;
            } else if (fn_7100e4585c(actor)) {
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                icon->SetPosition(actor->Position());
                icon->SetBounds(120.0f, 500.0f);
                icon->icon = g_unk_71727c8390;
            } else if (fn_71008846dc(actor)) {
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                icon->SetPosition(actor->Position());
                icon->SetBounds(100.0f, 300.0f);
                icon->icon = g_unk_71727c83a8;
            } else if (fn_71007e895c(actor)) {
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                icon->SetPosition(actor->Position());
                icon->y += 100.0f;
                icon->SetBounds(180.0f, 50.0f);
                icon->icon = g_unk_71727c83b0;
            } else if (auto* block = reinterpret_cast<UnkSlidingBlock_le41f80*>(fn_710054a2cc(actor))) {
                if (CastTo<UnkSlidingBlockDef_le41f80, fn_710091b104>(block->definition)->hidden)
                    continue;
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                icon->SetPosition(actor->Position());
                icon->SetSquareBounds(50.0f);
                icon->icon = g_unk_71727c83b8;
            } else if (fn_7100e45938(actor)) {
                UnkIcon_le41f80* icon = self->props.Add(actor->id);
                icon->SetPosition(actor->Position());
                icon->SetSquareBounds(50.0f);
                icon->icon = g_unk_71727c83c0;
            } else {
                bool activatable = fn_7100b96bb8(reinterpret_cast<UnkActivatableEntity*>(actor)) != nullptr;
                const CStrId& id = actor->id;
                if (activatable) {
                    UnkIcon_le41f80* icon = self->props.Add(id);
                    icon->SetPosition(actor->Position());
                    icon->y -= 150.0f;
                    icon->x += MatrixOf(actor)[0] > 0.0f ? 120.0f : -120.0f;
                    icon->SetBounds(150.0f, 300.0f);
                    icon->icon = g_unk_71727c83c8;
                } else if (id == g_unk_71727c7228) {
                    UnkIcon_le41f80* icon = self->props.Add(id);
                    icon->SetPosition(actor->Position());
                    icon->y -= 200.0f;
                    icon->SetBounds(150.0f, 300.0f);
                    icon->icon = g_unk_71727c8060;
                }
            }
        }
    }
}
