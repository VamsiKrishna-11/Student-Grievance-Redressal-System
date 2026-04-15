from analytics.data_handler import save_data, load_data, export_to_csv

import datetime

class Record:
    def __init__(self):
        self.__timestamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")

    def get_time(self):
        return self.__timestamp

class Grievance(Record):
    def __init__(self, student_obj, issue):
        super().__init__()
        self.student = student_obj
        self.issue = issue
        self.is_resolved = False

    def show_full_record(self):
        print(f"Filed on: {self.get_time()}")
        print(f"Student: {self.student.name}")
        print(f"Issue: {self.issue}")

class Student:
    def __init__(self, name):
        self.name = name

test_student = Student("Vamsi Krishna")
my_grievance = Grievance(test_student, "The hostel internet is slow.")
my_grievance.show_full_record()
print(my_grievance.get_time())

# --- Week 8 Update ---
# 1. Create a list to hold multiple grievances
all_grievances = load_data() 

# 2. Convert your object into a simple dictionary for saving
# (Files prefer simple dictionaries over complex objects)
new_entry = {
    "time": my_grievance.get_time(),
    "student": my_grievance.student.name,
    "issue": my_grievance.issue,
    "resolved": my_grievance.is_resolved
}

# 3. Add the new entry to the list and SAVE IT
all_grievances.append(new_entry)
save_data(all_grievances)

export_to_csv(all_grievances)