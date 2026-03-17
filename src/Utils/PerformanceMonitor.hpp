#pragma once

#include <string>
#include <map>
#include <chrono>
#include <vector>

class PerformanceMonitor {
private:
    struct MetricData {
        double min;
        double max;
        double sum;
        double average;
        int count;
        std::vector<double> samples;

        MetricData() : min(1e9), max(-1e9), sum(0.0), average(0.0), count(0) {}
    };

    std::map<std::string, MetricData> metrics;
    std::map<std::string, std::chrono::steady_clock::time_point> timers;

    int maxSamples;
    bool enabled;

public:
    PerformanceMonitor(int maxSamp = 1000);

    void startTimer(const std::string& name);
    double stopTimer(const std::string& name);

    void recordMetric(const std::string& name, double value);
    void recordFrameTime(double milliseconds);
    void recordCPUUsage(double percentage);
    void recordMemoryUsage(double megabytes);

    double getAverage(const std::string& name) const;
    double getMin(const std::string& name) const;
    double getMax(const std::string& name) const;
    int getCount(const std::string& name) const;

    std::map<std::string, double> getAllAverages() const;
    std::map<std::string, MetricData> getAllMetrics() const;

    void reset();
    void resetMetric(const std::string& name);

    void enable() { enabled = true; }
    void disable() { enabled = false; }
    bool isEnabled() const { return enabled; }

    void printReport() const;
};
