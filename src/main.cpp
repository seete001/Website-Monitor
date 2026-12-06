
#include "Logger.h"
#include "WebsiteChecker.h"
#include "Config.h"
#include "Curl.h"


#include <iostream>
#include <exception>
#include <chrono>
#include <thread>
#include <string>
#include <mutex>
#include <csignal>
#include <condition_variable>

// This part is for SIGTERM and SIGINT
// When this function is called, it sets the variable to 1
volatile std::sig_atomic_t stopRequested = 0;

void handleSignal(int)
{
    stopRequested = 1;
}

int main()
{
    std::signal(SIGINT, handleSignal);
    std::signal(SIGTERM, handleSignal);

    try
    {
        // Loading configuration data
        Config config = loadConfig("config.conf");

        // Initializing CURL
        CurlGlobal curl;

        // Initializing logger
        Logger logger(config.log_file);

        // Initializing website checker
        WebsiteChecker checker(config.url, config.timeout);

        // Mutex and condition variable
        std::mutex mutex;
        std::condition_variable cv;

        // Shared variables between two threads
        Result result;
        bool newResult = false;
        bool finished = false;

        logger.log(result, "\nMonitoring started: " + config.url);

        // First Thread: Checks whether the website is reachable
        std::thread checkerThread([&]()
        {
            try
            {
                while (!stopRequested)
                {
                    Result tmp;
                    // Check the website
                    checker.check(tmp);

                    std::unique_lock<std::mutex> lock(mutex);

                    result = tmp;
                    newResult = true;

                    lock.unlock();

                    // Notify the logger that a new result is available
                    cv.notify_one();

                    // Wait until the next check
                    for (int i = 0; i < config.intervalSeconds && !stopRequested; ++i)
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                    
                }
            }
            catch (const std::exception& e)
            {
                std::cerr << "Checker error: " << e.what() << '\n';
            }

            // Tell the logger that the checker has finished
            std::unique_lock<std::mutex> lock(mutex);

            finished = true;

            lock.unlock();

            cv.notify_one();
        });

        // Second Thread: Logs the results
        std::thread loggerThread([&]()
        {
            std::unique_lock<std::mutex> lock(mutex);

            while (true)
            {
                // Wait until a new result is available or the checker finishes
                cv.wait(lock, [&]()
                {
                    return newResult || finished;
                });

                if (finished && !newResult)
                    break;

                // Get the result and mark it as read
                Result tmp = result;
                newResult = false;

                // Unlock while writing to the log file
                lock.unlock();

                logger.log(tmp, "");

                // Lock again before accessing shared variables
                lock.lock();
            }
        });

        checkerThread.join();
        loggerThread.join();

        logger.log(result, "Monitoring stopped");
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
