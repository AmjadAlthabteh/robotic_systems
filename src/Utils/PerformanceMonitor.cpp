#include "PerformanceMonitor.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>

PerformanceMonitor::PerformanceMonitor(int maxSamp)
    : maxSamples(maxSamp), enabled(true) {}

void PerformanceMonitor::startTimer(const std::string& name) {
    if (!enabled) return;
    timers[name] = std::chrono::steady_clock::now();
}

double PerformanceMonitor::stopTimer(const std::string& name) {
    if (!enabled) return 0.0;

    auto it = timers.find(name);
    if (it == timers.end()) return 0.0;

    auto endTime = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - it->second);
    double milliseconds = duration.count() / 1000.0;

    recordMetric(name, milliseconds);
    timers.erase(it);

    return milliseconds;
}

void PerformanceMonitor::recordMetric(const std::string& name, double value) {
    if (!enabled) return;

    MetricData& data = metrics[name];

    data.min = (std::min)(data.min, value);
    data.max = (std::max)(data.max, value);
    data.sum += value;
    data.count++;

    data.samples.push_back(value);
    if (data.samples.size() > static_cast<size_t>(maxSamples)) {
        data.samples.erase(data.samples.begin());
    }

    data.average = data.sum / data.count;
}

void PerformanceMonitor::recordFrameTime(double milliseconds) {
    recordMetric("FrameTime", milliseconds);
}

void PerformanceMonitor::recordCPUUsage(double percentage) {
    recordMetric("CPU_Usage", percentage);
}

void PerformanceMonitor::recordMemoryUsage(double megabytes) {
    recordMetric("Memory_Usage", megabytes);
}

double PerformanceMonitor::getAverage(const std::string& name) const {
    auto it = metrics.find(name);
    return (it != metrics.end()) ? it->second.average : 0.0;
}

double PerformanceMonitor::getMin(const std::string& name) const {
    auto it = metrics.find(name);
    return (it != metrics.end()) ? it->second.min : 0.0;
}

double PerformanceMonitor::getMax(const std::string& name) const {
    auto it = metrics.find(name);
    return (it != metrics.end()) ? it->second.max : 0.0;
}

int PerformanceMonitor::getCount(const std::string& name) const {
    auto it = metrics.find(name);
    return (it != metrics.end()) ? it->second.count : 0;
}

std::map<std::string, double> PerformanceMonitor::getAllAverages() const {
    std::map<std::string, double> averages;
    for (const auto& metric : metrics) {
        averages[metric.first] = metric.second.average;
    }
    return averages;
}

std::map<std::string, PerformanceMonitor::MetricData> PerformanceMonitor::getAllMetrics() const {
    return metrics;
}

void PerformanceMonitor::reset() {
    metrics.clear();
    timers.clear();
}

void PerformanceMonitor::resetMetric(const std::string& name) {
    metrics.erase(name);
}

void PerformanceMonitor::printReport() const {
    std::cout << "\n╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║              PERFORMANCE MONITORING REPORT                   ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════╝\n\n";

    for (const auto& metric : metrics) {
        const std::string& name = metric.first;
        const MetricData& data = metric.second;
        std::cout << "Metric: " << name << "\n";
        std::cout << "  Count:   " << data.count << "\n";
        std::cout << "  Average: " << std::fixed << std::setprecision(3) << data.average << "\n";
        std::cout << "  Min:     " << std::fixed << std::setprecision(3) << data.min << "\n";
        std::cout << "  Max:     " << std::fixed << std::setprecision(3) << data.max << "\n";
        std::cout << "\n";
    }
}
