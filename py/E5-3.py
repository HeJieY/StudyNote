class InsurancePolicy:
    def __init__(self,price_of_item):
        self.price_of_insured_item = price_of_item

class VehicleInsurance(InsurancePolicy):
    def __init__(self,price,name):
        super().__init__(price)
        self.vehicle_name = name
    def get_rate(self):
        return self.price_of_insured_item * 0.001

class HomeInsurance(InsurancePolicy):
    def __init__(self,price,number):
        super().__init__(price)
        self.member_number = number
    def get_rate(self):
        return self.price_of_insured_item * 0.00005

vehicle = VehicleInsurance(2000,"汽车")
home = HomeInsurance(1000000,5)
print(f"交通:{vehicle.get_rate()},家庭:{home.get_rate()}")