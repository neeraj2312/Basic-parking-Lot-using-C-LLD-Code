#include <bits/stdc++.h>
using namespace std;

// Vehicle Heirarchy

enum class VehicleType
{
	Bike,
	Car,
	Truck
};

class Vehicle
{
protected:
	string licensePlate;
	VehicleType type;

public:
	Vehicle(string plate, VehicleType t)
	{
		licensePlate = plate;
		type = t;
	}
	virtual ~Vehicle() = default;

	VehicleType getType() const
	{
		return type;
	}
	string getPlate() const
	{
		return licensePlate;
	}
};

class Bike : public Vehicle
{
public:
	Bike(string plate) : Vehicle(plate, VehicleType::Bike) {}
};

class Car : public Vehicle
{
public:
	Car(string plate) : Vehicle(plate, VehicleType::Car) {}
};

class Truck : public Vehicle
{
public:
	Truck(string plate) : Vehicle(plate, VehicleType::Truck) {}
};

// Parking Spot
enum class SpotSize
{
	Small,
	Medium,
	Large
};

class ParkingSpot
{
	int id;
	SpotSize size;
	Vehicle *vehicle; // nullptr if free

public:
	ParkingSpot(int i, SpotSize s)
	{
		id = i;
		size = s;
		vehicle = nullptr;
	}

	bool isAvailable() const
	{
		return vehicle == nullptr;
	}

	SpotSize getSize() const
	{
		return size;
	}

	int getId() const
	{
		return id;
	}

	bool canFit(Vehicle *v)
	{
		if (v->getType() == VehicleType::Bike)
			return true;
		if (v->getType() == VehicleType::Car && size != SpotSize::Small)
			return true;
		if (v->getType() == VehicleType::Truck && size == SpotSize::Large)
			return true;
		return false;
	}

	bool park(Vehicle *v)
	{
		if (isAvailable() && canFit(v))
		{
			vehicle = v;
			return true;
		}
		return false;
	}

	void leave()
	{
		vehicle = nullptr;
	}
};

// Parking level

class Level
{
	int floor;
	vector<ParkingSpot> spots;

public:
	Level(int f, int numSpots) : floor(f)
	{
		// Allocating 25% for small, 50%for medium vehicle, 25% for Large vehicle
		for (int i = 0; i < numSpots; i++)
		{
			if (i < numSpots / 4)
				spots.emplace_back(i, SpotSize::Small);
			else if (i < 3 * numSpots / 4)
				spots.emplace_back(i, SpotSize::Medium);
			else
				spots.emplace_back(i, SpotSize::Large);
		}
	}

	bool parkVehicle(Vehicle *v)
	{
		for (auto &spot : spots)
		{
			if (spot.park(v))
			{
				return true;
			}
		}
		return false;
	}

	void freeSpot(int spotId)
	{
		spots[spotId].leave();
	}
};

// Parking Lot

class ParkingLot{
	vector<Level>levels;
	public:
	ParkingLot(int numLevels,int spotsPerLevel){
		for(int i=0;i<numLevels;i++){
			levels.emplace_back(i,spotsPerLevel);
		}
	}

	bool parkVehicle(Vehicle *v){
		for(auto& level:levels){
			if(level.parkVehicle(v))return true;
		}
		return false;
	}
};

int main()
{
	ParkingLot lot(1,4); //2 levels, 10 spots each
	Car c1("1321");
	Bike b1("13213");
	Bike b2("13214");
	Bike b3("13215");
	Truck t1("1234");

	cout<< (lot.parkVehicle(&c1) ? "Car parked ": "No space")<<endl;
	cout<< (lot.parkVehicle(&b1) ? "Bike parked ": "No space")<<endl;
	cout<< (lot.parkVehicle(&t1) ? "Truck parked ": "No space")<<endl;
	cout<< (lot.parkVehicle(&b2) ? "Bike parked ": "No space")<<endl;
	cout<< (lot.parkVehicle(&b3) ? "Bike parked ": "No space")<<endl;
	return 0;
}