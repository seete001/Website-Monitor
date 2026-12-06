#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include "Result.h"


class Logger
{
    public:
        explicit Logger(const std::string& filename);

        void log(const Result& result, const std::string message);

    private:
        std::string filename;
};

#endif