#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>

#include <string_view>

using namespace geode::prelude;

// Stat "21" = keys, "14" = mana orbs, "13" = diamonds.
// Whenever the game reads one of them and it's below the configured amount,
// it gets topped up, so spending never runs you out.
struct $modify(CurrencyStats, GameStatsManager) {
	int getStat(char const* key) {
		int value = GameStatsManager::getStat(key);

		std::string_view k = key ? key : "";
		auto mod = Mod::get();
		bool match =
			(k == "21" && mod->getSettingValue<bool>("infinite-keys")) ||
			(k == "14" && mod->getSettingValue<bool>("infinite-orbs")) ||
			(k == "13" && mod->getSettingValue<bool>("infinite-diamonds"));

		if (match) {
			int amount = static_cast<int>(mod->getSettingValue<int64_t>("currency-amount"));
			if (value < amount) {
				this->setStat(key, amount);
				return amount;
			}
		}
		return value;
	}
};
