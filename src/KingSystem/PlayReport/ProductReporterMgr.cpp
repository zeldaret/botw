#include "KingSystem/PlayReport/ProductReporterMgr.h"
#include "KingSystem/PlayReport/ProductReporter.h"

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(ProductReporterMgr)

ProductReporterMgr::~ProductReporterMgr() {
    if (mReporter)
        delete mReporter;
}

void ProductReporterMgr::calc() {
    if (!_30 && mReporter)
        mReporter->updateTimers();
}

void ProductReporterMgr::reportDebug(const sead::SafeString& message,
                                     const sead::SafeString& data) {
    // Stubbed in release builds
}

bool ProductReporterMgr::auto0() const {
    return true;
}

PlayerTrackReporter* ProductReporterMgr::getPlayerTrackReporter() const {
    if (!mReporter)
        return nullptr;
    return mReporter->getPlayerTrackReporter();
}

void ProductReporterMgr::setPlayerTrackReporter28() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->_28 = true;
}

void ProductReporterMgr::setPlayerTrackReporter29() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->_29 = true;
}

void ProductReporterMgr::setPlayerTrackReporter30() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->_30 = true;
}

}  // namespace ksys
