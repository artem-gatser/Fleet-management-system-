using System;
using System.Collections.Generic;

namespace Rental
{
    public static class FleetSearch
    {
        // Поиск по названию модели
        public static BaseVehicle? FindVehicle(IEnumerable<BaseVehicle> fleet, string model)
        {
            ArgumentNullException.ThrowIfNull(fleet);
            if (string.IsNullOrWhiteSpace(model))
            {
                return null;
            }

            foreach (var vehicle in fleet)
            {
                if (vehicle != null && string.Equals(vehicle.Model, model, StringComparison.OrdinalIgnoreCase))
                {
                    return vehicle;
                }
            }

            return null;
        }

        // Поиск по идентификатору Id
        public static BaseVehicle? FindVehicle(IEnumerable<BaseVehicle> fleet, ulong id)
        {
            ArgumentNullException.ThrowIfNull(fleet);

            foreach (var vehicle in fleet)
            {
                if (vehicle != null && vehicle.Id == id)
                {
                    return vehicle;
                }
            }

            return null;
        }
    }
}