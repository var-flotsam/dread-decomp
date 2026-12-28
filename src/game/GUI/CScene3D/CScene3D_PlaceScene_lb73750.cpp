// GUI::CScene3D (tools/tu_map.py unit 1715): eases the camera and the model toward their targets, then places the
// scene's entity, its props and the camera, as GUI::CModel3D does for its model (fn_71011f48dc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAim.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkTU127.h"
#include "game/UnkTU131.h"
#include "game/UnkTU244.h"
#include "game/UnkTU341.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntString;
using base::math::Vector3;

struct UnkFXComponent_ovb51;
struct UnkGuiScreen;

void fn_71011576dc(UnkFXComponent_ovb51* self, f32 scale);
bool CModelUpdaterComponent_TryGetEntryTranslationById(char* self, const u64* id, u32* out);
void fn_7100205f98(void* xform, f32 fov, f32 near, f32 far, const UnkMinimapVec3* eye);
void fn_7100b72e5c(UnkGuiScreen* self, bool on);  //Starts or stops listening to the input.

extern u32 g_unk_710164d278;  // the camera's near distance
extern u32 g_unk_710164d274;  // the camera's far distance

// The display state (fn_71011cde14) as the scene reads it.
struct UnkSceneState_lb73750 {
    u8 pad_0x0[0x10];
    f32 turn;  // 0x10
    u8 pad_0x14[0x8];
    f32 scale;  // 0x1c
    u8 pad_0x20[0x14];
    f32 alpha;    // 0x34
    s32 stage_key;    // 0x38: 0x7fffffff for none
    bool active;  // 0x3c
    bool shown;   // 0x3d

    bool Visible() const { return active && shown && alpha > 0.0f; }
};

struct UnkModelPart_lb73750 {
    u8 pad_0x0[0x50];
    UnkModel* model;  // 0x50
    u8 pad_0x58[0x8];
    f32 height;  // 0x60

    void SetScale(f32 value) {
        if (model) {
            Vector3 scale(value, value, value);
            fn_71001435f0(model, &scale);
        }
    }
};

struct UnkSceneEntity_lb73750 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void SetPosition(const Vector3* position, bool snap);  // vf_0xd0
    virtual void SetRotation(const Vector3* rotation, bool snap);  // vf_0xd8

    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    Vector3 scale;    // 0x94
    u8 pad_0xa0[0x188];
    UnkModelPart_lb73750* part;  // 0x228
    u8 pad_0x230[0x50];
    UnkFXComponent_ovb51* fx;  // 0x280
    u8 pad_0x288[0x128];
    bool position_changed;  // 0x3b0
    u8 pad_0x3b1[0xf];
    bool rotation_changed;  // 0x3c0

    void Show(bool on) { fn_7100232864(reinterpret_cast<UnkEntityState*>(this), on); }
    void MoveTo(const Vector3& position) {
        xform.SetTranslation(position);
        position_changed = true;
    }
    void TurnTo(const Vector3& rotation) {
        xform.SetAngle(rotation);
        rotation_changed = true;
    }
    void SetScale(f32 value) { scale = Vector3(value, value, value); }
};
static_assert(__builtin_offsetof(UnkSceneEntity_lb73750, scale) == 0x94, "layout");
static_assert(__builtin_offsetof(UnkSceneEntity_lb73750, rotation_changed) == 0x3c0, "layout");

// An entity the scene shows beside its own (GUI::SceneProp, include/game/GUI/SceneProps.h).
struct UnkSceneProp_lb73750 {
    UnkSceneEntity_lb73750* entity;
    bool turns_with_model;  // 0x8
    Vector3 position;       // 0xc
    Vector3 rotation;       // 0x18
    f32 scale;              // 0x24
};
static_assert(sizeof(UnkSceneProp_lb73750) == 0x28, "layout");

struct UnkScenePropNode_lb73750 {
    UnkSceneProp_lb73750* prop;
    UnkScenePropNode_lb73750* next;
};

// The camera of the scene's stage.
struct UnkSceneCamera_lb73750 {
    u8 pad_0x0[0x20];
    u8 view[0xfb];       // 0x20
    bool field_0x11b;    // its distance changed
    u8 pad_0x11c[0x14];
    void* field_0x130;

    void SetView(f32 fov, f32 near, f32 far, const Vector3& eye) {
        fn_7100205f98(view, fov, near, far, reinterpret_cast<const UnkMinimapVec3*>(&eye));
    }
    // Takes the opposite of the direction.
    void SetDirection(const Vector3& back) {
        fn_71001453c4(reinterpret_cast<UnkSceneObj_71010e2278*>(this),
                      reinterpret_cast<UnkArg2_71010e2278*>(const_cast<Vector3*>(&back)));
    }
    void SetDistance(f32 distance) {
        fn_71001bab1c(field_0x130, distance);
        field_0x11b = true;
    }
};
static_assert(__builtin_offsetof(UnkSceneCamera_lb73750, field_0x130) == 0x130, "layout");

// The GUI root's frame of the scene (fn_71011b7a4c).
struct UnkSceneFrame_lb73750 {
    u8 pad_0x0[0x18];
    UnkSceneCamera_lb73750* camera;
};

// The scene as it is placed here (include/reflected/GUI/CScene3D.h names its members).
struct UnkScene3D_lb73750 : UnkGuiDisplayObject {
    u8 pad_0x198[0x88];
    f32 distance_speed;         // 0x220
    f32 model_distance;         // 0x224
    f32 model_distance_target;  // 0x228
    u8 pad_0x22c[0x8];
    f32 height_speed;    // 0x234
    f32 rotation_speed;  // 0x238
    f32 model_rotation;  // 0x23c: -10000 before the first one
    u8 pad_0x240[0x3c];
    f32 center_to_floor;  // 0x27c
    bool scale_entity;    // 0x280
    u8 pad_0x281[0x3b];
    f32 camera_height;  // 0x2bc
    f32 pitch_speed;    // 0x2c0
    f32 camera_height_target;
    f32 camera_pitch_target;  // 0x2c8
    f32 camera_pitch;
    f32 depth_speed;             // 0x2d0
    f32 camera_distance_target;  // 0x2d4
    f32 camera_distance;
    f32 camera_depth_offset;  // 0x2dc
    CRntString target_node;   // 0x2e0: the entity's node the camera looks at
    f32 camera_fov;           // 0x310
    Vector3 entity_offset;    // 0x314
    Vector3 entity_offset_2;  // 0x320
    bool snap_entity;         // 0x32c
    u8 pad_0x32d[0x3];
    UnkSceneEntity_lb73750* entity;  // 0x330
    u8 pad_0x338[0x48];
    UnkScenePropNode_lb73750* props;  // 0x380
    u8 pad_0x388[0x18];
    f32 fixed_camera_near;  // 0x3a0
    f32 fixed_camera_far;
    f32 fixed_camera_fov;
    Vector3 fixed_camera_eye;   // 0x3ac
    Vector3 fixed_camera_back;  // 0x3b8
    f32 fixed_camera_distance;  // 0x3c4
    bool use_fixed_camera;      // 0x3c8
    u8 pad_0x3c9[0x9f];
    u8 process_input;  // 0x468
    u8 pad_0x469[0x9a7];
    void* camera_animation;  // 0xe10

    void MarkDirty() {
        if (!field_0x184) {
            field_0x184 = true;
            vf_0xa0();
        }
    }
    void SetCameraDistanceTarget(f32 value) {
        camera_distance_target = value;
        MarkDirty();
    }
    void SetCameraHeightTarget(f32 value) {
        camera_height_target = value;
        MarkDirty();
    }
};
static_assert(__builtin_offsetof(UnkScene3D_lb73750, center_to_floor) == 0x27c, "layout");
static_assert(__builtin_offsetof(UnkScene3D_lb73750, target_node) == 0x2e0, "layout");
static_assert(__builtin_offsetof(UnkScene3D_lb73750, entity) == 0x330, "layout");
static_assert(__builtin_offsetof(UnkScene3D_lb73750, use_fixed_camera) == 0x3c8, "layout");
static_assert(__builtin_offsetof(UnkScene3D_lb73750, camera_animation) == 0xe10, "layout");

static inline void AddTo(Vector3& a, const Vector3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

// `v` turned by three angles.
static inline Vector3 Turned(const Vector3& v, const Vector3& angles) {
    return fn_710007a450(const_cast<Vector3*>(&v), &angles);
}

// A flag set in both, as a byte (src/game/UnkGuiItemState.cpp).
static inline u8 UnkBothSet(u8 a, u8 b) { return a ? b : 0; }

// Eases `value` toward `target` at `speed`, a thirtieth of the way per unit.
static inline void Ease(f32& value, f32 target, f32 speed, f32 tolerance) {
    if (__builtin_fabsf(target - value) > tolerance)
        value = value + speed * (target - value) / 30.0f;
}

// The same for an angle, the short way round.
static inline void EaseAngle(f32& value, const f32& target, const f32& speed, f32 tolerance) {
    if (__builtin_fabsf(target - value) > tolerance) {
        f32 angle = value;
        fn_710007a170(reinterpret_cast<UnkAim*>(&angle), target);
        f32 step = (target - angle) * speed / 30.0f;
        value += step;
    }
}

void fn_7100b73750(UnkGuiScreen* scene) {
    UnkScene3D_lb73750* self = reinterpret_cast<UnkScene3D_lb73750*>(scene);
    UnkSceneState_lb73750* state = reinterpret_cast<UnkSceneState_lb73750*>(fn_71011cde14(self));
    if (state->stage_key == 0x7fffffff)
        return;
    UnkSceneCamera_lb73750* camera =
        reinterpret_cast<UnkSceneFrame_lb73750*>(fn_71011b7a4c(g_unk_717271e8f8, state->stage_key))->camera;

    if (!(self->model_distance >= 0.0f) || !(self->distance_speed >= 0.0f))
        self->model_distance = self->model_distance_target;
    else
        Ease(self->model_distance, self->model_distance_target, self->distance_speed, 0.01f);

    if (!(self->camera_height >= 0.0f) || !(self->height_speed >= 0.0f))
        self->camera_height = self->camera_height_target;
    else
        Ease(self->camera_height, self->camera_height_target, self->height_speed, 0.01f);

    if (!(self->pitch_speed >= 0.0f))
        self->camera_pitch = self->camera_pitch_target;
    else
        EaseAngle(self->camera_pitch, self->camera_pitch_target, self->pitch_speed, 0.001f);

    if (!self->camera_animation)
        self->SetCameraDistanceTarget(self->model_distance + self->camera_depth_offset);
    if (!(self->depth_speed >= 0.0f))
        self->camera_distance = self->camera_distance_target;
    else
        Ease(self->camera_distance, self->camera_distance_target, self->depth_speed, 0.001f);

    if (!(self->model_rotation > -10000.0f) || !(self->rotation_speed >= 0.0f))
        self->model_rotation = state->turn;
    else
        Ease(self->model_rotation, state->turn, self->rotation_speed, 0.01f);

    if (self->entity) {
        f32 height = self->center_to_floor;
        self->entity->Show(state->Visible());
        if (state->Visible()) {
            f32 node_height = 0.0f;
            if (UnkModelPart_lb73750* part = self->entity->part) {
                if (self->target_node.data && *self->target_node.data) {
                    Vector3 node(0.0f, 0.0f, 0.0f);
                    u64 id;
                    fn_7100066630(&id, &self->target_node);
                    CModelUpdaterComponent_TryGetEntryTranslationById(reinterpret_cast<char*>(part), &id,
                                                                      reinterpret_cast<u32*>(&node));
                    node_height = node.y;
                }
            }
            if (self->entity->fx && self->scale_entity)
                fn_71011576dc(self->entity->fx, state->scale);
            if (UnkModelPart_lb73750* part = self->entity->part) {
                if (self->scale_entity)
                    part->SetScale(state->scale);
                u64 id = GameManagerIdTable().field_0xd18.data->Key();
                if (fn_71011735d0(reinterpret_cast<UnkModelPart_l1f48dc*>(part), &id))
                    height = part->height;
            }
            if (!self->camera_animation)
                self->SetCameraHeightTarget(node_height + height);

            Vector3 sum(0.0f, height, 0.0f);
            AddTo(sum, self->entity_offset);
            AddTo(sum, self->entity_offset_2);
            Vector3 offset = sum;
            Vector3 position = Turned(offset, Vector3(0.0f, self->model_rotation, 0.0f));
            AddTo(position, Vector3(0.0f, -self->camera_height, -self->model_distance));
            if (self->snap_entity) {
                self->entity->SetPosition(&position, true);
                self->snap_entity = false;
            } else {
                self->entity->MoveTo(position);
            }
            self->entity->TurnTo(Vector3(0.0f, self->model_rotation, 0.0f));
        }
    }

    for (UnkScenePropNode_lb73750* node = self->props; node; node = node->next) {
        UnkSceneProp_lb73750* prop = node->prop;
        prop->entity->Show(UnkBothSet(state->active, state->shown) && state->alpha > 0.0f);
        if (!state->Visible())
            continue;

        Vector3 position = prop->position;
        if (prop->turns_with_model) {
            position = Turned(position, Vector3(0.0f, self->model_rotation, 0.0f));
            AddTo(position, Vector3(0.0f, -self->camera_height, -self->model_distance));
        } else {
            AddTo(position, Vector3(0.0f, 0.0f, -self->model_distance));
        }
        prop->entity->SetPosition(&position, true);

        Vector3 rotation = prop->rotation;
        if (prop->turns_with_model)
            AddTo(rotation, Vector3(0.0f, self->model_rotation, 0.0f));
        prop->entity->SetRotation(&rotation, true);

        prop->entity->SetScale(prop->scale);
        if (UnkModelPart_lb73750* part = prop->entity->part)
            part->SetScale(prop->scale);
    }

    if (state->Visible()) {
        if (self->use_fixed_camera) {
            camera->SetView(self->fixed_camera_fov, self->fixed_camera_near, self->fixed_camera_far,
                            self->fixed_camera_eye);
            const Vector3& back = self->fixed_camera_back;
            camera->SetDirection(Vector3(-back.x, -back.y, -back.z));
            camera->SetDistance(self->fixed_camera_distance);
        } else {
            camera->SetView(self->camera_fov, reinterpret_cast<const f32&>(g_unk_710164d278),
                            reinterpret_cast<const f32&>(g_unk_710164d274), Vector3(0.0f, 0.0f, 0.0f));
            camera->SetDirection(Turned(Vector3(0.0f, 0.0f, -1.0f), Vector3(self->camera_pitch, 0.0f, 0.0f)));
            camera->SetDistance(self->camera_distance);
        }
        self->vf_0x68();
    }
    self->vf_0x90();
    fn_7100b72e5c(scene, fn_71011cde14(self)->field_0x3c && self->entity && self->process_input != 0);
}
