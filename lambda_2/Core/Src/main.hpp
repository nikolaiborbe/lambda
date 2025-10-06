#include <ncurses.h>
#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "config.h"
// TODO: test
// {test}
struct Info {

    bool key_pressed;
    char key;
};

enum class Result {
    Ok,
    Error,
};

class TimeTracker {
public:
    TimeTracker()
        : m_start_time()
        , m_stop_time()
        , m_lap_times() { };
    ~TimeTracker() = default;

    void start_timer()
    {
        if (!m_running && !m_stopped) {
            m_start_time = std::chrono::steady_clock::now();
            m_running    = true;
        }
    }

    void stop_timer()
    {
        if (m_running && !m_stopped) {
            m_stop_time = std::chrono::steady_clock::now();
            m_lap_times.push_back(m_stop_time);
            m_stopped = true;
            m_running = false;
        }
    }

    void lap_timer()
    {
        if (m_running && !m_stopped)
            m_lap_times.push_back(std::chrono::steady_clock::now());
    }

    template <typename Duration = std::chrono::seconds> typename Duration::rep current_time() const
    {
        return std::chrono::duration_cast<Duration>(std::chrono::steady_clock::now() - m_start_time)
            .count();
    }

    template <typename Duration = std::chrono::seconds>
    typename Duration::rep total_duration() const
    {
        if (m_stopped)
            return std::chrono::duration_cast<Duration>(m_stop_time - m_start_time).count();
    };

private:
    std::chrono::time_point<std::chrono::steady_clock> m_start_time;
    std::chrono::time_point<std::chrono::steady_clock> m_stop_time;
    std::vector<std::chrono::time_point<std::chrono::steady_clock>> m_lap_times;
    bool m_running;
    bool m_stopped;
};

class Rider {
public:
    Rider(std::string key, std::string name, std::unique_ptr<TimeTracker> time_tracker)
        : m_key(std::move(key))
        , m_name(std::move(name))
        , m_time_tracker(std::move(time_tracker))
    {
    }

    // an iteration of the rider logic
    void tick(Info& info)
    {
        if (info.key_pressed) {
            std::cout << "nice" << std::endl;
        }
    }

    void start()
    {
        if (m_time_tracker) {
            m_time_tracker->start_timer();
        } else {
            std::cerr << "No TimeTracker available." << std::endl;
        }
    }

    void stop()
    {
        if (m_time_tracker) {
            m_time_tracker->stop_timer();
        } else {
            std::cerr << "No TimeTracker available." << std::endl;
        }
    }

    void lap()
    {
        if (m_time_tracker) {
            m_time_tracker->lap_timer();
        } else {
            std::cerr << "No TimeTracker available." << std::endl;
        }
    }

    template <typename Duration = std::chrono::seconds> void print_info()
    {
        std::cout << m_time_tracker->total_duration<Duration>() << std::endl;
    }

    template <typename Duration = std::chrono::seconds> void current_time()
    {
        std::cout << m_time_tracker->current_time<Duration>() << "\n" << std::endl;
    }

    std::string get_name() const { return m_name; }

private:
    std::string m_key;
    std::string m_name;
    std::unique_ptr<TimeTracker> m_time_tracker;
};