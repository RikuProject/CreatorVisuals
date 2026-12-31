#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <fmt/format.h>

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {
    void zoomIn(CCObject* sender) {
        if (!Mod::get()->getSettingValue<bool>("unlimited-zoom")) {
            EditorUI::zoomIn(sender);
            return;
        }
        auto batchNode = m_editorLayer->m_objectLayer;
        float newScale = batchNode->getScale() * 1.25f;
        if (newScale > 10.0f) newScale = 10.0f;
        this->updateZoom(newScale);
    }

    void zoomOut(CCObject* sender) {
        if (!Mod::get()->getSettingValue<bool>("unlimited-zoom")) {
            EditorUI::zoomOut(sender);
            return;
        }
        auto batchNode = m_editorLayer->m_objectLayer;
        float newScale = batchNode->getScale() / 1.25f;
        if (newScale < 0.05f) newScale = 0.05f;
        this->updateZoom(newScale);
    }
};

class $modify(MyLevelEditorLayer, LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) return false;

        if (Mod::get()->getSettingValue<bool>("no-object-limit")) {
            GameManager::sharedState()->setGameVariable("0049", true);
        }
        return true;
    }
};

class $modify(MyPlayLayer, PlayLayer) {
    void updateProgressbar() {
        PlayLayer::updateProgressbar();

        if (Mod::get()->getSettingValue<bool>("accurate-percentage") && m_percentageLabel) {
            float percent = this->getCurrentPercent();
            m_percentageLabel->setString(fmt::format("{:.2f}%", percent).c_str());
        }
    }

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        if (Mod::get()->getSettingValue<bool>("hide-playtest-ui") && m_isTestMode) {
            if (m_uiLayer) {
                m_uiLayer->setVisible(false);
            }
        }
        return true;
    }
};
