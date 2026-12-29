// Copies the translation and rotation angles of a Transform (include/game/UnkXformNode.h) into a
// transform node held at a fixed offset, through that node type's translation and angle setters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkModel.h"
#include "game/UnkSceneObject.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkXformNode.h"

void fn_710020d4b8(UnkXformNode* node, const base::math::Vector3* v);  // translation
void fn_710020d5b8(UnkXformNode* node, const base::math::Vector3* v);  // angles
void fn_7100206194(UnkXformNode* node, const base::math::Vector3* v);  // translation
void fn_71002063e8(UnkXformNode* node, const base::math::Vector3* v);  // angles
void fn_7100208d58(UnkXformNode* node, const base::math::Vector3* v);  // translation
void fn_7100208e24(UnkXformNode* node, const base::math::Vector3* v);  // angles
void fn_71001fb294(UnkXformNode* node, const base::math::Vector3* v);  // translation
void fn_71001fb360(UnkXformNode* node, const base::math::Vector3* v);  // angles

typedef void (*UnkVec3Setter)(UnkXformNode* node, const base::math::Vector3* v);

template <UnkVec3Setter SetTranslation, UnkVec3Setter SetAngle>
static inline void CopyPose(char* node, Transform* x) {
    UnkXformNode* n = reinterpret_cast<UnkXformNode*>(node);
    {
        base::math::Vector3 t = x->GetTranslation();
        SetTranslation(n, &t);
    }
    {
        base::math::Vector3 a = x->GetAngle();
        SetAngle(n, &a);
    }
}

void fn_71001439d8(char* self, Transform* x) {
    UnkModel* model = reinterpret_cast<UnkModel*>(self);
    CopyPose<fn_710020d4b8, fn_710020d5b8>(model->field_0x20, x);
}

void fn_710014555c(char* self, Transform* x) {
    CopyPose<fn_7100206194, fn_71002063e8>(self + 0x20, x);
}

void fn_71001474fc(char* self, Transform* x) {
    UnkSwitchObject* object = reinterpret_cast<UnkSwitchObject*>(self);
    CopyPose<fn_7100208d58, fn_7100208e24>(reinterpret_cast<char*>(object->field_0x28), x);
}

void fn_7100147694(char* self, Transform* x) {
    CopyPose<fn_7100208d58, fn_7100208e24>(self + 0x8, x);
}

void fn_7100149690(char* self, Transform* x) {
    UnkSceneObject* object = reinterpret_cast<UnkSceneObject*>(self);
    CopyPose<fn_71001fb294, fn_71001fb360>(reinterpret_cast<char*>(object->field_0x20), x);
}
