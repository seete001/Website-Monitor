#ifndef RESULT_H
#define RESULT_H

#include <string>

struct Result
{
    long status_code = 0;
    bool reachable = false;
    std::string content_hash = "";
};

#endif