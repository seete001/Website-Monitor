#ifndef WEBSITE_CHECKER_H
#define WEBSITE_CHECKER_H

#include <string>
#include "Result.h"


class WebsiteChecker
{
    public:
        WebsiteChecker(const std::string& url, long timeout);

        void check(Result& result);

    private:
        std::string url;
        long timeout;
};

#endif