# Class for when physical limits are breached
class PhysicsConstraintError(Exception):
    pass





# Abstract base class for all rolling stock
class RollingStock:

    # constructor of the class
    def __init__(self, id_str, weight):

        self.id = id_str

        self.weight = weight





# Locomotive class inheriting from RollingStock
class Locomotive(RollingStock):

    # constructor
    def __init__(self, id_str, weight, pull_capacity, fuel_rate):

        super().__init__(id_str, weight)

        self.pull_capacity = pull_capacity

        self.fuel_rate = fuel_rate





# freightCar class inheriting from RollingStock
class FreightCar(RollingStock):

    # constructor
    def __init__(self, id_str, empty_weight, cargo_weight, destination):

        super().__init__(id_str, empty_weight)

        self.cargo_weight = cargo_weight

        self.destination = destination



    # property to get total weight
    @property
    def total_weight(self):

        return self.weight + self.cargo_weight





# Class to manage the train assembly
class Train:

    # constructor
    def __init__(self):

        self.stock_list = []



    # wen a stock is to be coupled
    def couple(self, stock):

        self.stock_list.append(stock)



    # Removing a specific stock
    def uncouple(self, stock_id):

        for i, stock in enumerate(self.stock_list):

            if stock.id == stock_id:

                return self.stock_list.pop(i)

        return None



    # Returning the sum of all weights
    def get_total_weight(self):

        total = 0

        for stock in self.stock_list:

            if isinstance(stock, FreightCar):

                total += stock.total_weight

            else:

                total += stock.weight

        return total



    # returning the sum of all pull capacities
    def get_total_pull(self):

        return sum(stock.pull_capacity for stock in self.stock_list if isinstance(stock, Locomotive))



    # Validating if the train can move
    def validate_physics(self):

        if self.get_total_weight() > self.get_total_pull():

            raise PhysicsConstraintError("Total weight exceeds pull capacity.")



    # helper to get all locomotives
    def get_locomotives(self):

        return [stock for stock in self.stock_list if isinstance(stock, Locomotive)]





# class for the network  graph
class RailwayNetwork:

    # constructor
    def __init__(self):

        self.graph = {}



    # ADding a link between two stations
    def add_link(self, station_a, station_b, distance):

        if station_a not in self.graph:

            self.graph[station_a] = {}

        if station_b not in self.graph:

            self.graph[station_b] = {}



        self.graph[station_a][station_b] = distance

        self.graph[station_b][station_a] = distance



    # getting distance between two stations
    def get_distance(self, station_a, station_b):

        return self.graph.get(station_a, {}).get(station_b, -1)





# Thee master function to run the simulation
def run_delivery_schedule(train, network, route_list):

    total_fuel_consumed = 0.0



    # If there is nothing to do
    if len(route_list) < 2:

        return 0.0



    current_station = route_list[0]



    # looping   through the route
    for next_station in route_list[1:]:

        # uncoupling cars for the current station
        cars_to_uncouple = [car.id for car in train.stock_list 
                            if isinstance(car, FreightCar) and car.destination == current_station]

        for car_id in cars_to_uncouple:

            train.uncouple(car_id)



        # PHysics Check before moving
        train.validate_physics()



        # calculating Distance
        distance = network.get_distance(current_station, next_station)

        # If invalid path or something similar
        if distance == -1:

            raise ValueError("No direct link found")



        # Fuel Calculation
        locomotives = train.get_locomotives()

        if not locomotives:

            raise PhysicsConstraintError("No locomotives")



        avg_fuel_rate = sum(loco.fuel_rate for loco in locomotives) / len(locomotives)

        fuel_for_leg = train.get_total_weight() * distance * avg_fuel_rate

        total_fuel_consumed += fuel_for_leg



        # Moving to the next station
        current_station = next_station



    # Checking one last time at the terminal station
    cars_to_uncouple = [car.id for car in train.stock_list 
                        if isinstance(car, FreightCar) and car.destination == current_station]

    for car_id in cars_to_uncouple:

        train.uncouple(car_id)



    # returning the final float
    return total_fuel_consumed

