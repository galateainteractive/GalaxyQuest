#include "Game/LiveActor/ClippingJudge.hpp"
#include "Game/LiveActor/ClippingDirector.hpp"
#include "Game/Util.hpp"
#ifdef TARGET_PC
#include "Game/Util/SceneUtil.hpp"
#include "port/port.h"
#endif

#ifdef TARGET_PC
namespace {
    struct VrCullStats {
        u64 tests;
        u64 distanceTests;
        u64 clipped;
        u64 visible;
        u64 belowOnePercent;
        u64 belowHalfPercent;
        u64 belowQuarterPercent;
    };

    VrCullStats sVrCullStats = {};
    TVec3f sVrCullEye;
    f32 sVrCullTanY = 1.0f;
    bool sVrCullViewValid = false;
    s64 sVrCullReportAt = 0;
    char sVrCullStage[64] = {};
    s32 sVrCullScenario = -1;

    void noteVrCullTest(const TVec3f& position, f32 radius, bool clipped, bool distanceLimited) {
        if (!sVrCullViewValid) {
            return;
        }

        sVrCullStats.tests++;
        sVrCullStats.distanceTests += distanceLimited;
        if (clipped) {
            sVrCullStats.clipped++;
            return;
        }

        sVrCullStats.visible++;
        f32 dx = position.x - sVrCullEye.x;
        f32 dy = position.y - sVrCullEye.y;
        f32 dz = position.z - sVrCullEye.z;
        f32 distanceSquared = dx * dx + dy * dy + dz * dz;
        if (radius <= 0.0f || distanceSquared <= radius * radius || sVrCullTanY <= 0.0f) {
            return;
        }

        // A sphere's projected diameter as a fraction of the full vertical
        // view. Compare squared values to avoid a square root in every test.
        // These are diagnostic candidates only: no actor is hidden.
        f32 radiusSquared = radius * radius;
        f32 scaleSquared = distanceSquared * sVrCullTanY * sVrCullTanY;
        sVrCullStats.belowOnePercent += radiusSquared < scaleSquared * 0.0001f;
        sVrCullStats.belowHalfPercent += radiusSquared < scaleSquared * 0.000025f;
        sVrCullStats.belowQuarterPercent += radiusSquared < scaleSquared * 0.00000625f;
    }

    void updateVrCullDiagnostics() {
        s64 now = port_host_time_ns();
        const char* stage = MR::getCurrentStageName();
        if (!stage) {
            stage = "unknown";
        }
        s32 scenario = MR::getCurrentScenarioNo();
        bool sceneChanged = strcmp(stage, sVrCullStage) != 0 || scenario != sVrCullScenario;
        if (sceneChanged) {
            snprintf(sVrCullStage, sizeof(sVrCullStage), "%s", stage);
            sVrCullScenario = scenario;
            sVrCullStats = VrCullStats();
            sVrCullReportAt = now + 10000000000ll;
        } else if (now >= sVrCullReportAt) {
            if (sVrCullStats.tests) {
                port_log("perf: VR culling %s scenario %d: %llu tests (%llu distance-limited), %llu clipped, %llu visible; visible below 1%% %llu, "
                         "0.5%% %llu, 0.25%% %llu",
                         sVrCullStage, sVrCullScenario, (unsigned long long)sVrCullStats.tests,
                         (unsigned long long)sVrCullStats.distanceTests, (unsigned long long)sVrCullStats.clipped,
                         (unsigned long long)sVrCullStats.visible, (unsigned long long)sVrCullStats.belowOnePercent,
                         (unsigned long long)sVrCullStats.belowHalfPercent, (unsigned long long)sVrCullStats.belowQuarterPercent);
            }
            sVrCullStats = VrCullStats();
            sVrCullReportAt = now + 10000000000ll;
        }

        float view[12], tanX;
        sVrCullViewValid = port_vr_cull_view(view, &tanX, &sVrCullTanY) != 0;
        if (sVrCullViewValid) {
            sVrCullEye.set(view[3], view[7], view[11]);
        }
    }
}
#endif

void ClippingJudge_FORCE_MATCH_SDATA2() {
    0.0f;
}

ClippingJudge::ClippingJudge(const char* pName) : NameObj(pName), mFrustum() {
    for (s32 i = 0; i < 8; i++) {
        mClipDistances[i] = -1.0f;
    }

    mClipDistances[0] = 0.0f;
    mClipDistances[1] = 60000.0f;
    mClipDistances[2] = 50000.0f;
    mClipDistances[3] = 40000.0f;
    mClipDistances[4] = 30000.0f;
    mClipDistances[5] = 20000.0f;
    mClipDistances[6] = 10000.0f;
    mClipDistances[7] = 5000.0f;
}

void ClippingJudge::init(const JMapInfoIter& rIter) {
}

void ClippingJudge::movement() {
#ifdef TARGET_PC
    updateVrCullDiagnostics();
#endif
    calcViewingVolume(&mFrustum, MR::getFarZ());

    for (u32 i = 1; i < 8; i++) {
        calcViewingVolume(&mClipFrustums[i], mClipDistances[i]);
    }
}

bool ClippingJudge::isJudgedToClipFrustum(const TVec3f& rVec, f32 a2) const {
    bool clipped = !mFrustum.mayIntersectBall3(rVec, a2);
#ifdef TARGET_PC
    noteVrCullTest(rVec, a2, clipped, false);
#endif
    return clipped;
}

bool ClippingJudge::isJudgedToClipFrustum(const TVec3f& rVec, f32 a2, s32 index) const {
    bool clipped = (!index) ? !mFrustum.mayIntersectBall3(rVec, a2) : !mClipFrustums[index].mayIntersectBall3(rVec, a2);
#ifdef TARGET_PC
    noteVrCullTest(rVec, a2, clipped, index != 0);
#endif
    return clipped;
}

void ClippingJudge::calcViewingVolume(THex3f* pVolume, f32 farClip) {
    f32 nearClip = 500.0f;
    if (MR::isSubjectiveCameraOnForObjClipping()) {
        nearClip = 100.0f;
    }

    f32 aspect = MR::getAspect();
    f32 fovy = MR::getFovy();
    TPos3f cameraMtx;
    cameraMtx.setPositionFromLookAt(MR::getCameraViewMtx());
    f32 height = nearClip * static_cast< f32 >(tan(fovy * (JGeometry::TUtil< f32 >::PI() / 360.0f)));
    f32 width = aspect * height;
#ifdef TARGET_PC
    {
        // In VR, cull against what the headset actually sees.
        float vrMtx[12], tanX, tanY;
        if (port_vr_cull_view(vrMtx, &tanX, &tanY)) {
            nearClip = 20.0f;
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 4; c++) {
                    cameraMtx.mMtx[r][c] = vrMtx[r * 4 + c];
                }
            }
            width = nearClip * tanX;
            height = nearClip * tanY;
        }
    }
#endif

    TVec3f front;
    cameraMtx.getZDir(front);
    TVec3f position;
    TVec3f bottomRight(width, -height, nearClip);
    TVec3f topRight(width, height, nearClip);
    TVec3f topLeft(-width, height, nearClip);
    TVec3f bottomLeft(-width, -height, nearClip);
    cameraMtx.getTrans(position);
    cameraMtx.mult(topRight, topRight);
    cameraMtx.mult(topLeft, topLeft);
    cameraMtx.mult(bottomLeft, bottomLeft);
    cameraMtx.mult(bottomRight, bottomRight);

    pVolume->mPlanes[3].set(position, topLeft, topRight);
    pVolume->mPlanes[1].set(position, topRight, bottomRight);
    pVolume->mPlanes[2].set(position, bottomRight, bottomLeft);
    pVolume->mPlanes[0].set(position, bottomLeft, topLeft);

    TVec3f back;
    back.negate(front);
    TVec3f planePosition;
    planePosition.scaleAdd(farClip, front, position);
    pVolume->mPlanes[5].set(back, planePosition);
    planePosition.scaleAdd(nearClip, front, position);
    pVolume->mPlanes[4].set(front, planePosition);
}

namespace MR {
    ClippingJudge* getClippingJudge() {
        return getClippingDirector()->mJudge;
    }
}  // namespace MR

ClippingJudge::~ClippingJudge() {
}
