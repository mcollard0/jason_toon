#include "ToonConverter.hpp"
#include <sstream>
#include <vector>
#include <algorithm>

std::string ToonConverter::getIndentString(int indent) {
    return std::string(indent * 2, ' ');
}

std::string ToonConverter::escapeString(const std::string& s) {
    bool needs_quotes = false;
    for (char c : s) {
        if (c == ' ' || c == ',' || c == ':' || c == '\n' || c == '\r' || c == '\t' || c == '"' || c == '\\' || c == '[' || c == '{') {
            needs_quotes = true;
            break;
        }
    }
    if (s.empty()) return "\"\"";
    
    if (!needs_quotes) return s;

    std::ostringstream oss;
    oss << '"';
    for (char c : s) {
        if (c == '\\') oss << "\\\\";
        else if (c == '"') oss << "\\\"";
        else if (c == '\n') oss << "\\n";
        else if (c == '\r') oss << "\\r";
        else if (c == '\t') oss << "\\t";
        else oss << c;
    }
    oss << '"';
    return oss.str();
}

bool ToonConverter::isUniformObjectArray(const nlohmann::json& j, std::vector<std::string>& keys) {
    if (!j.is_array() || j.empty()) return false;
    
    if (!j[0].is_object()) return false;
    
    for (auto it = j[0].begin(); it != j[0].end(); ++it) {
        keys.push_back(it.key());
    }
    
    for (size_t i = 1; i < j.size(); ++i) {
        if (!j[i].is_object()) return false;
        if (j[i].size() != keys.size()) return false;
        
        size_t key_idx = 0;
        for (auto it = j[i].begin(); it != j[i].end(); ++it) {
            if (it.key() != keys[key_idx++]) return false;
        }
    }
    return true;
}

void ToonConverter::encodeNode(const nlohmann::json& j, const std::string& key, int indent, std::ostringstream& oss) {
    std::string ind = getIndentString(indent);
    
    if (j.is_object()) {
        if (!key.empty()) {
            oss << ind << key << ":\n";
        }
        int next_indent = key.empty() ? indent : indent + 1;
        
        for (auto it = j.begin(); it != j.end(); ++it) {
            encodeNode(it.value(), it.key(), next_indent, oss);
        }
    } 
    else if (j.is_array()) {
        std::vector<std::string> keys;
        if (isUniformObjectArray(j, keys)) {
            oss << ind << key << "[" << j.size() << "]{";
            for (size_t i = 0; i < keys.size(); ++i) {
                oss << keys[i] << (i + 1 < keys.size() ? "," : "");
            }
            oss << "}:\n";
            
            for (const auto& item : j) {
                oss << getIndentString(indent + 1);
                for (size_t i = 0; i < keys.size(); ++i) {
                    const auto& val = item[keys[i]];
                    if (val.is_string()) {
                        oss << escapeString(val.get<std::string>());
                    } else if (val.is_null()) {
                        oss << "null";
                    } else {
                        oss << val.dump();
                    }
                    if (i + 1 < keys.size()) oss << ",";
                }
                oss << "\n";
            }
        } else {
            oss << ind << key << "[" << j.size() << "]:\n";
            oss << getIndentString(indent + 1);
            bool first = true;
            for (const auto& item : j) {
                if (!first) oss << ",";
                if (item.is_string()) {
                    oss << escapeString(item.get<std::string>());
                } else if (item.is_null()) {
                    oss << "null";
                } else {
                    oss << item.dump();
                }
                first = false;
            }
            oss << "\n";
        }
    } 
    else {
        // Primitive
        oss << ind << key << ": ";
        if (j.is_string()) {
            oss << escapeString(j.get<std::string>());
        } else if (j.is_null()) {
            oss << "null";
        } else {
            oss << j.dump();
        }
        oss << "\n";
    }
}

std::string ToonConverter::encode(const nlohmann::json& j) {
    std::ostringstream oss;
    encodeNode(j, "", 0, oss);
    return oss.str();
}

std::string ToonConverter::buildSpeechBubble(const std::string& text) {
    std::vector<std::string> lines;
    std::istringstream iss(text);
    std::string line;
    size_t max_len = 0;
    while (std::getline(iss, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(line);
        if (line.length() > max_len) {
            max_len = line.length();
        }
    }

    std::ostringstream oss;
    oss << " " << std::string(max_len + 2, '_') << "\n";
    
    if (lines.size() == 1) {
        oss << "< " << lines[0] << std::string(max_len - lines[0].length(), ' ') << " >\n";
    } else {
        for (size_t i = 0; i < lines.size(); ++i) {
            if (i == 0) {
                oss << "/ " << lines[i] << std::string(max_len - lines[i].length(), ' ') << " \\\n";
            } else if (i == lines.size() - 1) {
                oss << "\\ " << lines[i] << std::string(max_len - lines[i].length(), ' ') << " /\n";
            } else {
                oss << "| " << lines[i] << std::string(max_len - lines[i].length(), ' ') << " |\n";
            }
        }
    }
    
    oss << " " << std::string(max_len + 2, '-') << "\n";
    oss << "        \\   ^__^\n";
    oss << "         \\  (oo)\\_______\n";
    oss << "            (__)\\       )\\/\\\n";
    oss << "                ||----w |\n";
    oss << "                ||     ||\n";

    return oss.str();
}
