// CAbilityOpticCamouflage (unit 432): the cloak's start. Lets the actor's movement at +0x208 know
// (fn_71009eaa88), runs the ability base start (fn_71002f9f18), sets the player movement's flag, restarts
// the colour pulse and moves the listener at +0x3a0 to the actor's current gun component (+0x2a8), then
// clears the flag at +0x35c of the actor's +0x228 part.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbility.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CGunComponent.h"
#include "game/UnkActor.h"
#include "game/UnkActorBlock_71006935a4.h"
#include "game/UnkTU1501.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkListener_b40;
struct UnkPlayerMovement;

void fn_71010d7c8c(UnkPlayerMovement* self, bool value);

// Follows the gun component through the weak handle at +0x18.
struct UnkOpticListener_l323e10 {
    u8 pad_0x0[0x18];
    UnkRefPtr object;  // 0x18

    // Unregisters from the gun component it follows now.
    void Disconnect() {
        if (UnkRefObject* handle = object.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_710083b0bc(target, reinterpret_cast<UnkListener_b40*>(this));
            ResetRef(&object.ptr);
        }
    }

    // Follows the gun component and registers with it.
    void Connect(UnkWeakTarget* gun) {
        WeakHandle** ref = reinterpret_cast<WeakHandle**>(&object);
        fn_7100325184(gun, ref);
        fn_710083b0b4(*ref ? (*ref)->target : nullptr, this);
    }
};

struct UnkOpticAbility_l323e10 : CAbility {
    s32 field_0x390;
    f32 phase;  // 0x394
    u8 pad_0x398[0x8];
    UnkOpticListener_l323e10 listener;  // 0x3a0
};
static_assert(__builtin_offsetof(UnkOpticAbility_l323e10, field_0x390) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkOpticAbility_l323e10, listener) == 0x3a0, "layout");

void fn_7100323e10(UnkOpticAbility_l323e10* self, s32 kind) {
    if (void* movement = OwnerOf<UnkActor>(self->component)->field_0x208)
        fn_71009eaa88(movement);
    fn_71002f9f18(reinterpret_cast<UnkSmLockon_A1_b64*>(self), kind);
    fn_71010d7c8c(reinterpret_cast<UnkPlayerMovement*>(OwnerOf<UnkActor>(self->component)->field_0x200), true);
    self->phase = 0.0f;
    UnkOpticListener_l323e10* listener = &self->listener;
    UnkWeakTarget* gun = static_cast<UnkWeakTarget*>(OwnerOf<UnkActor>(self->component)->field_0x2a8);
    listener->Disconnect();
    if (gun)
        listener->Connect(gun);
    if (UnkPointerBlock_71006935a4* model = OwnerOf<UnkActorBlock_71006935a4>(self->component)->field_0x228) {
        if (UnkInnerBlock_71006935a4* inner = model->field_0x50)
            inner->field_0x138->field_0x35c = false;
    }
}
