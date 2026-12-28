// Member fields of CExplosionGfx (its class getter's x4 function, fn_7100ddf434). Written from
// tools/refl_attrs.py's draft; the parser stops at defaults copied from global vectors, which
// were added by hand. Those copies are member by member (the original loads the components as
// integers and merges neighbours, unlike a copy of the whole vector). The three globals are
// constants reached through the GOT (names unknown).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CExplosionGfx.h"
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CVariable;
using base::reflection::CFunction;
using base::reflection::UnkTunable;
struct UnkReflType;

extern const base::math::CVector4D g_unk_71016477c4;
void fn_7100ddf434(CClass* cls) {
    CVariable* field0 = AddReflectedField(cls, CStrId("fLength", true), base::reflection::ValueType<f32>(), 0xd4, -1, -1);
    field0->attrs.Add<f32>(base::reflection::attr::DefaultValue(), -1.0f);
    CVariable* field1 = AddReflectedField(cls, CStrId("sParticlesPath", true), base::reflection::ValueType<base::global::CFilePathStrId>(), 0xa0, -1, -1);
    field1->attrs.Add<base::global::CFilePathStrId>(base::reflection::attr::DefaultValue(), base::global::CFilePathStrId(g_empty_file_path_id));
    CVariable* field2 = AddReflectedField(cls, CStrId("sAdditionalParticlesPath", true), base::reflection::ValueType<base::global::CFilePathStrId>(), 0xa8, -1, -1);
    field2->attrs.Add<base::global::CFilePathStrId>(base::reflection::attr::DefaultValue(), base::global::CFilePathStrId(g_empty_file_path_id));
    CVariable* field3 = AddReflectedField(cls, CStrId("sMeshPath", true), base::reflection::ValueType<base::global::CFilePathStrId>(), 0xb0, -1, -1);
    field3->attrs.Add<base::global::CFilePathStrId>(base::reflection::attr::DefaultValue(), base::global::CFilePathStrId(g_empty_file_path_id));
    CVariable* field4 = AddReflectedField(cls, CStrId("fMainExplosionScale", true), base::reflection::ValueType<f32>(), 0xb8, -1, -1);
    field4->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 1.0f);
    CVariable* field5 = AddReflectedField(cls, CStrId("vRandomScale", true), base::reflection::ValueType<base::math::CVector2D>(), 0xbc, -1, -1);
    field5->attrs.Add<base::math::CVector2D>(base::reflection::attr::DefaultValue(), base::math::CVector2D{g_unk_7101647788.x, g_unk_7101647788.y});
    CVariable* field6 = AddReflectedField(cls, CStrId("uAmount", true), base::reflection::ValueType<u32>(), 0xd0, -1, -1);
    field6->attrs.Add<u32>(base::reflection::attr::DefaultValue(), 0x1u);
    CVariable* field7 = AddReflectedField(cls, CStrId("fRadius", true), base::reflection::ValueType<f32>(), 0xc4, -1, -1);
    field7->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 0.0f);
    CVariable* field8 = AddReflectedField(cls, CStrId("fRadiusAmplitude", true), base::reflection::ValueType<f32>(), 0xc8, -1, -1);
    field8->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 0.0f);
    field8->attrs.Add<f32>(base::reflection::attr::MinValue(), 0.0f);
    field8->attrs.Add<f32>(base::reflection::attr::MaxValue(), 1.0f);
    CVariable* field9 = AddReflectedField(cls, CStrId("fRandomArcAmplitude", true), base::reflection::ValueType<f32>(), 0xcc, -1, -1);
    field9->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 0.0f);
    field9->attrs.Add<f32>(base::reflection::attr::MinValue(), 0.0f);
    field9->attrs.Add<f32>(base::reflection::attr::MaxValue(), 1.0f);
    CVariable* field10 = AddReflectedField(cls, CStrId("vRandomDelay", true), base::reflection::ValueType<base::math::CVector2D>(), 0xd8, -1, -1);
    field10->attrs.Add<base::math::CVector2D>(base::reflection::attr::DefaultValue(), base::math::CVector2D{g_unk_7101647780.x, g_unk_7101647780.y});
    CVariable* field11 = AddReflectedField(cls, CStrId("oConstantColor0TransitionInit", true), base::reflection::ValueType<base::math::CVector4D>(), 0x4c, -1, -1);
    field11->attrs.Add<base::math::CVector4D>(base::reflection::attr::DefaultValue(), base::math::CVector4D{g_unk_71016477c4.x, g_unk_71016477c4.y, g_unk_71016477c4.z, g_unk_71016477c4.w});
    CVariable* field12 = AddReflectedField(cls, CStrId("oConstantColor0TransitionEnd", true), base::reflection::ValueType<base::math::CVector4D>(), 0x5c, -1, -1);
    field12->attrs.Add<base::math::CVector4D>(base::reflection::attr::DefaultValue(), base::math::CVector4D{g_unk_71016477c4.x, g_unk_71016477c4.y, g_unk_71016477c4.z, g_unk_71016477c4.w});
    CVariable* field13 = AddReflectedField(cls, CStrId("eConstant0TransitionMode", true),
                                          &reinterpret_cast<base::reflection::CType&>(base::reflection::TypeObject<CExplosionGfx::ETransitionOperationMode, UnkReflType>::object), 0x94, -1, -1);
    field13->attrs.Add<s32>(base::reflection::attr::DefaultValue(), &reinterpret_cast<base::reflection::CType&>(base::reflection::TypeObject<CExplosionGfx::ETransitionOperationMode, UnkReflType>::object), 0);
    CVariable* field14 = AddReflectedField(cls, CStrId("fConstantColor0TransitionTime", true), base::reflection::ValueType<f32>(), 0x8c, -1, -1);
    field14->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 0.0f);
    CVariable* field15 = AddReflectedField(cls, CStrId("oConstantColor1TransitionInit", true), base::reflection::ValueType<base::math::CVector4D>(), 0x6c, -1, -1);
    field15->attrs.Add<base::math::CVector4D>(base::reflection::attr::DefaultValue(), base::math::CVector4D{g_unk_71016477c4.x, g_unk_71016477c4.y, g_unk_71016477c4.z, g_unk_71016477c4.w});
    CVariable* field16 = AddReflectedField(cls, CStrId("oConstantColor1TransitionEnd", true), base::reflection::ValueType<base::math::CVector4D>(), 0x7c, -1, -1);
    field16->attrs.Add<base::math::CVector4D>(base::reflection::attr::DefaultValue(), base::math::CVector4D{g_unk_71016477c4.x, g_unk_71016477c4.y, g_unk_71016477c4.z, g_unk_71016477c4.w});
    CVariable* field17 = AddReflectedField(cls, CStrId("eConstant1TransitionMode", true),
                                          &reinterpret_cast<base::reflection::CType&>(base::reflection::TypeObject<CExplosionGfx::ETransitionOperationMode, UnkReflType>::object), 0x98, -1, -1);
    field17->attrs.Add<s32>(base::reflection::attr::DefaultValue(), &reinterpret_cast<base::reflection::CType&>(base::reflection::TypeObject<CExplosionGfx::ETransitionOperationMode, UnkReflType>::object), 0);
    CVariable* field18 = AddReflectedField(cls, CStrId("fConstantColor1TransitionTime", true), base::reflection::ValueType<f32>(), 0x90, -1, -1);
    field18->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 0.0f);
}
