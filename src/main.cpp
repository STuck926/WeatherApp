#include "httplib.h"
#include "json.hpp"
#include <iostream>

int main()
{
    httplib::Client cli("https://jsonplaceholder.typicode.com/posts/1");
    auto res = cli.Get("/");
    if (res && res->status == 200)
    {
        auto json = nlohmann::json::parse(res->body);
        std::cout << json["title"] << std::endl;
    }
    else
    {
        std::cerr << "Request failed" << std::endl;
    }
}