#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cmath>

// Define Location structure
struct Location
{
    double latitude;
    double longitude;
};

// Define User and Driver structures
struct User
{
    int userID;
    std::string name;
    std::string contactInfo;
    std::string hashedPassword;
    Location currentLocation;
};

struct Driver
{
    int driverID;
    std::string name;
    std::string carDetails;
    Location currentLocation;
    bool available;
};

// Define Ride structure
struct Ride
{
    int rideID;
    int userID;
    int driverID;
    Location startLocation;
    Location endLocation;
    std::string timestamp;
    bool assigned;
    bool accepted;
    bool started;
    bool completed;
    double fare;
    int userRating;
    int driverRating;
};

// Function to display user information
void displayUser(const User &user)
{
    std::cout << "User ID: " << user.userID << "\n";
    std::cout << "Name: " << user.name << "\n";
    std::cout << "Contact Info: " << user.contactInfo << "\n";
    std::cout << "Location: (" << user.currentLocation.latitude << ", " << user.currentLocation.longitude << ")\n";
}

// Function to display driver information
void displayDriver(const Driver &driver)
{
    std::cout << "Driver ID: " << driver.driverID << "\n";
    std::cout << "Name: " << driver.name << "\n";
    std::cout << "Car Details: " << driver.carDetails << "\n";
    std::cout << "Location: (" << driver.currentLocation.latitude << ", " << driver.currentLocation.longitude << ")\n";
    std::cout << "Available: " << (driver.available ? "Yes" : "No") << "\n";
}

// Function to display ride information
void displayRide(const Ride &ride)
{
    std::cout << "Ride ID: " << ride.rideID << "\n";
    std::cout << "User ID: " << ride.userID << "\n";
    std::cout << "Driver ID: " << ride.driverID << "\n";
    std::cout << "Start Location: (" << ride.startLocation.latitude << ", " << ride.startLocation.longitude << ")\n";
    std::cout << "End Location: (" << ride.endLocation.latitude << ", " << ride.endLocation.longitude << ")\n";
    std::cout << "Timestamp: " << ride.timestamp << "\n";
    std::cout << "Assigned: " << (ride.assigned ? "Yes" : "No") << "\n";
    std::cout << "Accepted: " << (ride.accepted ? "Yes" : "No") << "\n";
    std::cout << "Started: " << (ride.started ? "Yes" : "No") << "\n";
    std::cout << "Completed: " << (ride.completed ? "Yes" : "No") << "\n";
    std::cout << "Fare: $" << ride.fare << "\n";
    std::cout << "User Rating: " << ride.userRating << "\n";
    std::cout << "Driver Rating: " << ride.driverRating << "\n";
}

// Function to calculate distance between two locations
double calculateDistance(const Location &location1, const Location &location2)
{
    double lat1 = location1.latitude;
    double lon1 = location1.longitude;
    double lat2 = location2.latitude;
    double lon2 = location2.longitude;

    // Using Haversine formula to calculate distance between two points on a sphere
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    // Radius of the Earth in kilometers (you may need to adjust this based on your application's requirements)
    const double earthRadius = 6371.0;

    return earthRadius * c;
}

// Function to simulate ride request and matching
Ride requestRide(User &user, Location destination, std::vector<Driver> &drivers)
{
    Ride newRide;
    newRide.rideID = user.userID; // Simplified rideID assignment
    newRide.userID = user.userID;
    newRide.startLocation = user.currentLocation;
    newRide.endLocation = destination;
    newRide.assigned = false;
    newRide.accepted = false;
    newRide.started = false;
    newRide.completed = false;
    newRide.fare = 0.0;
    newRide.userRating = -1; // -1 indicates not rated
    newRide.driverRating = -1; // -1 indicates not rated

    // Find an available driver (you may want to implement a more sophisticated matching algorithm)
    for (Driver &driver : drivers)
    {
        if (driver.available)
        {
            newRide.driverID = driver.driverID;
            driver.available = false; // Mark the driver as unavailable after assignment
            newRide.assigned = true;
            break;
        }
    }

    return newRide;
}

// Function to simulate ride acceptance by the driver
void acceptRide(Ride &ride, Driver &driver)
{
    ride.accepted = true;
    driver.available = false; // Mark the driver as unavailable after accepting the ride
}

// Function to simulate ride start
void startRide(Ride &ride)
{
    ride.started = true;
}

// Function to simulate ride completion and calculate fare
void completeRide(Ride &ride)
{
    ride.completed = true;
    // Calculate fare based on distance (you may want to implement a more sophisticated fare calculation)
    double distance = calculateDistance(ride.startLocation, ride.endLocation);
    ride.fare = 2.0 * distance; // Simplified fare calculation: $2 per kilometer
}

// Function to simulate payment processing
void processPayment(User &user, Driver &driver, const Ride &ride)
{
    // Implement your payment processing logic here
    // For simplicity, we'll just print a message indicating the payment is processed
    std::cout << "Payment processed from User " << user.userID << " to Driver " << driver.driverID << " for Ride " << ride.rideID << ".\n";
}

// Function to simulate rating a ride
void rateRide(Ride &ride, int rating)
{
    if (rating >= 0 && rating <= 5)
    {
        if (ride.userRating == -1)
        {
            ride.userRating = rating;
            std::cout << "User rated the ride with " << rating << " stars.\n";
        }
        else if (ride.driverRating == -1)
        {
            ride.driverRating = rating;
            std::cout << "Driver rated the ride with " << rating << " stars.\n";
        }
        else
        {
            std::cout << "Ride already rated by both user and driver.\n";
        }
    }
    else
    {
        std::cout << "Invalid rating. Rating should be between 0 and 5.\n";
    }
}

// Function to simulate sending notifications
void sendNotification(const std::string &recipient, const std::string &message)
{
    std::cout << "Notification sent to " << recipient << ": " << message << "\n";
}

int main()
{
    std::vector<User> users;
    std::vector<Driver> drivers;
    std::vector<Ride> rides;

    // Simulate user registration
    User user1 = {1, "User1", "user1@example.com", "password123", {37.7749, -122.4194}};
    users.push_back(user1);

    // Simulate driver registration
    Driver driver1 = {101, "Driver1", "Car Model ABC", {37.3382, -121.8863}, true};
    drivers.push_back(driver1);

    // Display user and driver information
    std::cout << "User Information:\n";
    displayUser(user1);

    std::cout << "\nDriver Information:\n";
    displayDriver(driver1);

    // Simulate ride request
    Location destination = {37.7749, -122.4194}; // Destination in San Francisco, CA
    Ride ride1 = requestRide(user1, destination, drivers);
    rides.push_back(ride1);

    // Display ride information
    std::cout << "\nRide Information:\n";
    displayRide(ride1);

    // Simulate ride acceptance by the driver
    acceptRide(ride1, driver1);
    sendNotification(user1.name, "Your ride has been accepted by Driver " + driver1.name);

    // Simulate ride start
    startRide(ride1);
    sendNotification(driver1.name, "Your ride with User " + user1.name + " has started");

    // Simulate ride completion
    completeRide(ride1);
    sendNotification(user1.name, "Your ride with Driver " + driver1.name + " has been completed");

    // Simulate payment processing
    processPayment(user1, driver1, ride1);

    // Simulate rating the ride
    rateRide(ride1, 4); // User rating
    rateRide(ride1, 5); // Driver rating

    return 0;
}
