#pragma once

#include <string>
#include <vector>
#include <nlohmann/json.hpp>

class ToonConverter {
public:
    // Encode parsed JSON to TOON string format
    static std::string encode(const nlohmann::json& j);
    
    // Helper to draw the speech bubble around text (optional feature)
    static std::string buildSpeechBubble(const std::string& text);

private:
    static void encodeNode(const nlohmann::json& j, const std::string& key, int indent, std::ostringstream& oss);
    static bool isUniformObjectArray(const nlohmann::json& j, std::vector<std::string>& keys);
    static std::string escapeString(const std::string& s);
    static std::string getIndentString(int indent);
};
