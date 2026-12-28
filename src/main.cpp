#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

static void applyDefaults(GJGameLevel* level) {
	if (!level) return;
	auto mod = Mod::get();

	// m_lowDetailMode = the level offers LDM, m_lowDetailModeToggled = the checkbox
	if (level->m_lowDetailMode && mod->getSettingValue<bool>("low-detail")) {
		level->m_lowDetailModeToggled = true;
	}
	if (mod->getSettingValue<bool>("disable-shake")) {
		level->m_disableShakeToggled = true;
	}
}

// Daily/weekly copies are saved separately, so they get their own key.
static std::string seenKey(GJGameLevel* level) {
	return fmt::format("seen-{}-{}", level->m_levelID.value(), level->m_dailyID.value());
}

class $modify(LevelInfoLayer) {
	bool init(GJGameLevel* level, bool challenge) {
		if (level) {
			if (std::string(level->m_levelString).empty()) {
				// Not downloaded yet: levelDownloadFinished finishes the job.
				applyDefaults(level);
			}
			else if (!Mod::get()->getSavedValue<bool>(seenKey(level), false)) {
				// Only once per level, so unticking a box by hand sticks.
				applyDefaults(level);
				Mod::get()->setSavedValue(seenKey(level), true);
			}
		}
		return LevelInfoLayer::init(level, challenge);
	}

	void levelDownloadFinished(GJGameLevel* level) {
		applyDefaults(level);
		LevelInfoLayer::levelDownloadFinished(level);
		applyDefaults(m_level);
		if (m_level) Mod::get()->setSavedValue(seenKey(m_level), true);
	}
};
