#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct Customer
{
    string username;
    string password;
};

Customer customers[100] = {
    {"Test", "Test123"}
};

struct Car
{
    int id;
    string name;
    string type;
    int seats;
    string transmission;
    int rent;
    bool available;
};

Car cars[100] = {
    {1, "Audi A4", "Sedan", 5, "Automatic", 18000, true},
    {2, "Audi A6", "Sedan", 5, "Automatic", 25000, true},
    {3, "Audi Q5", "SUV", 5, "Automatic", 22000, true},

    {4, "Honda Civic", "Sedan", 5, "Automatic", 8000, true},
    {5, "Honda City", "Sedan", 5, "Automatic", 6000, true},
    {6, "Honda BR-V", "SUV", 7, "Automatic", 9000, true},

    {7, "Toyota Corolla", "Sedan", 5, "Automatic", 6000, true},
    {8, "Toyota Yaris", "Sedan", 5, "Automatic", 5000, true},
    {9, "Toyota Fortuner", "SUV", 7, "Automatic", 15000, true},

    {10, "Suzuki Alto", "Hatchback", 4, "Manual", 3000, true},
    {11, "Suzuki Cultus", "Hatchback", 5, "Manual", 4000, true},
    {12, "Suzuki Fronx", "SUV", 5, "Automatic", 10000, true},
    {13, "riphah", "SUV", 5, "Automatic", 1000, true},
    
};

int carCount = 13;

struct Rental
{
    string username;
    int carID;
    string carName;
    int days;
    long long total;
    bool returned;
};

Rental rentals[1000];

int rentalCount = 0;

int customerCount = 1;

void mainMenu();
void customerLogin();
void customerSignup();
void adminLogin();
void customerMenu(string username);
void adminMenu();
void displayCarDetails(int i);
void displayCars();
void displayAvailableCars();
void rentCar(string username);
void returnCar(string username);
void customerRentalRecords(string username);
void addCar();
void removeCar();
void displayRentalRecords();
void displayTotalIncome();
void saveCustomers();
void loadCustomers();
void saveCars();
void loadCars();
void saveRentals();
void loadRentals();

int main()
{
    loadCustomers();
    loadCars();
    loadRentals();

    mainMenu();

    return 0;
}


void mainMenu()
{
    int op;

    do
    {
        cout << "\n-------- CAR RENTAL --------" << endl;
        cout << "1. Customer Login" << endl;
        cout << "2. Customer Sign-Up" << endl;
        cout << "3. Admin Login" << endl;
        cout << "4. Exit" << endl;

        cout << "\nPlease choose an option: ";
        if (!(cin >> op))
        {
            if (cin.eof())
            {
                return;
            }

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input! Enter a number." << endl;

            op = 0;
            continue;
        }

        switch (op)
        {
            case 1:
                customerLogin();
                break;

            case 2:
                customerSignup();
                break;

            case 3:
                adminLogin();
                break;

            case 4:
                cout << "Exiting program..." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (op != 4);
}


void customerLogin()
{
    string username, password;

    cout << "\n-------- CUSTOMER LOGIN --------" << endl;

    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    for (int i = 0; i < customerCount; i++)
    {
        if (username == customers[i].username &&
            password == customers[i].password)
        {
            cout << "\nWelcome " << username << "!" << endl;

            customerMenu(username);

            return;
        }
    }

    cout << "\nInvalid Username or Password!" << endl;
}


void customerSignup()
{
    string username, password;

    cout << "\n-------- CUSTOMER SIGN-UP --------" << endl;

    if (customerCount == 100)
    {
        cout << "Customer storage is full!" << endl;
        return;
    }

    cout << "Enter a Username: ";
    cin >> username;

    for (int i = 0; i < customerCount; i++)
    {
        if (username == customers[i].username)
        {
            cout << "Username already exists!" << endl;
            return;
        }
    }

    cout << "Enter a Password: ";
    cin >> password;

    customers[customerCount].username = username;
    customers[customerCount].password = password;

    customerCount++;

    saveCustomers();

    cout << "\nAccount created successfully!" << endl;
    cout << "Please log in to continue." << endl;

    customerLogin();
}


void adminLogin()
{
    string username, password;

    cout << "\n-------- ADMIN LOGIN --------" << endl;

    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    if (username == "admin" && password == "admin123")
    {
        cout << "\nWelcome Admin!" << endl;

        adminMenu();
    }
    else
    {
        cout << "\nInvalid Username or Password!" << endl;
    }
}


void customerMenu(string username)
{
    int op;

    do
    {
        cout << "\n-------- CUSTOMER MENU --------" << endl;
        cout << "1. View Available Cars" << endl;
        cout << "2. Rent a Car" << endl;
        cout << "3. Return a Car" << endl;
        cout << "4. View Rental Records" << endl;
        cout << "5. Logout" << endl;

        cout << "\nEnter your choice: ";
        if (!(cin >> op))
        {
            if (cin.eof())
            {
                return;
            }

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input! Enter a number." << endl;

            op = 0;
            continue;
        }

        switch (op)
        {
            case 1:
                displayAvailableCars();
                break;

            case 2:
                rentCar(username);
                break;

            case 3:
                returnCar(username);
                break;

            case 4:
                customerRentalRecords(username);
                break;

            case 5:
                cout << "Logging out..." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (op != 5);
}


void adminMenu()
{
    int op;

    do
    {
        cout << "\n-------- ADMIN MENU --------" << endl;
        cout << "1. Display All Cars" << endl;
        cout << "2. Add a Car" << endl;
        cout << "3. Remove a Car" << endl;
        cout << "4. View Customer Records" << endl;
        cout << "5. View Rental Records" << endl;
        cout << "6. View Total Income" << endl;
        cout << "7. Logout" << endl;

        cout << "\nEnter your choice: ";
        if (!(cin >> op))
        {
            if (cin.eof())
            {
                return;
            }

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input! Enter a number." << endl;

            op = 0;
            continue;
        }

        switch (op)
        {
            case 1:
                displayCars();
                break;

            case 2:
                addCar();
                break;

            case 3:
                removeCar();
                break;

            case 4:
                cout << "\n-------- CUSTOMERS --------" << endl;

                for (int i = 0; i < customerCount; i++)
                {
                    cout << i + 1 << ". "
                         << customers[i].username << endl;
                }
                break;

            case 5:
                displayRentalRecords();
                break;

            case 6:
                displayTotalIncome();
                break;

            case 7:
                cout << "Logging out..." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (op != 7);
}

void displayCarDetails(int i)
{
    cout << "\n----------------------------" << endl;

    cout << "Car ID: " << cars[i].id << endl;
    cout << "Name: " << cars[i].name << endl;
    cout << "Type: " << cars[i].type << endl;
    cout << "Seats: " << cars[i].seats << endl;
    cout << "Transmission: " << cars[i].transmission << endl;
    cout << "Rent: Rs. " << cars[i].rent << "/day" << endl;

    if (cars[i].available == true)
    {
        cout << "Status: Available" << endl;
    }
    else
    {
        cout << "Status: Rented" << endl;
    }
}

void displayAvailableCars()
{
    cout << "\n-------- AVAILABLE CARS --------" << endl;

    bool found = false;

    for (int i = 0; i < carCount; i++)
    {
        if (cars[i].available == true)
        {
            displayCarDetails(i);

            found = true;
        }
    }

    if (found == false)
    {
        cout << "No cars available!" << endl;
    }
}


void rentCar(string username)
{
    int id, days;
    long long total, discount;
    char confirm;
    discount=0;

    if (rentalCount >= 1000)
    {
        cout << "Rental storage is full!" << endl;
        return;
    }

    displayAvailableCars();

    cout << "\nEnter Car ID (0 to cancel): ";
    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid Car ID!" << endl;
        return;
    }

    if (id == 0)
    {
        return;
    }

    for (int i = 0; i < carCount; i++)
    {
        if (cars[i].id == id)
        {
            if (cars[i].available == false)
            {
                cout << "Car is already rented!" << endl;
                return;
            }

            displayCarDetails(i);

            cout << "\nEnter number of rental days: ";
            if (!(cin >> days) || days <= 0)
            {
                cin.clear();
                cin.ignore(1000, '\n');

                cout << "Invalid number of days!" << endl;
                return;
            }

            total = (long long)cars[i].rent * days;
            if (days >= 3)
                {
                    discount = total * 15 / 100;
                    total = total - discount;
                }
            

            cout << "\n-------- RENTAL BILL --------" << endl;
            cout << "Customer: " << username << endl;
            cout << "Car: " << cars[i].name << endl;
            cout << "Rent per day: Rs. " << cars[i].rent << endl;
            cout << "Rental Days: " << days << endl;
            cout << "Original Bill: Rs. " << total + discount << endl;
            cout << "Discount: Rs. " << discount << endl;
            cout << "Total Bill: Rs. " << total << endl;

            cout << "\nConfirm booking? (y/n): ";
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y')
            {
                rentals[rentalCount].username = username;
                rentals[rentalCount].carID = cars[i].id;
                rentals[rentalCount].carName = cars[i].name;
                rentals[rentalCount].days = days;
                rentals[rentalCount].total = total;
                rentals[rentalCount].returned = false;

                rentalCount++;

                cars[i].available = false;

                saveCars();
                saveRentals();

                cout << "\nBooking successful!" << endl;
            }
            else
            {
                cout << "\nBooking cancelled!" << endl;
            }
            return;
        }
    }

    cout << "Invalid Car ID!" << endl;
}

void displayCars()
{
    cout << "\n-------- ALL CARS --------" << endl;

    for (int i = 0; i < carCount; i++)
    {
        displayCarDetails(i);
    }
}

void returnCar(string username)
{
    int id;
    bool found = false;

    cout << "\n-------- RETURN A CAR --------" << endl;

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentals[i].username == username &&
            rentals[i].returned == false)
        {
            cout << "Car ID: " << rentals[i].carID << endl;
            cout << "Car Name: " << rentals[i].carName << endl;
            cout << "Rental Days: " << rentals[i].days << endl;
            cout << "----------------------------" << endl;

            found = true;
        }
    }

    if (found == false)
    {
        cout << "You have no rented cars!" << endl;
        return;
    }

    cout << "\nEnter Car ID to return (0 to cancel): ";

    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input!" << endl;
        return;
    }

    if (id == 0)
    {
        return;
    }

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentals[i].username == username &&
            rentals[i].carID == id &&
            rentals[i].returned == false)
        {
            for (int j = 0; j < carCount; j++)
            {
                if (cars[j].id == id)
                {
                    char confirm;

                    cout << "Confirm return? (y/n): ";
                    cin >> confirm;

                    if (confirm == 'y' || confirm == 'Y')
                    {
                        cars[j].available = true;
                        rentals[i].returned = true;

                        saveCars();
                        saveRentals();

                        cout << "\nCar returned successfully!" << endl;
                        cout << "Car: " << cars[j].name << endl;
                    }
                    else
                    {
                        cout << "\nReturn cancelled!" << endl;
                    }

                    return;
                }
            }

            cout << "Car record not found!" << endl;
            return;
        }
    }

    cout << "Invalid Car ID or car not rented by you!" << endl;
}

void customerRentalRecords(string username)
{
    bool found = false;

    cout << "\n-------- YOUR RENTAL RECORDS --------" << endl;

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentals[i].username == username)
        {
            found = true;

            cout << "\n----------------------------" << endl;
            cout << "Rental ID: " << i + 1 << endl;
            cout << "Car ID: " << rentals[i].carID << endl;
            cout << "Car Name: " << rentals[i].carName << endl;
            cout << "Rental Days: " << rentals[i].days << endl;
            cout << "Total Bill: Rs. " << rentals[i].total << endl;

            // Check rental status
            if (rentals[i].returned == true)
            {
                cout << "Status: Returned" << endl;
            }
            else
            {
                cout << "Status: Currently Rented" << endl;
            }
        }
    }

    if (found == false)
    {
        cout << "No rental records found!" << endl;
    }
}

void addCar()
{
    cout << "\n-------- ADD A CAR --------" << endl;

    if (carCount >= 100)
    {
        cout << "Car storage is full!" << endl;
        return;
    }

    Car newCar;
    int maxID = 0;
    char confirm;

    for (int i = 0; i < carCount; i++)
    {
        if (cars[i].id > maxID)
        {
            maxID = cars[i].id;
        }
    }

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentals[i].carID > maxID)
        {
            maxID = rentals[i].carID;
        }
    }

    newCar.id = maxID + 1;

    cin.ignore();

    cout << "Enter Car Name: ";
    getline(cin, newCar.name);

    cout << "Enter Car Type: ";
    getline(cin, newCar.type);

    cout << "Enter Seating Capacity: ";

    if (!(cin >> newCar.seats) || newCar.seats <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid seating capacity!" << endl;
        return;
    }

    cin.ignore();

    cout << "Enter Transmission (Manual/Automatic): ";
    getline(cin, newCar.transmission);

    cout << "Enter Rent per Day: Rs. ";

    if (!(cin >> newCar.rent) || newCar.rent <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid rental price!" << endl;
        return;
    }

    newCar.available = true;

    cout << "\nConfirm adding car? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y')
    {
        cars[carCount] = newCar;
        carCount++;

        saveCars();

        cout << "\nCar added successfully!" << endl;

        displayCarDetails(carCount - 1);
    }
    else
    {
        cout << "\nAdding car cancelled!" << endl;
    }
}

void removeCar()
{
    int id;
    char confirm;

    cout << "\n-------- REMOVE A CAR --------" << endl;

    if (carCount == 0)
    {
        cout << "No cars in the system!" << endl;
        return;
    }

    displayCars();

    cout << "\nEnter Car ID to remove (0 to cancel): ";

    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input!" << endl;
        return;
    }

    if (id == 0)
    {
        return;
    }

    for (int i = 0; i < carCount; i++)
    {
        if (cars[i].id == id)
        {
            if (cars[i].available == false)
            {
                cout << "Cannot remove a rented car!" << endl;
                return;
            }

            displayCarDetails(i);

            cout << "\nConfirm removal? (y/n): ";
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y')
            {
                for (int j = i; j < carCount - 1; j++)
                {
                    cars[j] = cars[j + 1];
                }

                carCount--;

                saveCars();

                cout << "\nCar removed successfully!" << endl;
            }
            else
            {
                cout << "\nRemoval cancelled!" << endl;
            }

            return;
        }
    }

    cout << "Invalid Car ID!" << endl;
}

void displayRentalRecords()
{
    cout << "\n-------- ALL RENTAL RECORDS --------" << endl;

    if (rentalCount == 0)
    {
        cout << "No rental records found!" << endl;
        return;
    }

    for (int i = 0; i < rentalCount; i++)
    {
        cout << "\n----------------------------" << endl;

        cout << "Rental ID: " << i + 1 << endl;
        cout << "Customer: " << rentals[i].username << endl;
        cout << "Car ID: " << rentals[i].carID << endl;
        cout << "Car Name: " << rentals[i].carName << endl;
        cout << "Rental Days: " << rentals[i].days << endl;
        cout << "Total Bill: Rs. " << rentals[i].total << endl;

        if (rentals[i].returned == true)
        {
            cout << "Status: Returned" << endl;
        }
        else
        {
            cout << "Status: Currently Rented" << endl;
        }
    }

    cout << "\n----------------------------" << endl;
    cout << "Total Rental Records: " << rentalCount << endl;
}

void displayTotalIncome()
{
    long long totalIncome = 0;
    long long activeIncome = 0;
    long long completedIncome = 0;

    int activeRentals = 0;
    int completedRentals = 0;

    cout << "\n-------- TOTAL INCOME --------" << endl;

    if (rentalCount == 0)
    {
        cout << "No rental records found!" << endl;
        cout << "Total Income: Rs. 0" << endl;
        return;
    }

    for (int i = 0; i < rentalCount; i++)
    {
        totalIncome = totalIncome + rentals[i].total;

        if (rentals[i].returned == true)
        {
            completedRentals++;

            completedIncome = completedIncome + rentals[i].total;
        }
        else
        {
            activeRentals++;

            activeIncome = activeIncome + rentals[i].total;
        }
    }

    cout << "Total Bookings: " << rentalCount << endl;
    cout << "Active Rentals: " << activeRentals << endl;
    cout << "Completed Rentals: " << completedRentals << endl;

    cout << "\n-------- INCOME SUMMARY --------" << endl;

    cout << "Active Rental Income: Rs. " << activeIncome << endl;
    cout << "Completed Rental Income: Rs. " << completedIncome << endl;

    cout << "----------------------------" << endl;

    cout << "Total Income: Rs. " << totalIncome << endl;
}

void saveCustomers()
{
    ofstream file("customers.txt");

    if (!file)
    {
        cout << "Error saving customer records." << endl;
        return;
    }

    for (int i = 0; i < customerCount; i++)
    {
        file << customers[i].username << endl;
        file << customers[i].password << endl;
    }

    file.close();
}

void loadCustomers()
{
    ifstream file("customers.txt");

    if (!file)
    {
        return;
    }

    customerCount = 0;

    while (customerCount < 100 &&
           file >> customers[customerCount].username
                >> customers[customerCount].password)
    {
        customerCount++;
    }

    file.close();
}

void saveCars()
{
    ofstream file("cars.txt");

    if (!file)
    {
        cout << "Error saving car records!" << endl;
        return;
    }

    for (int i = 0; i < carCount; i++)
    {
        file << cars[i].id << endl;
        file << cars[i].name << endl;
        file << cars[i].type << endl;
        file << cars[i].seats << endl;
        file << cars[i].transmission << endl;
        file << cars[i].rent << endl;
        file << cars[i].available << endl;
    }

    file.close();
}

void loadCars()
{
    ifstream file("cars.txt");

    if (!file)
    {
        return;
    }

    carCount = 0;

    while (carCount < 100)
    {
        if (!(file >> cars[carCount].id))
        {
            break;
        }

        file.ignore();

        getline(file, cars[carCount].name);
        getline(file, cars[carCount].type);

        file >> cars[carCount].seats;

        file.ignore();

        getline(file, cars[carCount].transmission);

        file >> cars[carCount].rent;
        file >> cars[carCount].available;

        if (!file)
        {
            break;
        }

        carCount++;
    }

    file.close();
}

void saveRentals()
{
    ofstream file("rentals.txt");

    if (!file)
    {
        cout << "Error saving rental records!" << endl;
        return;
    }

    for (int i = 0; i < rentalCount; i++)
    {
        file << rentals[i].username << endl;
        file << rentals[i].carID << endl;
        file << rentals[i].carName << endl;
        file << rentals[i].days << endl;
        file << rentals[i].total << endl;
        file << rentals[i].returned << endl;
    }

    file.close();
}

void loadRentals()
{
    ifstream file("rentals.txt");

    if (!file)
    {
        return;
    }

    rentalCount = 0;

    while (rentalCount < 1000)
    {
        if (!(file >> rentals[rentalCount].username
                   >> rentals[rentalCount].carID))
        {
            break;
        }

        file.ignore();

        getline(file, rentals[rentalCount].carName);
        file >> rentals[rentalCount].days;
        file >> rentals[rentalCount].total;
        file >> rentals[rentalCount].returned;

        if (!file)
        {
            break;
        }

        rentalCount++;
    }

    file.close();
}