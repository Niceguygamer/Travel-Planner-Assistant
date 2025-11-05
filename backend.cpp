#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <fstream>
#include <algorithm>
#include "libs/json.hpp"
#include "libs/httplib.h"

using json = nlohmann::json;
using namespace httplib;

struct User {
    std::string username;
    std::string password;
    std::string createdAt;
};

struct Activity {
    std::string id;
    std::string name;
    std::string time;
};

struct BudgetItem {
    std::string id;
    std::string name;
    double amount;
};

struct JournalEntry {
    std::string id;
    std::string text;
    std::string userName;
    std::string timestamp;
};

struct Member {
    std::string name;
    std::string joinedAt;
};

struct Trip {
    std::string id;
    std::string destination;
    std::string date;
    std::string owner;
    std::string createdAt;
    std::vector<Activity> activities;
    std::vector<BudgetItem> budgetItems;
    std::vector<JournalEntry> journalEntries;
    std::vector<Member> members;
    json packingSuggestions;
    std::string culturalTips;
};

// Classes for managing users and trips

class Database {
private:
    std::vector<User> users;
    std::vector<Trip> trips;
    std::string dataFile = "travel_data.json";

public:
    Database() {
        loadFromFile();
    }

    ~Database() {
        saveToFile();
    }

    bool registerUser(const std::string& username, const std::string& password) {
        for (const auto& user : users) {
            if (user.username == username) {
                return false;
            }
        }
        User newUser;
        newUser.username = username;
        newUser.password = password;
        newUser.createdAt = getCurrentTimestamp();
        users.push_back(newUser);
        saveToFile();
        return true;
    }

    bool loginUser(const std::string& username, const std::string& password) {
        for (const auto& user : users) {
            if (user.username == username && user.password == password) {
                return true;
            }
        }
        return false;
    }

    std::string createTrip(const std::string& destination, const std::string& date, const std::string& owner) {
        Trip newTrip;
        newTrip.id = "trip_" + std::to_string(std::time(nullptr));
        newTrip.destination = destination;
        newTrip.date = date;
        newTrip.owner = owner;
        newTrip.createdAt = getCurrentTimestamp();
        
        Member ownerMember;
        ownerMember.name = owner;
        ownerMember.joinedAt = getCurrentTimestamp();
        newTrip.members.push_back(ownerMember);

        trips.push_back(newTrip);
        saveToFile();
        return newTrip.id;
    }

    Trip* getTrip(const std::string& tripId) {
        for (auto& trip : trips) {
            if (trip.id == tripId) {
                return &trip;
            }
        }
        return nullptr;
    }

    std::vector<Trip> getUserTrips(const std::string& username) {
        std::vector<Trip> userTrips;
        for (const auto& trip : trips) {
            if (trip.owner == username) {
                userTrips.push_back(trip);
            } else {
                for (const auto& member : trip.members) {
                    if (member.name == username) {
                        userTrips.push_back(trip);
                        break;
                    }
                }
            }
        }
        return userTrips;
    }

    bool deleteTrip(const std::string& tripId) {
        for (auto it = trips.begin(); it != trips.end(); ++it) {
            if (it->id == tripId) {
                trips.erase(it);
                saveToFile();
                return true;
            }
        }
        return false;
    }

    bool addActivity(const std::string& tripId, const std::string& name, const std::string& time) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            Activity activity;
            activity.id = "act_" + std::to_string(std::time(nullptr));
            activity.name = name;
            activity.time = time;
            trip->activities.push_back(activity);
            saveToFile();
            return true;
        }
        return false;
    }

    std::vector<Activity> getActivities(const std::string& tripId) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            return trip->activities;
        }
        return std::vector<Activity>();
    }

    bool addBudgetItem(const std::string& tripId, const std::string& name, double amount) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            BudgetItem item;
            item.id = "budget_" + std::to_string(std::time(nullptr));
            item.name = name;
            item.amount = amount;
            trip->budgetItems.push_back(item);
            saveToFile();
            return true;
        }
        return false;
    }

    std::vector<BudgetItem> getBudgetItems(const std::string& tripId) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            return trip->budgetItems;
        }
        return std::vector<BudgetItem>();
    }

    bool addJournalEntry(const std::string& tripId, const std::string& text, const std::string& userName) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            JournalEntry entry;
            entry.id = "journal_" + std::to_string(std::time(nullptr));
            entry.text = text;
            entry.userName = userName;
            entry.timestamp = getCurrentTimestamp();
            trip->journalEntries.push_back(entry);
            saveToFile();
            return true;
        }
        return false;
    }

    std::vector<JournalEntry> getJournalEntries(const std::string& tripId) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            return trip->journalEntries;
        }
        return std::vector<JournalEntry>();
    }

    bool savePackingSuggestions(const std::string& tripId, const json& suggestions) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            trip->packingSuggestions = suggestions;
            saveToFile();
            return true;
        }
        return false;
    }

    bool saveCulturalTips(const std::string& tripId, const std::string& tips) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            trip->culturalTips = tips;
            saveToFile();
            return true;
        }
        return false;
    }

    bool addMember(const std::string& tripId, const std::string& name) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            Member member;
            member.name = name;
            member.joinedAt = getCurrentTimestamp();
            trip->members.push_back(member);
            saveToFile();
            return true;
        }
        return false;
    }

    std::vector<Member> getMembers(const std::string& tripId) {
        Trip* trip = getTrip(tripId);
        if (trip) {
            return trip->members;
        }
        return std::vector<Member>();
    }

private:
    std::string getCurrentTimestamp() {
        std::time_t now = std::time(nullptr);
        char buf[100];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        return std::string(buf);
    }

    void saveToFile() {
        json data;
        
        json usersJson = json::array();
        for (const auto& user : users) {
            usersJson.push_back({
                {"username", user.username},
                {"password", user.password},
                {"createdAt", user.createdAt}
            });
        }
        
        json tripsJson = json::array();
        for (const auto& trip : trips) {
            json activitiesJson = json::array();
            for (const auto& activity : trip.activities) {
                activitiesJson.push_back({
                    {"id", activity.id},
                    {"name", activity.name},
                    {"time", activity.time}
                });
            }
            
            json budgetJson = json::array();
            for (const auto& item : trip.budgetItems) {
                budgetJson.push_back({
                    {"id", item.id},
                    {"name", item.name},
                    {"amount", item.amount}
                });
            }

            json journalJson = json::array();
            for (const auto& entry : trip.journalEntries) {
                journalJson.push_back({
                    {"id", entry.id},
                    {"text", entry.text},
                    {"userName", entry.userName},
                    {"timestamp", entry.timestamp}
                });
            }
            
            json membersJson = json::array();
            for (const auto& member : trip.members) {
                membersJson.push_back({
                    {"name", member.name},
                    {"joinedAt", member.joinedAt}
                });
            }
            
            json tripData = {
                {"id", trip.id},
                {"destination", trip.destination},
                {"date", trip.date},
                {"owner", trip.owner},
                {"createdAt", trip.createdAt},
                {"activities", activitiesJson},
                {"budgetItems", budgetJson},
                {"journalEntries", journalJson},
                {"members", membersJson}
            };

            if (!trip.packingSuggestions.is_null()) {
                tripData["packingSuggestions"] = trip.packingSuggestions;
            }

            if (!trip.culturalTips.empty()) {
                tripData["culturalTips"] = trip.culturalTips;
            }
            
            tripsJson.push_back(tripData);
        }
        
        data["users"] = usersJson;
        data["trips"] = tripsJson;
        
        std::ofstream file(dataFile);
        file << data.dump(4);
        file.close();
    }

    void loadFromFile() {
        std::ifstream file(dataFile);
        if (!file.is_open()) {
            return;
        }
        
        json data;
        file >> data;
        file.close();
        
        if (data.contains("users")) {
            for (const auto& userJson : data["users"]) {
                User user;
                user.username = userJson["username"];
                user.password = userJson["password"];
                user.createdAt = userJson["createdAt"];
                users.push_back(user);
            }
        }
        
        if (data.contains("trips")) {
            for (const auto& tripJson : data["trips"]) {
                Trip trip;
                trip.id = tripJson["id"];
                trip.destination = tripJson["destination"];
                trip.date = tripJson["date"];
                trip.owner = tripJson["owner"];
                trip.createdAt = tripJson["createdAt"];
                
                if (tripJson.contains("activities")) {
                    for (const auto& actJson : tripJson["activities"]) {
                        Activity activity;
                        activity.id = actJson["id"];
                        activity.name = actJson["name"];
                        activity.time = actJson["time"];
                        trip.activities.push_back(activity);
                    }
                }
                
                if (tripJson.contains("budgetItems")) {
                    for (const auto& budgetJson : tripJson["budgetItems"]) {
                        BudgetItem item;
                        item.id = budgetJson["id"];
                        item.name = budgetJson["name"];
                        item.amount = budgetJson["amount"];
                        trip.budgetItems.push_back(item);
                    }
                }

                if (tripJson.contains("journalEntries")) {
                    for (const auto& journalJson : tripJson["journalEntries"]) {
                        JournalEntry entry;
                        entry.id = journalJson["id"];
                        entry.text = journalJson["text"];
                        entry.userName = journalJson["userName"];
                        entry.timestamp = journalJson["timestamp"];
                        trip.journalEntries.push_back(entry);
                    }
                }
                
                if (tripJson.contains("members")) {
                    for (const auto& memberJson : tripJson["members"]) {
                        Member member;
                        member.name = memberJson["name"];
                        member.joinedAt = memberJson["joinedAt"];
                        trip.members.push_back(member);
                    }
                }

                if (tripJson.contains("packingSuggestions")) {
                    trip.packingSuggestions = tripJson["packingSuggestions"];
                }

                if (tripJson.contains("culturalTips")) {
                    trip.culturalTips = tripJson["culturalTips"];
                }
                
                trips.push_back(trip);
            }
        }
    }
};

class TravelAPI {
private:
    Server svr;
    Database db;

    void addCORSHeaders(Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization");
        res.set_header("Access-Control-Max-Age", "86400");
    }

    void setupRoutes() {
        // CORS Preflight Handler
        svr.Options(".*", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            res.status = 204;
        });

        // Authentication Endpoints
        svr.Post("/api/register", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            try {
                json requestData = json::parse(req.body);
                std::string username = requestData["username"];
                std::string password = requestData["password"];

                bool success = db.registerUser(username, password);
                json response = {
                    {"success", success},
                    {"message", success ? "Registration successful" : "Username already exists"}
                };
                res.status = success ? 201 : 400;
                res.set_content(response.dump(), "application/json");
            } catch (const std::exception& e) {
                json response = {{"success", false}, {"message", "Server error"}};
                res.status = 500;
                res.set_content(response.dump(), "application/json");
            }
        });

        svr.Post("/api/login", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            try {
                json requestData = json::parse(req.body);
                std::string username = requestData["username"];
                std::string password = requestData["password"];

                bool success = db.loginUser(username, password);
                json response = {
                    {"success", success},
                    {"message", success ? "Login successful" : "Invalid credentials"}
                };
                res.status = success ? 200 : 401;
                res.set_content(response.dump(), "application/json");
            } catch (const std::exception& e) {
                json response = {{"success", false}, {"message", "Server error"}};
                res.status = 500;
                res.set_content(response.dump(), "application/json");
            }
        });

        // Trip Management Endpoints
        svr.Get("/api/users/(\\w+)/trips", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            std::string username = req.matches[1];
            std::vector<Trip> trips = db.getUserTrips(username);

            json tripsJson = json::array();
            for (const auto& trip : trips) {
                tripsJson.push_back({
                    {"id", trip.id},
                    {"destination", trip.destination},
                    {"date", trip.date},
                    {"owner", trip.owner},
                    {"createdAt", trip.createdAt}
                });
            }
            res.set_content(tripsJson.dump(), "application/json");
        });

        svr.Post("/api/trips", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            try {
                json requestData = json::parse(req.body);
                std::string destination = requestData["destination"];
                std::string date = requestData["date"];
                std::string owner = requestData["owner"];

                std::string tripId = db.createTrip(destination, date, owner);
                json response = {{"success", true}, {"tripId", tripId}};
                res.status = 201;
                res.set_content(response.dump(), "application/json");
            } catch (const std::exception& e) {
                json response = {{"success", false}, {"message", "Server error"}};
                res.status = 500;
                res.set_content(response.dump(), "application/json");
            }
        });

        svr.Get("/api/trips/(\\w+)", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            std::string tripId = req.matches[1];
            Trip* trip = db.getTrip(tripId);

            if (trip) {
                json tripJson = {
                    {"id", trip->id},
                    {"destination", trip->destination},
                    {"date", trip->date},
                    {"owner", trip->owner},
                    {"createdAt", trip->createdAt}
                };

                if (!trip->packingSuggestions.is_null()) {
                    tripJson["packingSuggestions"] = trip->packingSuggestions;
                }

                if (!trip->culturalTips.empty()) {
                    tripJson["culturalTips"] = trip->culturalTips;
                }

                res.set_content(tripJson.dump(), "application/json");
            } else {
                json response = {{"success", false}, {"message", "Trip not found"}};
                res.status = 404;
                res.set_content(response.dump(), "application/json");
            }
        });

        svr.Delete("/api/trips/(\\w+)", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            std::string tripId = req.matches[1];
            
            bool success = db.deleteTrip(tripId);
            json response = {{"success", success}};
            res.status = success ? 200 : 404;
            res.set_content(response.dump(), "application/json");
        });

        // Activities Endpoints
        svr.Get("/api/trips/(\\w+)/activities", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            std::string tripId = req.matches[1];
            std::vector<Activity> activities = db.getActivities(tripId);

            json activitiesJson = json::array();
            for (const auto& activity : activities) {
                activitiesJson.push_back({
                    {"id", activity.id},
                    {"name", activity.name},
                    {"time", activity.time}
                });
            }
            res.set_content(activitiesJson.dump(), "application/json");
        });

        svr.Post("/api/trips/(\\w+)/activities", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            try {
                std::string tripId = req.matches[1];
                json requestData = json::parse(req.body);
                std::string name = requestData["name"];
                std::string time = requestData.value("time", "");

                bool success = db.addActivity(tripId, name, time);
                json response = {{"success", success}};
                res.status = success ? 201 : 400;
                res.set_content(response.dump(), "application/json");
            } catch (const std::exception& e) {
                json response = {{"success", false}, {"message", "Server error"}};
                res.status = 500;
                res.set_content(response.dump(), "application/json");
            }
        });

        // Budget Endpoints
        svr.Get("/api/trips/(\\w+)/budget", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            std::string tripId = req.matches[1];
            std::vector<BudgetItem> budgetItems = db.getBudgetItems(tripId);

            json budgetJson = json::array();
            for (const auto& item : budgetItems) {
                budgetJson.push_back({
                    {"id", item.id},
                    {"name", item.name},
                    {"amount", item.amount}
                });
            }
            res.set_content(budgetJson.dump(), "application/json");
        });

        svr.Post("/api/trips/(\\w+)/budget", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            try {
                std::string tripId = req.matches[1];
                json requestData = json::parse(req.body);
                std::string name = requestData["name"];
                double amount = requestData["amount"];

                bool success = db.addBudgetItem(tripId, name, amount);
                json response = {{"success", success}};
                res.status = success ? 201 : 400;
                res.set_content(response.dump(), "application/json");
            } catch (const std::exception& e) {
                json response = {{"success", false}, {"message", "Server error"}};
                res.status = 500;
                res.set_content(response.dump(), "application/json");
            }
        });

        // Journal Endpoints
        svr.Get("/api/trips/(\\w+)/journal", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            std::string tripId = req.matches[1];
            std::vector<JournalEntry> entries = db.getJournalEntries(tripId);

            json journalJson = json::array();
            for (const auto& entry : entries) {
                journalJson.push_back({
                    {"id", entry.id},
                    {"text", entry.text},
                    {"userName", entry.userName},
                    {"timestamp", entry.timestamp}
                });
            }
            res.set_content(journalJson.dump(), "application/json");
        });

        svr.Post("/api/trips/(\\w+)/journal", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            try {
                std::string tripId = req.matches[1];
                json requestData = json::parse(req.body);
                std::string text = requestData["text"];
                std::string userName = requestData["userName"];

                bool success = db.addJournalEntry(tripId, text, userName);
                json response = {{"success", success}};
                res.status = success ? 201 : 400;
                res.set_content(response.dump(), "application/json");
            } catch (const std::exception& e) {
                json response = {{"success", false}, {"message", "Server error"}};
                res.status = 500;
                res.set_content(response.dump(), "application/json");
            }
        });

        // Packing Suggestions Storage
        svr.Post("/api/trips/(\\w+)/packing", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            try {
                std::string tripId = req.matches[1];
                json requestData = json::parse(req.body);
                json suggestions = requestData["suggestions"];

                bool success = db.savePackingSuggestions(tripId, suggestions);
                json response = {{"success", success}};
                res.status = success ? 201 : 400;
                res.set_content(response.dump(), "application/json");
            } catch (const std::exception& e) {
                json response = {{"success", false}, {"message", "Server error"}};
                res.status = 500;
                res.set_content(response.dump(), "application/json");
            }
        });

        // Cultural Tips Storage
        svr.Post("/api/trips/(\\w+)/cultural", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            try {
                std::string tripId = req.matches[1];
                json requestData = json::parse(req.body);
                std::string tips = requestData["tips"];

                bool success = db.saveCulturalTips(tripId, tips);
                json response = {{"success", success}};
                res.status = success ? 201 : 400;
                res.set_content(response.dump(), "application/json");
            } catch (const std::exception& e) {
                json response = {{"success", false}, {"message", "Server error"}};
                res.status = 500;
                res.set_content(response.dump(), "application/json");
            }
        });

        // Members Endpoints
        svr.Get("/api/trips/(\\w+)/members", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            std::string tripId = req.matches[1];
            std::vector<Member> members = db.getMembers(tripId);

            json membersJson = json::array();
            for (const auto& member : members) {
                membersJson.push_back({
                    {"name", member.name},
                    {"joinedAt", member.joinedAt}
                });
            }
            res.set_content(membersJson.dump(), "application/json");
        });

        svr.Post("/api/trips/(\\w+)/members", [this](const Request& req, Response& res) {
            addCORSHeaders(res);
            try {
                std::string tripId = req.matches[1];
                json requestData = json::parse(req.body);
                std::string name = requestData["name"];

                bool success = db.addMember(tripId, name);
                json response = {{"success", success}};
                res.status = success ? 201 : 400;
                res.set_content(response.dump(), "application/json");
            } catch (const std::exception& e) {
                json response = {{"success", false}, {"message", "Server error"}};
                res.status = 500;
                res.set_content(response.dump(), "application/json");
            }
        });
    }

public:
    TravelAPI() {
        setupRoutes();
    }

    void start(int port) {
        std::cout << "Server Backend Running On Port 8080." << std::endl;
        svr.listen("0.0.0.0", port);
    }
};

int main() {
    TravelAPI api;
    api.start(8080);
    return 0;
}