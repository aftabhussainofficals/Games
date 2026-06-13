#include "../../include/db/ScoreDB.h"
#include <fstream>

string DB_FILE = "db/scores.json";

static string escapeJson(const string& s) {
    string result;
    result.reserve(s.size());
    for (char c : s) {
        if (c == '"')       result += "\\\"";
        else if (c == '\\') result += "\\\\";
        else if (c == '\n')  result += "\\n";
        else if (c == '\r')  result += "\\r";
        else if (c == '\t')  result += "\\t";
        else                 result += c;
    }
    return result;
}

static int safeStoi(const string& s) {
    try {
        return stoi(s);
    } catch (...) {
        return 0;
    }
}

string extractValue(string json, string key) {
    string search = "\"" + key + "\": ";
    size_t position = json.find(search);
    if (position == string::npos) return "";

    size_t start = position + search.size();
    size_t end = start;

    if (json[start] == '"') {
        start++;
        end = json.find('"', start);
        if (end == string::npos) return "";
        return json.substr(start, end - start);
    }

    while (end < json.size() && json[end] != ',' && json[end] != '}') {
        end++;
    }
    return json.substr(start, end - start);
}

vector<PlayerRecord> loadScores() {
    vector<PlayerRecord> records;
    ifstream file(DB_FILE);
    if (!file.is_open()) {
        return records;
    }

    string content = "";
    string line;
    while (getline(file, line)) {
        content += line;
    }
    file.close();

    size_t position = 0;
    while (true) {
        size_t start = content.find('{', position);
        size_t end = content.find('}', position);
        if (start == string::npos || end == string::npos) {
            break;
        }

        string block = content.substr(start, end - start + 1);
        string rName  = extractValue(block, "name");
        int    rGames = safeStoi(extractValue(block, "games"));
        int    rHS    = safeStoi(extractValue(block, "highScore"));
        int    rHL    = safeStoi(extractValue(block, "highLevel"));
        string rMode  = extractValue(block, "lastMode");
        if (rMode.empty()) rMode = "Normal";

        if (!rName.empty()) {
            records.push_back(PlayerRecord(rName, rGames, rHS, rHL, rMode));
        }
        position = end + 1;
    }
    return records;
}

void saveScores(vector<PlayerRecord>& records) {
    ofstream file(DB_FILE);
    file << "[\n";
    
    for (int i = 0; i < records.size(); i++) {
        file << "  { \"name\": \"" << escapeJson(records[i].getName()) << "\",";
        file << " \"games\": " << records[i].getGames() << ",";
        file << " \"highScore\": " << records[i].getHighScore() << ",";
        file << " \"highLevel\": " << records[i].getHighLevel() << ",";
        file << " \"lastMode\": \"" << escapeJson(records[i].getLastMode()) << "\" }";
        
        if (i < records.size() - 1) {
            file << ",";
        }
        file << "\n";
    }
    
    file << "]\n";
    file.close();
}

void updatePlayer(vector<PlayerRecord>& records, string name, int score, int level, string mode) {
    int foundIndex = -1;
    
    for (int i = 0; i < records.size(); i++) {
        if (records[i].getName() == name) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        records.push_back(PlayerRecord(name, 1, score, level, mode));
    } else {
        records[foundIndex].incrementGames();
        records[foundIndex].setLastMode(mode);
        records[foundIndex].updateHighScore(score);
        records[foundIndex].updateHighLevel(level);
    }
    
    saveScores(records);
}
