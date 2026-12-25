// CMorphBallMovement's unit: handles the morph ball touching the object of a contact. Wakes an E.M.M.I. whose
// collision component is touched, then, depending on the movement mode, hits the touched collision component
// with a damage request or breaks the touched tile group's tile. Returns whether the contact went on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkPlayerLifeTunable.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkMorphContactNode_l94cad8 {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* object;  // 0x10
    u32 vf_0x58() { return reinterpret_cast<u32 (*)(UnkMorphContactNode_l94cad8*)>(vtable[0x58 / 8])(this); }
};

struct UnkMorphContactLink_l94cad8 {
    u8 pad_0x0[0x10];
    UnkMorphContactNode_l94cad8* node;  // 0x10
};

struct UnkMorphContact_l94cad8 {
    UnkMorphContactLink_l94cad8* link;  // 0x0
    u8 pad_0x8[0xc];
    CVector3D point;  // 0x14
    CVector3D normal;  // 0x20
    f32 field_0x2c;
    f32 field_0x30;
    u8 pad_0x34[0x8];
    u8 flags;  // 0x3c
};

struct UnkMorphTarget_l94cad8 {
    void** vtable;
    s32 vf_0x188(void* request) {
        return reinterpret_cast<s32 (*)(UnkMorphTarget_l94cad8*, void*)>(vtable[0x188 / 8])(this, request);
    }
};

struct UnkMorphAbilitySet_l94cad8;
struct UnkMorphOwner_l94cad8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b8 - 0x68];
    UnkMorphTarget_l94cad8* target;  // 0x1b8
    u8 pad_0x1c0[0x240 - 0x1c0];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x2e0 - 0x248];
    UnkMorphAbilitySet_l94cad8* abilities;  // 0x2e0
};

struct UnkMorphCollision_l94cad8 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkMorphOwner_l94cad8* owner;  // 0x30
};

struct UnkMorphAbilityInner_l94cad8 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkMorphAbility_l94cad8 {
    u8 pad_0x0[0x20];
    UnkMorphAbilityInner_l94cad8* inner;  // 0x20
    u8 pad_0x28[0x8c];
    s32 kind;  // 0xb4
};

struct UnkMorphRefCounted_l94cad8 {
    void** vtable;
    s32 count;  // 0x8
    void Release() {
        if (--count == 0)
            reinterpret_cast<void (*)(UnkMorphRefCounted_l94cad8*)>(vtable[0x10 / 8])(this);
    }
};

// Two reference counted slots followed by plain data; assigned slot by slot.
struct UnkMorphHit_l94cad8 {
    UnkMorphRefCounted_l94cad8* first;   // 0x0
    UnkMorphRefCounted_l94cad8* second;  // 0x8
    u32 data[13];                        // 0x10

    UnkMorphHit_l94cad8() : first(nullptr), second(nullptr) {
        data[0] = 0xffffffff;
        for (int i = 1; i < 13; ++i)
            data[i] = 0;
    }
    ~UnkMorphHit_l94cad8() {
        if (second)
            second->Release();
        if (first)
            first->Release();
    }
    UnkMorphHit_l94cad8& operator=(const UnkMorphHit_l94cad8& other) {
        if (&other != this) {
            fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(&first), reinterpret_cast<const UnkAssignedSlot*>(&other.first));
            fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(&second),
                          reinterpret_cast<const UnkAssignedSlot*>(&other.second));
            for (int i = 0; i < 13; ++i)
                data[i] = other.data[i];
        }
        return *this;
    }
};

struct UnkMorphParams_l94cad8 {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    u8 pad_0x38[0x960 - 0x38];
    UnkMorphHit_l94cad8 hit;  // 0x960
};

struct UnkMorphRequest_l94cad8 {
    u8 pad_0x0[0x60];
    void* source;  // 0x60
    s32 field_0x68;
    CVector3D point;  // 0x6c
    CVector3D dir;    // 0x78
    u32 field_0x84[4];
    u32 field_0x94;
    u8 pad_0x98[0x18];
    u32 field_0xb0;
    u8 pad_0xb4[0x14];
    u32 field_0xc8;
    u8 pad_0xcc[0x34];

    UnkMorphRequest_l94cad8() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkMorphRequest_l94cad8() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkMorphRequest_l94cad8) == 0x100, "request layout");

struct UnkMorphSelfOwner_l94cad8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x2e0 - 0x68];
    UnkMorphAbilitySet_l94cad8* abilities;  // 0x2e0
};

struct UnkMorphMoveInfo_l94cad8 {
    u8 flags;
    u8 pad_0x1[0x17];
};

struct UnkMorphManagerSub_l94cad8 {
    u8 pad_0x0[0x820];
    UnkTree* tree;  // 0x820
};

struct UnkMorphMovement_l94cad8 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkMorphSelfOwner_l94cad8* owner;  // 0x30
    u8 pad_0x38[0x118 - 0x38];
    f32 field_0x118;
    u8 pad_0x11c[0xc0];
    f32 field_0x1dc;
    u8 pad_0x1e0[0x3c8 - 0x1e0];
    u32 field_0x3c8;
    u8 pad_0x3cc[4];
    u32 field_0x3d0;
    u8 pad_0x3d4[0x2288 - 0x3d4];
    s32 mode;  // 0x2288
    u8 pad_0x228c[0x2518 - 0x228c];
    bool field_0x2518;
    u8 pad_0x2519[3];
    f32 field_0x251c;
    u8 pad_0x2520[0x2538 - 0x2520];
    bool field_0x2538;
    u8 pad_0x2539[0x25f4 - 0x2539];
    f32 field_0x25f4;
    f32 field_0x25f8;
    f32 field_0x25fc;

    UnkMorphMoveInfo_l94cad8 vf_0x3d8(UnkMorphContact_l94cad8* contact) {
        return reinterpret_cast<UnkMorphMoveInfo_l94cad8 (*)(UnkMorphMovement_l94cad8*, UnkMorphContact_l94cad8*)>(
            vtable[0x3d8 / 8])(this, contact);
    }
    void vf_0x3f0() { reinterpret_cast<void (*)(UnkMorphMovement_l94cad8*)>(vtable[0x3f0 / 8])(this); }
};

struct UnkMorphEmmy_l94cad8;
struct UnkEmmyAIStagger_b57a3;
struct UnkMovementLinkTarget_b45a2;
struct UnkCharacterMovementSlots_b45a2;
struct UnkCharacterMovement_ovb0021;
struct UnkWeakTarget;
struct UnkArg_l0dcab0;
struct UnkBreakableTile;
struct UnkQueryObj;
bool fn_71009790e8(UnkCharacterMovementSlots_b45a2* self, UnkMovementLinkTarget_b45a2** link);
void fn_7100979144(UnkCharacterMovement_ovb0021* self, UnkWeakTarget* target, f32 time);
bool fn_71010dcab0(void*, UnkArg_l0dcab0* arg);
u32 fn_71010da6c0(UnkMorphMovement_l94cad8* self, UnkMorphContact_l94cad8* contact, void* a, void* b, void* c, void* d,
                  UnkMorphParams_l94cad8* params);
void fn_710094d310(UnkMorphMovement_l94cad8* self, UnkMorphContact_l94cad8* contact, void* a, void* b, void* c, void* d,
                   UnkMorphParams_l94cad8* params);
void fn_710094d5b4(UnkMorphMovement_l94cad8* self, UnkMorphContact_l94cad8* contact);
bool fn_710094d75c(UnkMorphMovement_l94cad8* self, UnkMorphContact_l94cad8* contact);
void fn_7100c9fe00(UnkBreakableTile* self, s32 kind, s32 mode, bool flag, bool force);
void fn_7100301f50(UnkMorphAbilitySet_l94cad8* set, UnkBreakableTile* tile, void* group, bool flag);
UnkMorphAbility_l94cad8* fn_71003012f8(UnkMorphAbilitySet_l94cad8* set, u64 id);
u64 fn_710033b6a4();
UnkQueryObj* fn_7100ca2048(void* observer, void* query, u32 flags);
void* fn_7100ca1ecc(ReflectedObject* group, const void* at, void* arg, bool flag);
u32 fn_7100c9e960(void* obj);

struct UnkMorphBox_l94cad8 {
    CVector2D from;
    CVector2D to;
    CVector2D size;
};

// The part both mode branches share: asks the touched object what it is and either goes on (true), or
// leaves (false) after telling the movement about the touched object.
static inline bool ContinueWithObject(UnkMorphMovement_l94cad8* self, UnkMorphContact_l94cad8* contact) {
    if (!contact->link)
        return false;
    UnkMorphContactNode_l94cad8* node = contact->link->node;
    if (!node)
        return false;
    if (!(self->field_0x3d0 & node->vf_0x58()))
        return true;
    if (self->field_0x251c > 0.0f) {
        fn_710094d5b4(self, contact);
        self->field_0x2518 = true;
        return true;
    }
    bool done = fn_710094d75c(self, contact);
    self->field_0x2518 = done | self->field_0x2518;
    if (done)
        return true;
    if (contact->link && contact->link->node)
        fn_7100979144(reinterpret_cast<UnkCharacterMovement_ovb0021*>(self),
                      reinterpret_cast<UnkWeakTarget*>(contact->link->node), 0.05f);
    return false;
}

bool fn_710094cad8(UnkMorphMovement_l94cad8* self, UnkMorphContact_l94cad8* contact, void* a, void* b, void* c, void* d,
                   UnkMorphParams_l94cad8* params) {
    UnkMorphContactLink_l94cad8* link = contact->link;
    if (link && link->node) {
        ReflectedObject* object = link->node->object;
        if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710085fc44())) {
            UnkMorphOwner_l94cad8* owner = static_cast<UnkMorphCollision_l94cad8*>(object)->owner;
            if (owner) {
                ReflectedObject* ai = owner->ai;
                if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934())) {
                    f32 v = self->field_0x118;
                    bool still = v + 0.001f >= 0.0f && v - 0.001f <= 0.0f && self->field_0x1dc < 0.0f;
                    bool hit = still;
                    if (!still) {
                        UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
                        UnkTree* tree = sub ? reinterpret_cast<UnkMorphManagerSub_l94cad8*>(sub)->tree : nullptr;
                        CVector2D from, to;
                        f32 p0x = self->owner->x, p0y = self->owner->y, p0z = self->owner->z;
                        CVector3D p0;
                        p0.x = p0x;
                        p0.y = p0y;
                        p0.z = p0z;
                        fn_710007b430(&from, &p0);
                        f32 p1x = self->owner->x, p1y = self->owner->y, p1z = self->owner->z;
                        CVector3D p1;
                        p1.x = p1x;
                        p1.y = p1y;
                        p1.z = p1z;
                        fn_710007b430(&to, &p1);
                        s32 positive = contact->field_0x2c > 0.0f;
                        s32 negative = contact->field_0x2c < 0.0f;
                        f32 side = positive - negative;
                        UnkMorphBox_l94cad8 box;
                        box.from.x = from.x;
                        box.from.y = from.y;
                        box.to.x = to.x;
                        box.to.x += side * 50.0f;
                        box.to.y = to.y;
                        box.to.y += side * 0.0f;
                        box.size.x = box.to.x - from.x;
                        box.size.y = box.to.y - from.y;
                        hit = fn_7100d5c518(tree, self->field_0x3c8, reinterpret_cast<const UnkBox*>(&box), nullptr, 2);
                    }
                    if (hit)
                        fn_7100552f10(reinterpret_cast<UnkEmmyAIStagger_b57a3*>(ai));
                }
            }
        }
    }

    if (!fn_71010da6c0(self, contact, a, b, c, d, params))
        return false;
    if (fn_71009790e8(reinterpret_cast<UnkCharacterMovementSlots_b45a2*>(self),
                      reinterpret_cast<UnkMovementLinkTarget_b45a2**>(contact)))
        return false;
    if (self->vf_0x3d8(contact).flags & 2)
        return false;
    if (fn_71010dcab0(self, reinterpret_cast<UnkArg_l0dcab0*>(contact)))
        return false;

    if (self->mode == 3) {
        UnkMorphContactNode_l94cad8* node = contact->link->node;
        u32 kind = node->vf_0x58();
        ReflectedObject* object = contact->link->node->object;
        bool done = false;
        if (kind & 0x200) {
            if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710085fc44())) {
                UnkMorphTarget_l94cad8* target = static_cast<UnkMorphCollision_l94cad8*>(object)->owner->target;
                if (target) {
                    UnkMorphRequest_l94cad8 request;
                    request.point = contact->point;
                    request.dir = {-contact->normal.x, -contact->normal.y, -contact->normal.z};
                    request.field_0x68 = -1;
                    request.field_0x84[0] = request.field_0x84[1] = request.field_0x84[2] = request.field_0x84[3] = 0;
                    request.field_0x94 = 0x28;
                    request.field_0xb0 = 0;
                    request.field_0xc8 = 4;
                    fn_71008c1538(reinterpret_cast<UnkRequest*>(&request),
                                  reinterpret_cast<const f32*>(reinterpret_cast<const char*>(&g_tunable_player_life_component) + 0x34)[0]);
                    request.source = contact->link ? contact->link->node : nullptr;
                    if (target->vf_0x188(&request) == 1) {
                        params->hit = UnkMorphHit_l94cad8();
                        return true;
                    }
                }
            }
        } else if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100ca0484())) {
            CVector3D at;
            if (!(contact->flags & 0x20)) {
                at = {contact->point.x - self->owner->x, contact->point.y - self->owner->y,
                      contact->point.z - self->owner->z};
            } else {
                at = contact->normal;
            }
            void* tile = fn_7100ca1ecc(object, &contact->point, &at, true);
            if (tile) {
                if (fn_7100c9e960(tile) == 7 && !(contact->normal.y > 1.1920929e-7f)) {
                    fn_7100c9fe00(static_cast<UnkBreakableTile*>(tile), 0, 0, false, false);
                    return true;
                }
            }
        }
        (void)done;
        if (!ContinueWithObject(self, contact))
            return false;
    }

    if (self->mode <= 5 && ((1u << self->mode) & 0x34)) {
        if (!ContinueWithObject(self, contact))
            return false;
    }

    self->field_0x25f4 = params->field_0x2c;
    self->field_0x25f8 = params->field_0x30;
    self->field_0x25fc = params->field_0x34;
    fn_710094d310(self, contact, a, b, c, d, params);

    ReflectedObject* object = contact->link->node->object;
    if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100ca0484())) {
        UnkBreakableTile* tile = reinterpret_cast<UnkBreakableTile*>(fn_7100ca2048(object, &contact->point, 1));
        if (tile && fn_7100c9e960(tile) == 7 && !(contact->field_0x30 < -1.1920929e-7f) &&
            contact->normal.y <= 1.1920929e-7f) {
            UnkMorphAbilitySet_l94cad8* set = self->owner->abilities;
            UnkMorphAbility_l94cad8* ability = fn_71003012f8(set, fn_710033b6a4());
            s32 kind = ability->kind;
            if (kind == 7)
                kind = ability->inner ? ability->inner->kind : 7;
            bool wall = kind == 6;
            fn_7100c9fe00(tile, wall, 0, false, false);
            fn_7100301f50(self->owner->abilities, tile, object, wall);
            if (self->mode <= 5 && ((1u << self->mode) & 0x34))
                return true;
            if (kind != 6) {
                self->vf_0x3f0();
                params->field_0x2c = *reinterpret_cast<f32*>(reinterpret_cast<char*>(self) + 0x1d8);
                params->field_0x30 = self->field_0x1dc;
                params->field_0x34 = *reinterpret_cast<f32*>(reinterpret_cast<char*>(self) + 0x1e0);
                return true;
            }
        }
    }
    if (self->mode == 1)
        self->field_0x2538 = false;
    return true;
}
