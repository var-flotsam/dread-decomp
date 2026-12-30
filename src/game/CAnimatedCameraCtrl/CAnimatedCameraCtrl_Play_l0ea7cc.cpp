// CAnimatedCameraCtrl's unit (tools/tu_map.py unit 2692): starts the controller from a property bag: reads the values
// the bag holds, takes the shot it is given or loads the one `path` names, picks the shot's animation by name and, when
// the holder's current controller is this one, begins at once.
#include <algorithm>

#include "../../game_s7/PropertyBagS7.h"
#include "../../game_s7/UnkIter.h"
#include "base/UnkAtExit.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAnimatedCameraCtrl.h"
#include "game/CameraView.h"
#include "game/PropertyBag.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU127.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU56.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

// A string id, one of the unit's statics.
__attribute__((visibility("hidden"))) extern const CStrId g_unk_7172a04760;

struct UnkAnimatedCameraStart_b0101;
void fn_71010e8998(UnkAnimatedCameraStart_b0101* self);
s32 fn_71010ec868(const char* name);  // the number of the interpolation curve it names

struct UnkNameList_71001b47b4;
u32 fn_71001b47b4(UnkNameList_71001b47b4* self, const char* name);

struct UnkRenderPool;
UnkSceneNode* fn_7100b74b9c(UnkRenderPool* pool, void* name, UnkSceneNode** out, const CStrId* id);

static const f32 kHalfPi_l0ea7cc = 1.5707964f;

// The slots of the game's id table this function reads that the table has no member for, named after their strings.
static inline const CStrId& EntityId() { return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0xf20[0]); }
static inline const CStrId& ManuallyControlledId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0x16b0[0x16c0 - 0x16b0]);
}
static inline const CStrId& InitInterpCurveId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0xf68[0]);
}
static inline const CStrId& AnimPosOffsetXId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0x7e0[0]);
}
static inline const CStrId& AnimPosOffsetYId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0x7e0[0x7e8 - 0x7e0]);
}
static inline const CStrId& AnimPosOffsetZId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0x7e0[0x7f0 - 0x7e0]);
}
static inline const CStrId& SoundListenerId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0x20f8[0x2120 - 0x20f8]);
}

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l0ea7cc(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    u64 key = id.data->Key();
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

static inline PropertyRecord* End_l0ea7cc(PropertyBag& bag) { return &bag.records.data[bag.records.count]; }

// Reads `size` bytes of the value `it` is the record of into `out`.
static inline void ReadAt_l0ea7cc(PropertyBag& bag, const PropertyRecord* it, void* out, u64 size) {
    CRntFile_Seek(&bag.stream, it->position, 0);
    fn_710007c70c(&bag.stream, out, size);
}

// Reads the bool named `id` into `out`, when the bag has one.
static inline void ReadBool_l0ea7cc(PropertyBag& bag, const CStrId& id, bool* out) {
    PropertyRecord* it = FindRecord_l0ea7cc(bag, id);
    if (it != End_l0ea7cc(bag) && it->kind == 'b')
        ReadAt_l0ea7cc(bag, it, out, 1);
}

// Reads the integer named `id` into `out`, when the bag has one.
static inline void ReadInt_l0ea7cc(PropertyBag& bag, const CStrId& id, s32* out) {
    PropertyRecord* it = FindRecord_l0ea7cc(bag, id);
    if (it != End_l0ea7cc(bag) && it->kind == 'i')
        ReadAt_l0ea7cc(bag, it, out, 4);
}

// Reads the number named `id`, stored as a float or an int, into `out`; leaves it when there is none.
static inline void ReadNumber_l0ea7cc(PropertyBag& bag, const CStrId& id, f32& out) {
    PropertyRecord* it = FindRecord_l0ea7cc(bag, id);
    if (it != End_l0ea7cc(bag)) {
        switch (it->kind) {
            case 'f':
                ReadAt_l0ea7cc(bag, it, &out, 4);
                break;
            case 'i': {
                s32 value;
                ReadAt_l0ea7cc(bag, it, &value, 4);
                out = value;
                break;
            }
        }
    }
}

// Reads the string named `id` into `out`, or empties it when there is none.
static inline void ReadString_l0ea7cc(PropertyBag& bag, const CStrId& id, CRntString& out) {
    PropertyRecord* it = FindRecord_l0ea7cc(bag, id);
    if (it != End_l0ea7cc(bag) && it->kind == 's') {
        char text[0x100];
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007ca94(&bag.stream, text);
        CRntString_AssignCString(&out, text);
    } else if (out.data && *out.data) {
        CRntString_AssignCString(&out, g_empty_text);
    }
}

// Whether the bag has a text named `id`, and that text.
static inline bool GetText_l0ea7cc(PropertyBag& bag, const CStrId& id, const char** text) {
    PropertyRecord* it = FindRecord_l0ea7cc(bag, id);
    if (it != End_l0ea7cc(bag) && it->kind == 's') {
        *text = reinterpret_cast<const char*>(bag.stream.data) + it->position;
        return true;
    }
    return false;
}

struct UnkCameraEffects_l0ea7cc {
    u8 pad_0x0[0x50];
    UnkAnimEffect* effect;  // 0x50
};

// The object the camera is played for.
struct UnkCameraSource_l0ea7cc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
    u8 pad_0x78[0x228 - 0x78];
    UnkCameraEffects_l0ea7cc* effects;  // 0x228

    const base::math::Matrix44& GetMatrix() const { return fn_710002614c(&xform); }
};
static_assert(__builtin_offsetof(UnkCameraSource_l0ea7cc, effects) == 0x228, "layout");

// The shot: a scene node with the camera's animations; its rate turns a frame into a time.
struct UnkCameraShot_l0ea7cc {
    u8 pad_0x0[0x18];
    u8 animations[0xd8 - 0x18];  // 0x18, a name list
    f32 frame_rate;              // 0xd8

    f32 TimeOf(s32 frame) const { return frame / frame_rate; }
    s32 FindAnimation(const char* name) {
        return fn_71001b47b4(reinterpret_cast<UnkNameList_71001b47b4*>(animations), name);
    }
};
static_assert(__builtin_offsetof(UnkCameraShot_l0ea7cc, frame_rate) == 0xd8, "layout");

struct UnkCameraHolderRef_l0ea7cc {
    u8 pad_0x0[0x10];
    CCameraComponent* holder;  // 0x10
};

struct UnkAnimatedCamera_l0ea7cc {
    u8 pad_0x0[0x18];
    void* field_0x18;
    u8 pad_0x20[0x18];
    CameraView view;  // 0x38
    u8 pad_0x68[0xb0 - 0x68];
    UnkCameraHolderRef_l0ea7cc* holder;  // 0xb0
    u8 pad_0xb8[0x264 - 0xb8];
    bool field_0x264;
    u8 pad_0x265[0x2a0 - 0x265];
    bool owns_shot;  // 0x2a0
    UnkCameraShot_l0ea7cc* shot;  // 0x2a8
    CFilePathStrId path;  // 0x2b0
    CStrId field_0x2b8;
    bool manually_controlled;  // 0x2c0
    f32 field_0x2c4;
    f32 field_0x2c8;
    f32 exit_interp_time;  // 0x2cc
    bool exit_interp_storing_values;  // 0x2d0
    s32 init_interp_curve;  // 0x2d4
    s32 exit_interp_curve;  // 0x2d8
    f32 init_interp_time;  // 0x2dc
    CRntString start_callback;  // 0x2e0
    u8 pad_0x310[0x3a8 - 0x310];
    UnkCameraCallback on_start;  // 0x3a8
    CRntString end_callback;  // 0x3b8
    u8 pad_0x3e8[0x480 - 0x3e8];
    UnkCameraCallback on_end;  // 0x480
    bool hide_gui;  // 0x490
    s32 animation;  // 0x494
    bool field_0x498;
    f32 init_interp_factor;  // 0x49c
    f32 duration;  // 0x4a0
    bool exit_wants_to_force_entities_in_fov;  // 0x4a4
    bool reset_interp_on_possess;  // 0x4a5
    CVector3D anim_pos_offset;  // 0x4a8
    WeakHandle* source;  // 0x4b8
    CVector3D angle;  // 0x4c0
    u8 pad_0x4cc[0x4dc - 0x4cc];
    s32 state;  // 0x4dc
    CameraView start_view;  // 0x4e0
    u8 pad_0x510[0x594 - 0x510];
    s32 sound_listener;  // 0x594

    void DropShot() {
        if (shot) {
            if (owns_shot)
                fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(shot), 0);
            shot = nullptr;
        }
    }

    void SetAngle(f32 y) {
        angle.x = 0.0f;
        angle.y = y;
        angle.z = 0.0f;
    }

    // Sets the third angle to `roll` or its opposite when the source's matrix has 1 or -1 in its seventh entry.
    void SetRoll(const UnkCameraSource_l0ea7cc* actor, f32 roll, const bool& invert);
};
static_assert(__builtin_offsetof(UnkAnimatedCamera_l0ea7cc, shot) == 0x2a8, "layout");
static_assert(__builtin_offsetof(UnkAnimatedCamera_l0ea7cc, start_callback) == 0x2e0, "layout");
static_assert(__builtin_offsetof(UnkAnimatedCamera_l0ea7cc, on_end) == 0x480, "layout");
static_assert(__builtin_offsetof(UnkAnimatedCamera_l0ea7cc, source) == 0x4b8, "layout");
static_assert(__builtin_offsetof(UnkAnimatedCamera_l0ea7cc, sound_listener) == 0x594, "layout");

// Whether `a` lies within a tenth of `b`.
static inline bool IsAlong_l0ea7cc(f32 a, f32 b) { return a - 0.1f <= b && a + 0.1f >= b; }

inline void UnkAnimatedCamera_l0ea7cc::SetRoll(const UnkCameraSource_l0ea7cc* actor, f32 roll, const bool& invert) {
    if (IsAlong_l0ea7cc(actor->GetMatrix().m[6], 1.0f))
        angle.z = roll;
    else if (IsAlong_l0ea7cc(actor->GetMatrix().m[6], -1.0f))
        angle.z = -roll;
    if (invert)
        angle.z = -angle.z;
}

// The game copies a view's vectors as Vector3 does, word by word.
static inline Vector3& AsVector3_l0ea7cc(CVector3D& v) { return reinterpret_cast<Vector3&>(v); }

static inline void SetCallback_l0ea7cc(UnkCameraCallback& slot, UnkCameraCallback callback) {
    slot.function = callback.function;
    slot.object = callback.object;
}

// Which of the two animations to take, "CameraLeft" when true: the other way round when `inverted`.
static inline bool ShowsLeft_l0ea7cc(bool left, bool inverted) { return left != inverted; }

static inline UnkRegistry_0x70* FileRegistry_l0ea7cc() {
    if (!g_unk_7101d4b5a0) {
        UnkRegistry_0x70* p = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(p);
        g_unk_7101d4b5a0 = p;
    }
    return g_unk_7101d4b5a0;
}

static inline bool FileExists_l0ea7cc(const CFilePathStrId& path) {
    UnkRegistry_0x70* registry = FileRegistry_l0ea7cc();
    UnkStrPair_0x10 pair;
    fn_710008d2ec(&pair, &path);
    bool known = fn_7100087850(registry, &pair);
    fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&pair));
    return known;
}

void fn_71010ea7cc(UnkAnimatedCamera_l0ea7cc* self, PropertyBag* params, void* source_object,
                   const CFilePathStrId* path, UnkShot_l06a9cc* shot, UnkCameraCallback on_start, UnkCameraCallback on_end) {
    auto* source = static_cast<UnkCameraSource_l0ea7cc*>(source_object);
    if (!params) {
        if (!source)
            self->DropShot();
        return;
    }

    PropertyBag& bag = *params;
    self->DropShot();
    self->SetAngle(0.0f);
    s32 frame = 0;
    const char* entity;
    if (GetText_l0ea7cc(bag, EntityId(), &entity) && !source && entity) {
        if (*entity) {
            UnkGameManager* manager = g_unk_7101d47310;
            u64 key;
            u32 flags;
            CStrId id(entity, true);
            u32 flags_value = g_unk_71727bebb8;
            key = id.data->Key();
            flags = flags_value;
            source = reinterpret_cast<UnkCameraSource_l0ea7cc*>(fn_7100debbc8(manager, &key, &flags));
        } else {
            source = nullptr;
        }
    }
    bool flag = true;
    ReadBool_l0ea7cc(bag, g_unk_7172a04760, &flag);
    self->field_0x264 = flag && source != nullptr;
    self->manually_controlled = false;
    ReadBool_l0ea7cc(bag, ManuallyControlledId(), &self->manually_controlled);
    ReadString_l0ea7cc(bag, GameManagerIdTable().field_0x21d0, self->start_callback);
    SetCallback_l0ea7cc(self->on_start, on_start);
    ReadString_l0ea7cc(bag, GameManagerIdTable().field_0xf10, self->end_callback);
    SetCallback_l0ea7cc(self->on_end, on_end);
    bool raw_change = false;
    ReadBool_l0ea7cc(bag, GameManagerIdTable().field_0x1d40, &raw_change);
    self->field_0x498 = !raw_change;
    self->hide_gui = true;
    ReadBool_l0ea7cc(bag, GameManagerIdTable().field_0x1370, &self->hide_gui);

    self->exit_interp_time = -1.0f;
    ReadNumber_l0ea7cc(bag, GameManagerIdTable().field_0xf60, self->exit_interp_time);
    const char* curve;
    self->init_interp_curve = 6;
    if (GetText_l0ea7cc(bag, InitInterpCurveId(), &curve) && curve && *curve)
        self->init_interp_curve = fn_71010ec868(curve);
    if (self->init_interp_curve == 6)
        self->init_interp_curve = 0;
    self->exit_interp_curve = 6;
    if (GetText_l0ea7cc(bag, GameManagerIdTable().field_0xf70, &curve) && curve && *curve)
        self->exit_interp_curve = fn_71010ec868(curve);
    if (self->exit_interp_curve == 6)
        self->exit_interp_curve = 0;
    self->exit_interp_storing_values = false;
    ReadBool_l0ea7cc(bag, GameManagerIdTable().field_0xf58, &self->exit_interp_storing_values);

    bool invert_side = false;
    ReadBool_l0ea7cc(bag, GameManagerIdTable().field_0x14f0, &invert_side);
    ReadInt_l0ea7cc(bag, GameManagerIdTable().field_0x1448, &frame);
    self->init_interp_factor = -1.0f;
    ReadNumber_l0ea7cc(bag, GameManagerIdTable().field_0x1488, self->init_interp_factor);
    bool invert_ang = false;
    ReadBool_l0ea7cc(bag, GameManagerIdTable().field_0x14e8, &invert_ang);
    self->init_interp_time = self->field_0x498 ? 0.5f : -1.0f;
    ReadNumber_l0ea7cc(bag, GameManagerIdTable().field_0x1490, self->init_interp_time);
    self->duration = -1.0f;
    ReadNumber_l0ea7cc(bag, GameManagerIdTable().field_0xeb0, self->duration);
    self->exit_wants_to_force_entities_in_fov = false;
    ReadBool_l0ea7cc(bag, GameManagerIdTable().field_0xf78, &self->exit_wants_to_force_entities_in_fov);
    self->reset_interp_on_possess = false;
    ReadBool_l0ea7cc(bag, GameManagerIdTable().field_0x1de0, &self->reset_interp_on_possess);
    self->anim_pos_offset.x = 0.0f;
    self->anim_pos_offset.y = 0.0f;
    self->anim_pos_offset.z = 0.0f;
    ReadNumber_l0ea7cc(bag, AnimPosOffsetXId(), self->anim_pos_offset.x);
    ReadNumber_l0ea7cc(bag, AnimPosOffsetYId(), self->anim_pos_offset.y);
    ReadNumber_l0ea7cc(bag, AnimPosOffsetZId(), self->anim_pos_offset.z);
    s32 sound_listener = 1;
    ReadInt_l0ea7cc(bag, SoundListenerId(), &sound_listener);
    self->sound_listener = sound_listener;

    self->field_0x2b8.Reset();
    self->path = *path;
    bool owns_shot;
    if (shot) {
        self->shot = reinterpret_cast<UnkCameraShot_l0ea7cc*>(shot);
        owns_shot = false;
    } else {
        if (!FileExists_l0ea7cc(self->path)) {
            self->shot = nullptr;
            self->state = 2;
            return;
        }
        UnkRenderManager* manager = g_unk_7101d47300;
        UnkSceneNode* node = nullptr;
        fn_7100b74b9c(manager->field_0x218, &self->path, &node, &g_empty_str_id);
        fn_7100219ae0(manager, node, 0);
        self->shot = reinterpret_cast<UnkCameraShot_l0ea7cc*>(node);
        owns_shot = true;
    }
    self->owns_shot = owns_shot;

    const char* name = nullptr;
    GetText_l0ea7cc(bag, GameManagerIdTable().field_0x7d8, &name);
    if (source) {
        bool named = false;
        bool left = true;
        if (name && *name)
            named = true;
        else
            left = ShowsLeft_l0ea7cc(!(source->GetMatrix().m[8] < 0.0f), invert_side);
        AssignRef(&self->source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(source)));
        if (self->source) {
            if (auto* actor = reinterpret_cast<UnkCameraSource_l0ea7cc*>(self->source->target)) {
                if (actor->effects && actor->effects->effect)
                    fn_7100143618(actor->effects->effect, false, 0.0f);
            }
        }
        if (named) {
            self->animation = self->shot->FindAnimation(name);
            if (self->animation >= 0) {
                if (invert_ang)
                    self->SetAngle(-kHalfPi_l0ea7cc);
                else
                    self->SetAngle(kHalfPi_l0ea7cc);
            } else {
                self->animation = 0;
                if (invert_ang)
                    self->SetAngle(-kHalfPi_l0ea7cc);
            }
        } else if (left) {
            self->animation = self->shot->FindAnimation("CameraLeft");
            if (self->animation >= 0) {
                if (invert_ang) {
                    self->SetAngle(kHalfPi_l0ea7cc);
                } else {
                    self->SetAngle(-kHalfPi_l0ea7cc);
                    self->SetRoll(source, -kHalfPi_l0ea7cc, invert_side);
                }
            } else {
                self->animation = 0;
                if (invert_ang)
                    self->SetAngle(-kHalfPi_l0ea7cc);
            }
        } else {
            self->animation = self->shot->FindAnimation("CameraRight");
            if (self->animation >= 0) {
                if (invert_ang) {
                    self->SetAngle(-kHalfPi_l0ea7cc);
                } else {
                    self->SetAngle(kHalfPi_l0ea7cc);
                    self->SetRoll(source, kHalfPi_l0ea7cc, invert_side);
                }
            } else {
                self->animation = 0;
                if (invert_ang)
                    self->SetAngle(-kHalfPi_l0ea7cc);
            }
        }
    } else {
        ResetRef(&self->source);
        self->animation = 0;
        self->SetAngle(0.0f);
    }

    self->field_0x2c4 = 0.0f;
    self->field_0x2c8 = 0.0f;
    if (frame > 0)
        self->field_0x2c4 = self->shot->TimeOf(frame);

    if (self->field_0x18 && fn_71010e2080(self->holder ? self->holder->holder : nullptr) ==
                                 reinterpret_cast<UnkCameraCtrl*>(self)) {
        fn_71010e8998(reinterpret_cast<UnkAnimatedCameraStart_b0101*>(self));
        AsVector3_l0ea7cc(self->start_view.position) = AsVector3_l0ea7cc(self->view.position);
        AsVector3_l0ea7cc(self->start_view.direction) = AsVector3_l0ea7cc(self->view.direction);
        AsVector3_l0ea7cc(self->start_view.up) = AsVector3_l0ea7cc(self->view.up);
        self->start_view.fov = self->view.fov;
        self->start_view.roll = self->view.roll;
        self->start_view.target_distance = self->view.target_distance;
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
