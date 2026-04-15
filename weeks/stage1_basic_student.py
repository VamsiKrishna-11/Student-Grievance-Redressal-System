def input_grievance():
    print("--- SGRS: Grievance ---")
    
    student_name = input("Enter Student Name: ")
    student_id = input("Enter Student ID: ")
    department = input("Enter Department: ")
    
    print("\nSelect Category: Academic, Exam, Hostel, Transport, Others")
    category = input("Enter Grievance Category: ")
    description = input("Enter Detailed Description: ")

    print("\n")
    print("******************************************************")
    print("                GRIEVANCE SUMMARY      ")
    print("*******************************************************")
    print(f"STUDENT    : {student_name}")
    print(f"ID NUMBER  : {student_id}")
    print(f"DEPARTMENT : {department}")
    print(f"CATEGORY   : {category}")
    print(f"ISSUE      : {description}")
    print("**************************************************************")
    print("Status: Submitted Successfully")

input_grievance()