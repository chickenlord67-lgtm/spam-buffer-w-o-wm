#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
using namespace geode::prelude;

class $modify(HideSpamLabel, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        this->scheduleOnce(schedule_selector(HideSpamLabel::hideLabel), 0.5f);
        return true;
    }

    void hideLabel(float) {
        // Walk all children recursively and hide the spam label
        hideInNode(this);
    }

    void hideInNode(CCNode* node) {
        for (auto child : CCArrayExt<CCNode*>(node->getChildren())) {
            if (auto label = typeinfo_cast<CCLabelBMFont*>(child)) {
                std::string text = label->getString();
                if (text.find("Spam Buffer") != std::string::npos) {
                    label->setVisible(false);
                }
            }
            // Recurse into children
            if (child->getChildrenCount() > 0) {
                hideInNode(child);
            }
        }
    }
};
