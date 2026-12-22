#pragma once

#include <Server/Components/Vehicles/vehicle_seats.hpp>
#include <Server/Components/Vehicles/vehicle_models.hpp>
#include <Server/Components/Vehicles/vehicle_components.hpp>

inline uint8_t getVehiclePassengerSeatsFixed(int model)
{
	uint8_t seats = Impl::getVehiclePassengerSeats(model);

	// Allow up to eight passengers when the SDK has no seat count.
	return seats == 0xFF ? 8 : seats;
}

inline bool getVehicleModelInfoFixed(int model, VehicleModelInfoType type, Vector3& out)
{
	if (Impl::getVehicleModelInfo(model, type, out))
	{
		return true;
	}

	// Use model 400 for NPC seat offsets when the lookup leaves the output unset.
	return Impl::getVehicleModelInfo(400, type, out);
}

inline bool isValidComponentForVehicleModelFixed(int vehicleModel, int componentId)
{
	if (componentId < 1000)
	{
		return false;
	}

	if (Impl::isValidComponentForVehicleModel(vehicleModel, componentId))
	{
		return true;
	}

	int normalizedComponentId = componentId - 1000;
	if (normalizedComponentId >= MAX_VEHICLE_COMPONENTS - 2)
	{
		return false;
	}

	// Only custom models lack a component compatibility table.
	return vehicleModel < 400 || vehicleModel > 611;
}
