class Student:
    def __init__(self, name, age, phone, department):
        self.name = name
        self.age = age
        self.phone = phone
        self.department = department
        self.grievance_msg = "No grievance filed."
        self.status = "Open"

    def update_grievance(self, new_msg):
        """Method to update the student's complaint."""
        self.grievance_msg = new_msg
        print(f"Grievance updated for {self.name}.")

    def display_grievance(self):
        """Method to show the full status of the record."""
        print(f"\n--- Student Record ---")
        print(f"Name: {self.name} | Dept: {self.department}")
        print(f"Issue: {self.grievance_msg}")
        print(f"Status: {self.status}")

student1 = Student("Ram", 20, "9824665256", "ECE")
student1.display_grievance()
student1.update_grievance("Hostel Wi-Fi is not working.")
student1.display_grievance()