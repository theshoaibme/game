#pragma once

#include <string>
#include <unordered_map>
#include <vector>

class LocalizationManager {
public:
    enum class Language {
        English,
        Bengali,
        Spanish,
        Count
    };

    static LocalizationManager& getInstance() {
        static LocalizationManager instance;
        return instance;
    }

    void setLanguage(Language lang) {
        currentLang_ = lang;
    }

    std::string get(const std::string& key) {
        auto it = strings_[currentLang_].find(key);
        if (it != strings_[currentLang_].end()) {
            return it->second;
        }
        return key; // Fallback to key if not found
    }

    void init() {
        // English Only
        strings_[Language::English]["title"] = "PIXEL PEAK DESCENT";
        strings_[Language::English]["score"] = "SCORE";
        strings_[Language::English]["gameover"] = "GAME OVER";
        strings_[Language::English]["lives"] = "LIVES";
    }

private:
    LocalizationManager() = default;
    Language currentLang_ = Language::English;
    std::unordered_map<Language, std::unordered_map<std::string, std::string>> strings_;
};
