#include "Game/GameAudio/AudCameraWatcher.hpp"
#include "Game/AudioLib/AudEffector.hpp"
#include "Game/AudioLib/AudSystem.hpp"
#include "Game/AudioLib/AudWrap.hpp"
#include "Game/Scene/SceneFunction.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "port/compat.h"

extern "C" int port_vr_audio_listener(float* viewMtx, float* minVolume);

AudCameraWatcher::AudCameraWatcher() : NameObj("AudCameraWatcher"), _C(0) {
}

void AudCameraWatcher::playAtmosphereSE() {
    if (MR::isCameraInWater()) {
        MR::startAtmosphereLevelSE("SE_AT_LV_UNDER_WATER");
        AudWrap::getSystem()->mAudEffector->setCutoff(3);
        MR::setStageBGMStateBit(2);
        return;
    }
    AudWrap::getSystem()->mAudEffector->setCutoff(127);
}

void AudCameraWatcher::init(const JMapInfoIter& rIter) {
    MR::connectToScene(this, MR::MovementType_AudCameraWatcher, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_None);
}

void AudCameraWatcher::movement() {
    TPos3f headsetView;
    f32 minVolume = 0.0f;
    bool headsetListener = port_vr_audio_listener(&headsetView[0][0], &minVolume) != 0;
    if (headsetListener) {
        MR::setMicMtx(headsetView, 0);
    } else {
        MR::setMicMtx(const_cast< TPos3f& >(MR::getCameraViewMtx()), 0);
    }

    // Galaxy already positions Mario, enemies and world effects in 3-D.
    // Keep that mixer, but let the VR layer choose a small audible floor so
    // moving the miniature away does not make every positional sound vanish.
    AudSystem* system = AudWrap::getSystem();
    if (fabsf(system->mAudience.mSetting.mMinVolume - minVolume) > 0.0001f) {
        system->mAudience.mSetting.mMinVolume = minVolume;
        system->mAudience.updateSetting();
    }

    // They could've just done something like setFarCamera(MR::getFovy() < 20.0f), but oh well.
    if (!headsetListener && MR::getFovy() < 20.0f) {
        system->setFarCamera(true);
    } else {
        system->setFarCamera(false);
    }

    playAtmosphereSE();
}
