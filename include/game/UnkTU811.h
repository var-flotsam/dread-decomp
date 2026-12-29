#pragma once

// UnkTU811: functions and globals of this translation unit that other files use (tools/tu_map.py unit 811,
// 0x7100537bf0-0x710056a378). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkTU55.h"
#include "types.h"

struct UnkStepper;
struct UnkEmmyMsgAI_A3_b64;
struct UnkEmmyAIStagger_b57a3;
struct UnkEmmyAI_l544fb8;
struct UnkEmmyAI3_ovb0001;
struct UnkEmmyAI_l54b93c;
struct UnkHandleAI_b0193;
struct UnkEmmyAI_b60;
struct UnkRecord_54715c;
struct UnkEmmyForestAI_A2_b70;
struct UnkLuaDoorTarget;
struct UnkListedItem;
struct UnkActor;
struct UnkEmmyRelaxAI_b59;
struct UnkEmmyAIComponent;
struct UnkComponent_71004faad4;
struct UnkEmmyAI;
struct UnkEmmyAI2_b57a3;
struct UnkEmmyAI2_b62a3;
struct UnkEmmyAIComponent_b46a1;
struct UnkEmmyAIView;
struct UnkEmmyAI_l51aaec;
struct UnkEmmyAI_b0068;
struct UnkEmmyAI_b61;
struct UnkEmmyActor_b55;
struct UnkEmmySearchCallback_b0068;
struct UnkSelf;
struct UnkSelf_7100552d94;
struct UnkSlidingBlockMovement;
struct UnkTutoHandle;
struct UnkVec3;
// A constant position the E.M.M.I. AI resets a tracked position to.
extern const UnkVec3 g_unk_7101649ed8 __attribute__((visibility("hidden")));
bool fn_71005436e8(UnkEmmyAIComponent_b46a1* self);
struct UnkEmmyAI_b0193;
struct UnkEmmyAI_l5455e8;
bool fn_71005455e8(UnkEmmyAI_l5455e8* self);
bool fn_710054ead0(UnkEmmyAI_b0193*);
void fn_7100544a34(UnkEmmyActor_b55* self, char* data, bool on);
void fn_7100565ef0(UnkTutoHandle* handle, UnkTutoHandle** slot);
bool fn_710054ad2c(UnkEmmyAIView* self);
void fn_710053e5c0(UnkComponent_71004faad4* self);
void fn_710053f510(UnkEmmyAIComponent* self);
bool fn_7100543b30(UnkEmmyAIView* self);
UnkSlidingBlockMovement* fn_710054a2cc(void* entity);  // The entity's typed component lookup.
bool fn_710054aecc(UnkEmmyAI2_b62a3* self);
f32 fn_7100552ee4(UnkEmmyAI_b61* ai);
void fn_7100541de4(UnkEmmyActor_b55* self);
f32 fn_7100552d94(UnkSelf_7100552d94* self);
f32 fn_7100552e3c(UnkEmmyAI* ai);
void fn_7100554740(void* self, void* arg);
bool fn_7100556c00(UnkEmmyAI_b0068* ai, bool pending, const UnkEmmySearchCallback_b0068* a, const UnkEmmySearchCallback_b0068* b, u32 c, void* data, const UnkEmmySearchCallback_b0068& d);
void fn_710056a010(void* set, const void* value);
extern char g_unk_7101a48bc0[];
extern void* g_unk_7101a48c20[];
extern char g_unk_71726e20a8[] __attribute__((visibility("hidden")));
void fn_7100546a30(UnkEmmyRelaxAI_b59* self, u32 state, UnkActor* other, void* arg);
extern base::global::CStrId g_unk_71726e1f68 __attribute__((visibility("hidden")));
base::global::CRntVector<UnkListedItem*>* fn_7100552d7c();
void fn_71005479a0(UnkEmmyRelaxAI_b59* self);
// Hands the game manager the string id for the barrier state (the barrier or no-barrier name, or the default).
void PassEmmyBarrierStrIdToManager(UnkEmmyAI2_b57a3* self);
void fn_7100540dd0(char* self);
UnkLuaDoorTarget* fn_710055b104(void* object);
void fn_7100547428(UnkEmmyActor_b55* self, s32 state, UnkActor* target, bool b);
bool fn_710054782c(UnkEmmyRelaxAI_b59* self);
struct UnkEmmyAI_l54d16c;  // the E.M.M.I. AI component as its update reads it
void fn_710054d16c(UnkEmmyAI_l54d16c* self, f32 dt);
void fn_7100541fd4(UnkEmmyAI_b60* self);
UnkRecord_54715c* fn_710054715c(UnkRecord_54715c* self, const UnkRecord_54715c* other);
void fn_7100552324(UnkEmmyRelaxAI_b59* self);
struct UnkEmmyAI_l541974;  // the E.M.M.I. AI component as its stop reads it
void fn_7100541974(UnkEmmyAI_l541974* self);  // stops the AI; derived E.M.M.I.s call it first
void fn_7100541e64(UnkHandleAI_b0193* self);
base::math::UnkVector4D fn_710054b4b0(UnkEmmyAI_l54b93c* self);
extern void* g_unk_7101a49310[];
void fn_7100546654(UnkEmmyAI3_ovb0001* ai);
bool fn_7100544fb8(UnkEmmyAI_l544fb8* self, bool force);
struct UnkEmmyAI_l552a34;  // the E.M.M.I. AI component as its quiet flag's setter reads it
void fn_7100552a34(UnkEmmyAI_l552a34* self, bool value, bool force);
void fn_7100545138(UnkEmmyActor_b55* self);
void fn_7100552f10(UnkEmmyAIStagger_b57a3* self);
void fn_710054efb0(UnkEmmyMsgAI_A3_b64* self, u32 kind, f32 value);
bool fn_71005528fc(UnkStepper* self, const base::math::CVector2D* point);
extern base::global::CStrId g_unk_71726e1fc0 __attribute__((visibility("hidden")));
void fn_7100541690(char* self, bool value);
void fn_7100541e34(char* self, bool value);
void fn_7100565d38(UnkTutoHandle* handle, UnkTutoHandle** slot);
struct UnkEmmyAI_l559518;
// Clears the detection state and marks the player detected when it stands within the range of the current mode.
void fn_7100559518(UnkEmmyAI_l559518* self);
bool fn_71005472bc(UnkEmmyAI_b0068* ai);
struct UnkFarAI_l558bcc;      // the E.M.M.I. AI component as its reaction to a near target reads it
struct UnkFarEntity_l558bcc;  // the event's target
void fn_7100558bcc(UnkFarAI_l558bcc* self, UnkFarEntity_l558bcc* entity);
struct UnkEmmyLabAI_A2_b70;
// Writes the distance to the target, where one can be measured.
bool fn_7100546738(UnkEmmyLabAI_A2_b70* self, f32* distance, bool flag);
extern const base::global::CStrId g_unk_71726e1f70[3] __attribute__((visibility("hidden")));
// A direction in the plane, returned in memory. Constructed without a value, or as a 3D vector's projection.
struct UnkHeading2D : base::math::CVector2D {
    UnkHeading2D() {}
    UnkHeading2D(const UnkHeading2D& other) : UnkHeading2D(static_cast<const base::math::CVector2D&>(other)) {}
    UnkHeading2D(const base::math::CVector2D& v) {
        x = v.x;
        y = v.y;
    }
    explicit UnkHeading2D(const base::math::CVector3D& v) { fn_710007b430(this, &v); }
    UnkHeading2D& operator=(const UnkHeading2D& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};
// The direction the path between two points sets out in, or with `arriving` the one it arrives in.
UnkHeading2D fn_710055657c(UnkEmmyAI_l51aaec* self, const base::math::CVector2D* from, const base::math::CVector2D* to,
                           bool arriving);

// A set of the two sides (a bit each) the E.M.M.I. reaches, returned in memory.
struct UnkSides_l54efb0 {
    u32 value;
    UnkSides_l54efb0() { value = 0; }
    explicit UnkSides_l54efb0(u32 v) { value = v; }
    UnkSides_l54efb0(const UnkSides_l54efb0& other) : value(other.value) {}
    UnkSides_l54efb0& operator=(const UnkSides_l54efb0&) = default;
    void Remove(u32 side) { value = value & ~(1u << side); }
};
struct UnkStaggerAI_l54efb0;  // the E.M.M.I. AI component as its stagger reads it
UnkSides_l54efb0 fn_7100550f34(UnkStaggerAI_l54efb0* self);  // the sides no wall blocks
char* fn_710054abc4(char* p0, UnkActor* actor);

// A 2D point that is returned and passed in memory; it can be made from the x and y of a 3D one.
struct UnkPoint_l54a3a8 {
    f32 x;
    f32 y;

    UnkPoint_l54a3a8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l54a3a8(const base::math::CVector3D& v) { fn_710007b430(reinterpret_cast<base::math::CVector2D*>(this), &v); }
    UnkPoint_l54a3a8(const UnkPoint_l54a3a8& o) : x(o.x), y(o.y) {}
    UnkPoint_l54a3a8& operator=(const UnkPoint_l54a3a8& o) {
        x = o.x;
        y = o.y;
        return *this;
    }

    UnkPoint_l54a3a8 operator+(const UnkPoint_l54a3a8& o) const { return UnkPoint_l54a3a8(x + o.x, y + o.y); }
    UnkPoint_l54a3a8 operator-(const UnkPoint_l54a3a8& o) const { return UnkPoint_l54a3a8(x - o.x, y - o.y); }
    bool operator==(const UnkPoint_l54a3a8& o) const {
        return x - g_unk_7101647774 <= o.x && x + g_unk_7101647774 >= o.x && y - g_unk_7101647774 <= o.y &&
               g_unk_7101647774 + y >= o.y;
    }
};
struct UnkEmmyAI_l54a3a8;
struct UnkTarget_l54a3a8;
UnkPoint_l54a3a8 fn_710054a3a8(UnkEmmyAI_l54a3a8* self, UnkTarget_l54a3a8* target, const base::math::CVector3D* pos,
                               bool* unchanged);
