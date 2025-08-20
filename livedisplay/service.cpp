/*
 * SPDX-FileCopyrightText: 2019-2025 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "vendor.lineage.livedisplay-service.xiaomi_sm6150"

#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <binder/ProcessState.h>
#include <livedisplay/sdm/PictureAdjustment.h>


#include "AntiFlicker.h"
#include "SunlightEnhancement.h"

using ::aidl::vendor::lineage::livedisplay::AntiFlicker;
using ::aidl::vendor::lineage::livedisplay::SunlightEnhancement;
using ::aidl::vendor::lineage::livedisplay::sdm::PictureAdjustment;
using ::aidl::vendor::lineage::livedisplay::sdm::SDMController;

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(1);

    std::shared_ptr<SDMController> sdmController = std::make_shared<SDMController>();
    std::shared_ptr<PictureAdjustment> pictureAdjustment = ndk::SharedRefBase::make<PictureAdjustment>(sdmController);
    std::shared_ptr<SunlightEnhancement> sunlightEnhancement = ndk::SharedRefBase::make<SunlightEnhancement>();
#ifdef SUPPORT_ANTI_FLICKER
    std::shared_ptr<AntiFlicker> antiFlicker = ndk::SharedRefBase::make<AntiFlicker>();
#endif

    const std::string sunlightServiceName = std::string(SunlightEnhancement::descriptor) + "/default";
    binder_status_t status = AServiceManager_addService(sunlightEnhancement->asBinder().get(), sunlightServiceName.c_str());
    if (status != STATUS_OK) {
        LOG(ERROR) << "Cannot register SunlightEnhancement AIDL service.";
        return 1;
    }

    // Register PictureAdjustment
    const std::string paServiceName = std::string(PictureAdjustment::descriptor) + "/default";
    status = AServiceManager_addService(pictureAdjustment->asBinder().get(), paServiceName.c_str());
    if (status != STATUS_OK) {
        LOG(ERROR) << "Cannot register PictureAdjustment AIDL service.";
        return 1;
    }

#ifdef SUPPORT_ANTI_FLICKER
    const std::string antiFlickerServiceName = std::string(AntiFlicker::descriptor) + "/default";
    status = AServiceManager_addService(antiFlicker->asBinder().get(), antiFlickerServiceName.c_str());
    if (status != STATUS_OK) {
        LOG(ERROR) << "Cannot register AntiFlicker AIDL service.";
        return 1;
    }
#endif
    LOG(INFO) << "LiveDisplay AIDL service is ready.";
    ABinderProcess_joinThreadPool();
    LOG(ERROR) << "LiveDisplay AIDL service failed to join thread pool.";
    return 1;
}
