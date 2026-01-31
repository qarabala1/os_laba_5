#include "logger_db.hpp"
#include "sqlite3.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <iostream>

LoggerDB::LoggerDB(const std::string& db_file) : db_file_(db_file) {
    initTables();
}

LoggerDB::~LoggerDB() {}

void LoggerDB::initTables() {
    sqlite3* db;
    if (sqlite3_open(db_file_.c_str(), &db) != SQLITE_OK) {
        std::cerr << "Failed to open DB\n"; return;
    }

    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS measurements(
            ts TEXT PRIMARY KEY,
            value REAL
        );
        CREATE TABLE IF NOT EXISTS hourly(
            ts TEXT PRIMARY KEY,
            avg REAL
        );
        CREATE TABLE IF NOT EXISTS daily(
            ts TEXT PRIMARY KEY,
            avg REAL
        );
    )";
    char* err = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK) {
        std::cerr << "SQLite error: " << (err ? err : "") << "\n";
        if (err) sqlite3_free(err);
    }
    sqlite3_close(db);
}

std::string LoggerDB::formatTimestamp(const std::chrono::system_clock::time_point& tp) const {
    std::time_t t = std::chrono::system_clock::to_time_t(tp);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

std::string LoggerDB::formatDate(const std::chrono::system_clock::time_point& tp) const {
    std::time_t t = std::chrono::system_clock::to_time_t(tp);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d");
    return ss.str();
}

void LoggerDB::appendMeasurement(double value) {
    sqlite3* db; sqlite3_open(db_file_.c_str(), &db);
    std::string ts = formatTimestamp(std::chrono::system_clock::now());
    std::string sql = "INSERT INTO measurements(ts,value) VALUES('" + ts + "'," + std::to_string(value) + ");";
    char* err=nullptr;
    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err);
    if(err){ std::cerr << err << "\n"; sqlite3_free(err);}
    sqlite3_close(db);
}

void LoggerDB::appendHourly(double avg) {
    sqlite3* db; sqlite3_open(db_file_.c_str(), &db);
    std::string ts = formatTimestamp(std::chrono::system_clock::now());
    std::string sql = "INSERT INTO hourly(ts,avg) VALUES('" + ts + "'," + std::to_string(avg) + ");";
    char* err=nullptr;
    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err);
    if(err){ std::cerr << err << "\n"; sqlite3_free(err);}
    sqlite3_close(db);
}

void LoggerDB::appendDaily(double avg) {
    sqlite3* db; sqlite3_open(db_file_.c_str(), &db);
    std::string ts = formatTimestamp(std::chrono::system_clock::now());
    std::string sql = "INSERT INTO daily(ts,avg) VALUES('" + ts + "'," + std::to_string(avg) + ");";
    char* err=nullptr;
    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err);
    if(err){ std::cerr << err << "\n"; sqlite3_free(err);}
    sqlite3_close(db);
}

std::vector<std::tuple<std::string,double>> LoggerDB::getMeasurementsLast24h() {
    std::vector<std::tuple<std::string,double>> result;
    sqlite3* db; sqlite3_open(db_file_.c_str(), &db);
    std::string sql = R"(
        SELECT ts,value FROM measurements
        WHERE ts >= datetime('now','-24 hours')
        ORDER BY ts ASC;
    )";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* ts = (const char*)sqlite3_column_text(stmt,0);
            double val = sqlite3_column_double(stmt,1);
            result.emplace_back(ts,val);
        }
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return result;
}

std::vector<std::tuple<std::string,double>> LoggerDB::getHourlyLastMonth() {
    std::vector<std::tuple<std::string,double>> result;
    sqlite3* db; sqlite3_open(db_file_.c_str(), &db);
    std::string sql = R"(
        SELECT ts,avg FROM hourly
        WHERE ts >= datetime('now','-30 days')
        ORDER BY ts ASC;
    )";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* ts = (const char*)sqlite3_column_text(stmt,0);
            double val = sqlite3_column_double(stmt,1);
            result.emplace_back(ts,val);
        }
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return result;
}

std::vector<std::tuple<std::string,double>> LoggerDB::getDailyCurrentYear() {
    std::vector<std::tuple<std::string,double>> result;
    sqlite3* db; sqlite3_open(db_file_.c_str(), &db);
    std::string sql = R"(
        SELECT ts,avg FROM daily
        WHERE strftime('%Y',ts) = strftime('%Y','now')
        ORDER BY ts ASC;
    )";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* ts = (const char*)sqlite3_column_text(stmt,0);
            double val = sqlite3_column_double(stmt,1);
            result.emplace_back(ts,val);
        }
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return result;
}
