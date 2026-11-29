#include <stdio.h>

#define MOTORCYCLE_RATE 2.0
#define SEDAN_COUPE_RATE 4.0
#define TRUCK_SUV_RATE 6.0
#define MAX_FEE 25.0

// function prototypes
int readNumberInRange(int min, int max);
int getVehicleType(void);
void displayMenu(void);
void printDailySummary(int totalCustomers, int motorcycleCount, int sedanCount, int coupeCount,
                       int truckCount, int suvCount, double totalRevenue, int isFinal);
void printReceipt(int receiptNumber, int vehicleType, int hours, double fee);
int getParkingHours(void);
double getHourlyRate(int vehicleType);
double calculateFee(int vehicleType, int hours);


int readNumberInRange(int min, int max)
{
        int number;
        int result;

        while (1)
        {
                result = scanf("%d", &number);

                if (result != 1)
                {
                        // if the user enters nonnumeric input, this clears the invalid characters from the input buffer
                        // getchar() reads and removes one character each call until it reaches '\n'
                        // this prevents scanf() from reading the same invalid input and causing an infinite loop
                        int ch;
                        ch = getchar();

                        while (ch != '\n')
                        {
                                ch = getchar();
                        }
                }
                else if (number >= min && number <= max)
                {
                        return number;
                }

                printf("Invalid input. Enter a whole number from %d to %d: ", min, max);
        }
}

int getVehicleType(void)
{
    printf("\n===== NEW CUSTOMER =====\n\n");
    printf("Select Vehicle Type:\n");
    printf("1. Motorcycle\n2. Sedan\n3. Coupe\n4. Truck\n5. SUV\n\n");
    
    printf("Enter your choice: ");
    
    return readNumberInRange(1, 5);
}

void displayMenu(void)
{
        printf("\n===== PARKING GARAGE FEE SYSTEM =====\n\n");
        printf("1. Process New Customer\n");
        printf("2. View Daily Summary\n");
        printf("3. Exit Program\n\n");
        printf("Enter your choice: ");
}


void printDailySummary(int totalCustomers, int motorcycleCount, int sedanCount, int coupeCount, int truckCount, int suvCount, double totalRevenue, int isFinal)
{
    if(isFinal == 1)
    {
        printf("\n===== FINAL DAILY SUMMARY =====\n");
    }
    else
    {
        printf("\n===== DAILY SUMMARY =====\n");
    }

    printf("Total Customers: %d\n\n", totalCustomers);
    printf("Motorcycles:     %d\n", motorcycleCount);
    printf("Sedans:          %d\n", sedanCount);
    printf("Coupes:          %d\n", coupeCount);
    printf("Trucks:          %d\n", truckCount);
    printf("SUVs:            %d\n\n", suvCount);
    printf("Total Revenue:   $%.2f\n", totalRevenue);

    if(totalCustomers == 0)
    {
        printf("\nNo customers have been processed yet.\n");
    }

    printf("===============================\n");
}

void printReceipt(int receiptNumber, int vehicleType, int hours, double fee) 
{
	printf("\n===== PARKING RECEIPT =====\n");
	printf("Receipt Number: %d\n", receiptNumber);
        switch (vehicleType) 
        {
		case 1: printf("Vehicle Type:   Motorcycle\n"); 
      		break;
		case 2: printf("Vehicle Type:   Sedan\n");
      		break;
		case 3: printf("Vehicle Type:   Coupe\n");
      		break;
		case 4: printf("Vehicle Type:   Truck\n");
      		break;
		case 5: printf("Vehicle Type:   SUV\n");
      		break;
    	}
	printf("Hours Parked:   %d\n", hours);
	printf("Hourly Rate:    $%.2f\n", getHourlyRate(vehicleType));
	printf("Total Fee:      $%.2f\n", fee);
	printf("===========================\n");
}
	

int getParkingHours(void)
{
    printf("Enter hours parked (1-24): ");
    return readNumberInRange(1, 24);
}

double getHourlyRate(int vehicleType)
{
    switch (vehicleType)
    {
        case 1:
            return MOTORCYCLE_RATE;
        case 2:
        case 3:
            return SEDAN_COUPE_RATE;
        case 4:
        case 5:
            return TRUCK_SUV_RATE;
        default:
            return 0.00;
    }
}

double calculateFee(int vehicleType, int hours)
{
    double vehiclePrice = getHourlyRate(vehicleType);
    
    double totalFee = vehiclePrice * hours;
    if(totalFee >= MAX_FEE)
    {
        return MAX_FEE;
    }
    
    return totalFee;
}

int main(void)
{
        int totalCustomers = 0;
        int motorcycleCount = 0;
        int sedanCount = 0;
        int coupeCount = 0;
        int truckCount = 0;
        int suvCount = 0;
        double totalRevenue = 0.0;

        int choice;
        int vehicleType = 0;
        int hours = 0;
        double fee = 0.0;

        int running = 1;


        while (running)
        {
                displayMenu();
                choice = readNumberInRange(1, 3);

                switch (choice)
                {
                        case 1:
                                vehicleType = getVehicleType();
                                hours = getParkingHours();

                                fee = calculateFee(vehicleType, hours);
                                totalCustomers++;
                                totalRevenue += fee;

                                switch (vehicleType)
                                {
                                        case 1: motorcycleCount++; break;
                                        case 2: sedanCount++; break;
                                        case 3: coupeCount++; break;
                                        case 4: truckCount++; break;
                                        case 5: suvCount++; break;
                                }
                                printReceipt(totalCustomers, vehicleType, hours, fee);

                                break;

                        case 2:
                                printDailySummary(totalCustomers, motorcycleCount, sedanCount, coupeCount, truckCount, suvCount, totalRevenue, 0);
                                break;

                        case 3:
                                printDailySummary(totalCustomers, motorcycleCount, sedanCount, coupeCount, truckCount, suvCount, totalRevenue, 1);
                                running = 0;
                                break;
                }
        }

        printf("\nThank you for using the Parking Garage Fee System!\n\n");
        return 0;
}
