// CCharacterMovement's unit (tools/tu_map.py unit 1445): for every contact of a step that does not face up and
// whose object is of a wanted kind, keeps a timed weak reference to that object (fn_7100979144) when another
// contact is with a different object and faces another way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/math/CVectorOps.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;

struct UnkCharacterMovement_ovb0021;
void fn_7100979144(UnkCharacterMovement_ovb0021* self, UnkWeakTarget* target, f32 time);

struct UnkContact_l979514 {
    WeakHandle* handle;
    u8 pad_0x8[0x18];
    CVector3D normal;  // 0x20
    u8 pad_0x2c[0x1c];

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
    // The kinds of the contact's object, a set of bits (its vtable slot 0x58).
    u32 Kinds() const {
        UnkWeakTarget* target = handle->target;
        return (*reinterpret_cast<u32 (***)(UnkWeakTarget*)>(target))[0x58 / 8](target);
    }
};
static_assert(sizeof(UnkContact_l979514) == 0x48, "layout");

struct UnkContacts_l979514 : base::FixedVector<UnkContact_l979514, 1> {
    UnkContact_l979514* begin() { return items(); }
    UnkContact_l979514* end() { return items() + count; }
};

struct UnkCharacterMovement_l979514 {
    u8 pad_0x0[0x3a8];
    bool field_0x3a8;
};

struct UnkMorphBallMovement_9db0;
struct UnkMorphBallHitList_9db0;

void fn_7100979514(UnkMorphBallMovement_9db0* movement, UnkMorphBallHitList_9db0* hits) {
    auto* self = reinterpret_cast<UnkCharacterMovement_l979514*>(movement);
    auto& contacts = *reinterpret_cast<UnkContacts_l979514*>(hits);
    if (contacts.count < 2)
        return;
    for (UnkContact_l979514* contact = contacts.begin(); contact != contacts.end(); ++contact) {
        u32 wanted = self->field_0x3a8 ? 0x40 : 0x240;
        if (!(contact->Kinds() & wanted) || !(contact->normal.y <= 0.0f))
            continue;
        for (UnkContact_l979514* other = contacts.begin(); other != contacts.end(); ++other) {
            if (contact->Target() == other->Target())
                continue;
            if (!((contact->Kinds() | other->Kinds()) & 0x21b))
                continue;
            if (Dot(contact->normal, other->normal) < 0.9999999f)
                fn_7100979144(reinterpret_cast<UnkCharacterMovement_ovb0021*>(self), contact->Target(), 0.05f);
        }
    }
}
