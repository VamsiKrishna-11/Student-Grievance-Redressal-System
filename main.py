import datetime
from analytics.data_handler import save_data, load_data, export_to_csv
from analytics import save_data, load_data, export_to_csv
from student import get_verified_input
from student.validators import validate_roll_id, validate_name, GrievanceValidationError
from analytics.visualization import generate_charts

class Record:
    def __init__(self):
        self.__timestamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")

    def get_time(self):
        return self.__timestamp

class Student:
    def __init__(self, name, roll_id):
        self.name = name
        self.roll_id = roll_id

class Grievance(Record):
    def __init__(self, student_obj, issue):
        super().__init__()
        self.student = student_obj
        self.issue = issue
        self.is_resolved = False


# WEEK 11
def get_verified_input():
    print("\n--- Student Grievance Entry (Verified) ---")
    
    while True:
        try:
            name = input("Enter Student Name: ")
            validate_name(name) # This will "raise" an error if invalid
            
            roll_id = input("Enter 10-digit Roll ID: ")
            validate_roll_id(roll_id) # This will "raise" an error if invalid
            
            return name, roll_id
        except GrievanceValidationError as e:
            # Week 11: Catching the custom error and showing it to the user
            print(f"❌ Input Error: {e}")
            print("Please try again.\n")


# #Week 103  ##
# def get_verified_input():
#     print("\n--- Student Grievance Entry ---")
#     while True:
#         name = input("Enter Student Name: ").strip()
#         if len(name) >= 3:
#             break
#         print("Error: Name must be at least 3 characters.")

#     while True:
#         roll_id = input("Enter 10-digit Roll ID: ").strip()
#         if roll_id.isdigit() and len(roll_id) == 10:
#             break
#         print("Error: Roll ID must be exactly 10 digits.")
    
#     return name, roll_id

def main():
    all_records = load_data()

    name, roll_id = get_verified_input()
    
    issue = input("Describe your grievance: ").strip()
    
    if not issue:
        print("Operation Cancelled: Issue description cannot be empty.")
        return

    current_student = Student(name, roll_id)
    new_grievance = Grievance(current_student, issue)

    print("\n--- Review Submission ---")
    print(f"ID: {current_student.roll_id} | Student: {current_student.name}")
    print(f"Issue: {new_grievance.issue}")
    print(f"Time: {new_grievance.get_time()}")

    new_entry = {
        "time": new_grievance.get_time(),
        "id": current_student.roll_id,
        "student": current_student.name,
        "issue": new_grievance.issue,
        "status": "Pending"
    }

    all_records.append(new_entry)
    save_data(all_records)
    export_to_csv(all_records)
    # At the end of your main() function or as a menu option:
    if input("\nView Analytics Dashboard? (y/n): ").lower() == 'y':
        generate_charts()

if __name__ == "__main__":
    main()