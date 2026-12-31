#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>

using namespace geode::prelude;

class $modify(PercentBestLayer, PlayLayer) {
    void updateProgressbar() {
        PlayLayer::updateProgressbar();

        if (!m_percentageLabel || !m_level || m_level->isPlatformer()) return;

        int current = this->getCurrentPercentInt();
        int best = m_level->m_normalPercent.value();

        // 일반 모드에서 기록을 넘는 중이면 최고 기록도 같이 올라감
        if (!m_isPracticeMode && !m_isTestMode) {
            best = std::max(best, current);
        }

        auto text = fmt::format("{}%/{}%", current, best);
        m_percentageLabel->setString(text.c_str());
    }
};
