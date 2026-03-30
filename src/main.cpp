#include <iostream>
#include <fstream>
#include "httplib.h"
#include "json.hpp"

using json = nlohmann::json;

struct WeatherInfo
{
    std::string description;
};

struct WeatherEntry
{
    std::string city_name;
    std::string state_code;
    double temp;
    double app_temp;
    int rh;
    double wind_spd;
    std::string wind_cdir_full;
    int uv;

    WeatherInfo weather;
};

void from_json(const json &j, WeatherInfo &w);
void from_json(const json &j, WeatherEntry &w);

int main()
{
    // Create an HTTP client
    // httplib::Client cli("jsonplaceholder.typicode.com");

    // Send a GET request to our endpoint
    // auto res = cli.Get("/posts/1");

    // Testing logic to establish JSON reading without using the API limit
    std::ifstream file("../../src/test.json");
    if (!file.is_open())
    {
        std::cerr << "Failed to open file!" << std::endl;
        return 1;
    }

    json test = json::parse(file);

    // Data is the key to an array of objects in the json, so checking if it exists then iterating through it for all the
    // supplied API info
    if (test.contains("data") && test["data"].is_array())
    {
        // nlohmann JSON has functions to convert a JSON to a struct, so this allows us to store the data and reliably call specific
        // fields while allowing the output to formatting with information that helps the user understand what units are being used
        // while also controlling the ordering of the output
        WeatherEntry weather = test["data"][0].get<WeatherEntry>();
        std::cout << "Location: " << weather.city_name << ", " << weather.state_code << "\n";
        std::cout << "Temp: " << weather.temp << " F\n";
        std::cout << "Feels like: " << weather.app_temp << " F\n";
        std::cout << "Conditions: " << weather.weather.description << "\n";
    }

    return 0;
}

void from_json(const json &j, WeatherInfo &w)
{
    j.at("description").get_to(w.description);
}

void from_json(const json &j, WeatherEntry &w)
{
    j.at("city_name").get_to(w.city_name);
    j.at("state_code").get_to(w.state_code);
    j.at("temp").get_to(w.temp);
    j.at("app_temp").get_to(w.app_temp);
    j.at("rh").get_to(w.rh);
    j.at("wind_spd").get_to(w.wind_spd);
    j.at("wind_cdir_full").get_to(w.wind_cdir_full);
    j.at("uv").get_to(w.uv);
    j.at("weather").get_to(w.weather); // nested object that includes the weather description, such as "Broken Clouds"
}