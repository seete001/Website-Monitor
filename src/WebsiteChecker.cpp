#include "WebsiteChecker.h"

#include <curl/curl.h>
#include <iostream>

WebsiteChecker::WebsiteChecker(const std::string& url, long timeout) : url(url), timeout(timeout)
{
    // Constructor
}

void WebsiteChecker::check(Result& result)
{
    // Initialize libcurl
    CURL* curl = curl_easy_init();

    // Error handling
    if(curl == nullptr)
    {
        throw std::runtime_error("Could not initialize libcurl");
    }


    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());                       // Setting URL
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, timeout);                       // Setting timeout

    CURLcode request = curl_easy_perform(curl);                              // Request sent

    if(request == CURLE_OK)
    {
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &result.status_code);      // Setting the status code
    }
    else
    {
        result.status_code = 0;
    }

    curl_easy_cleanup(curl);                                                // Releasing the resources used by libcurl

    result.reachable = request == CURLE_OK && result.status_code >= 200 && result.status_code < 400;

}