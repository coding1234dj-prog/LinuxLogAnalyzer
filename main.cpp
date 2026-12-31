#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include<filesystem>

using namespace std;
namespace fs = filesystem;

struct LogEntry {
    string timestamp;
    string service;
    string level;
    string message;
};


bool analyzeLog(const fs::path& targetFile)
{
    bool hasError = false;
    if (!fs::exists(targetFile)) {
        std::cerr << "在指定目錄下找不到檔案: " << targetFile << std::endl;
        hasError = true;
		return false;
    }

    ifstream file(targetFile);

    if (!file.is_open()) {
        cerr << "無法開啟檔案: " << targetFile << endl;
        return false;
    }

    // 原本的日誌解析
    // 原本的統計
    // 原本的輸出

    return true;
}


int main(int argc, char* argv[])
{
    if (argc < 2) {
		cout << "檔案名稱未指定" << endl;
        return 1; 
    }

    fs::path dirPath = R"(G:\C++\for_work\LinuxLogAnalyzer\log)";

    // 1. 開啟 sample.log
	for (int i = 1; i < argc; ++i) {
        string logFileName = argv[i];
        fs::path targetFile = dirPath / logFileName;

		if (!analyzeLog(targetFile)) {
			continue;
        }

        ifstream file(targetFile);
        string line;
        vector<LogEntry> logs;
        vector<string> invalidEntries;
        map<string, int> levelCount;
        map<string, int> errorCount;

        // 4. 宣告計算行數的變數
        int totalLines = 0;
        int emptyLines = 0;

        // 5. 使用 while 迴圈逐行讀取
        // 並輸出每一行資料、累計行數
        while (getline(file, line)) {
            string timestamp, service, level, message;
            istringstream iss(line);
            totalLines++;
            if (line.find_first_not_of(" \t\r\n") == string::npos) {
                emptyLines++;
                continue;
            }
            if (!(iss >> timestamp >> service >> level)) {
                invalidEntries.push_back(line); // 將整行文字存入 message 欄位 
                continue;
            }
            if (!getline(iss >> ws, message)) {
                invalidEntries.push_back(line); // 將整行文字存入 message 欄位
                continue;
            }

            if (level == "ERROR") {
                errorCount.operator[](service)++; // 將對應的 Value 加 1
            }
            levelCount.operator[](level)++; // 將對應的 Value 加 1
            // regular expression to validate timestamp format
            logs.push_back({ timestamp, service, level, message });

        }

        cout << "\n================================" << endl;
        cout << "分析檔案: " << argv[i] << endl;
        cout << "========== Valid Logs ==========" << endl;
        for (const auto& log : logs) {
            cout << "時間: " << log.timestamp << ", 服務: " << log.service << ", 等級: " << log.level << ", 訊息: " << log.message << endl;
        }

        cout << "========== Invalid Logs ==========" << endl;
        for (const auto& log : invalidEntries) {
            cout << "Invalid log: " << log << endl;
        }

        // 6. 輸出總行數

        cout << "========== Summary ==========" << endl;
        cout << "總行數: " << totalLines << endl;
        cout << "有效日誌: " << logs.size() << endl;
        cout << "無效日誌: " << invalidEntries.size() << endl;
        cout << "空行數: " << emptyLines << endl;

        cout << "========== Level Statistics ==========" << endl;
        cout << "ERROR 數量: " << levelCount["ERROR"] << endl;
        cout << "WARNING 數量: " << levelCount["WARNING"] << endl;
        cout << "INFO 數量: " << levelCount["INFO"] << endl;

        cout << "========== Service ERROR Statistics ==========" << endl;
        for (const auto& service : errorCount) {
            cout << service.first << ": " << service.second << endl;
        }
        cout << "================================" << endl;
	}
}