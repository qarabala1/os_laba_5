#pragma once
#include <string>
#include <chrono>
#include <vector>
#include <tuple>

struct Measurement {
    std::chrono::system_clock::time_point timestamp;
    double value;
};

class LoggerDB {
public:
    LoggerDB(const std::string& db_file = "lab5.db");
    ~LoggerDB();

    void appendMeasurement(double value);
    void appendHourly(double avg);
    void appendDaily(double avg);

    std::vector<std::tuple<std::string,double>> getMeasurementsLast24h();
    std::vector<std::tuple<std::string,double>> getHourlyLastMonth();
    std::vector<std::tuple<std::string,double>> getDailyCurrentYear();

    void cleanup();

private:
    std::string db_file_;
    void exec(const std::string& sql);
    void initTables();
    std::string formatTimestamp(const std::chrono::system_clock::time_point& tp) const;
    std::string formatDate(const std::chrono::system_clock::time_point& tp) const;
};
