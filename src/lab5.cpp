#include "logger_db.hpp"
#include "httplib.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <sstream>
#include <fstream>
#include <csignal>

static bool g_running = true;
void stop_signal(int){ g_running = false; }

int main() {
    LoggerDB logger;

    int hour_seconds = 3600; 
    int day_seconds = 86400;
    // тестовые интервалы 
    // int hour_seconds = 10;   // 10 секунд = час
    // int day_seconds  = 60;   // 30 секунд = день

    double hour_sum = 0; size_t hour_count = 0;
    double day_sum  = 0; size_t day_count  = 0;

    auto last_hour = std::chrono::steady_clock::now();
    auto last_day  = std::chrono::steady_clock::now();

    std::signal(SIGINT, stop_signal);
    std::signal(SIGTERM, stop_signal);

    httplib::Server svr;


    svr.Get("/current", [&](const httplib::Request&, httplib::Response& res){
        auto data = logger.getMeasurementsLast24h();
        if(data.empty())
            res.set_content("No data", "text/plain");
        else
            res.set_content(std::to_string(std::get<1>(data.back())), "text/plain");
    });

    svr.Get(R"(/stats/(\w+))", [&](const httplib::Request& req, httplib::Response& res){
        std::string period = req.matches[1];
        std::vector<std::tuple<std::string,double>> result;

        if(period == "hour")      result = logger.getHourlyLastMonth();
        else if(period == "day")  result = logger.getDailyCurrentYear();
        else {
            res.status = 400;
            res.set_content("Bad period", "text/plain");
            return;
        }

        std::ostringstream ss;
        ss << "[\n";
        bool first = true;
        for(auto &r : result){
            if(!first) ss << ",\n";
            first = false;
            ss << "  {\"ts\":\"" << std::get<0>(r)
               << "\",\"val\":" << std::get<1>(r) << "}";
        }
        ss << "\n]";
        res.set_content(ss.str(), "application/json");
    });

    svr.Get("/log", [&](const httplib::Request&, httplib::Response& res){
        auto data = logger.getMeasurementsLast24h();
        std::ostringstream ss;
        ss << "[\n";
        bool first = true;
        for(auto &r : data){
            if(!first) ss << ",\n";
            first = false;
            ss << "  {\"ts\":\"" << std::get<0>(r)
               << "\",\"val\":" << std::get<1>(r) << "}";
        }
        ss << "\n]";
        res.set_content(ss.str(), "application/json");
    });

    svr.Get("/", [&](const httplib::Request&, httplib::Response& res){
        std::ifstream file("../web/index.html");
        if(!file.is_open()){
            res.status = 500;
            res.set_content("Could not open index.html", "text/plain");
            return;
        }
        std::stringstream ss;
        ss << file.rdbuf();
        res.set_content(ss.str(), "text/html");
    });

    std::thread server_thread([&]{
        svr.listen("0.0.0.0", 8080);
    });

    std::cout << "Lab5 server running on http://localhost:8080\n";

    while(g_running){
        double temp = 20.0 + (rand() % 1000) / 100.0 * 0.5;
        logger.appendMeasurement(temp);

        hour_sum += temp; hour_count++;
        day_sum  += temp; day_count++;

        auto now = std::chrono::steady_clock::now();

        if(std::chrono::duration_cast<std::chrono::seconds>(now - last_hour).count() >= hour_seconds){
            if(hour_count > 0)
                logger.appendHourly(hour_sum / hour_count);
            hour_sum = 0;
            hour_count = 0;
            last_hour = now;
        }

        if(std::chrono::duration_cast<std::chrono::seconds>(now - last_day).count() >= day_seconds){
            if(day_count > 0)
                logger.appendDaily(day_sum / day_count);
            day_sum = 0;
            day_count = 0;
            last_day = now;
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    svr.stop();
    server_thread.join();
    return 0;
}
