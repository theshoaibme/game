/**
 * @file Localization.h
 * @brief Defines the LocalizationManager for multi-language support.
 */

#pragma once

#include <string>
#include <unordered_map>
#include <vector>

/**
 * @class LocalizationManager
 * @brief Singleton class that handles string translations and language settings.
 */
class LocalizationManager {
public:
    /** @enum Language
     * @brief Supported languages in the game.
     */
    enum class Language {
        English,
        Spanish,
        Count
    };

    /** @return Reference to the singleton instance. */
    static LocalizationManager& getInstance() {
        static LocalizationManager instance;
        return instance;
    }

    /** @brief Sets the current language for all translations. */
    void setLanguage(Language lang) {
        currentLang_ = lang;
    }

    /**
     * @brief Retrieves a translated string for a given key.
     * @param key The unique key for the string.
     * @return The translated string, or the key itself if not found.
     */
    std::string get(const std::string& key) {
        auto it = strings_[currentLang_].find(key);
        if (it != strings_[currentLang_].end()) {
            return it->second;
        }
        return key; 
    }

    /** @brief Initializes the translation maps with default strings. */
    void init() {
        // English
        strings_[Language::English]["title"] = "PIXEL PEAK DESCENT";
        strings_[Language::English]["score"] = "SCORE";
        strings_[Language::English]["gameover"] = "GAME OVER";
        strings_[Language::English]["lives"] = "LIVES";
        strings_[Language::English]["bangladesh"] = "Bangladesh Arena";
    }

private:
    /** @brief Private constructor for singleton pattern. */
    LocalizationManager() = default;
    
    Language currentLang_ = Language::English; /**< Currently active language. */
    /** @brief Nested map of languages to key-value string pairs. */
    std::unordered_map<Language, std::unordered_map<std::string, std::string>> strings_;
};
