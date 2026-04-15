def student_management_menu():
    student_records = []

    while True:
        print("\n")
        print("***********************************************")
        print("\n")
        print(" STUDENT MANAGEMENT SYSTEM ")
        print("--------------------------------------------------")
        print("1. Add Student Detail")
        print("2. View All Students")
        print("3. Exit")
        print("----------------------------------------------------")

        choice = input("Enter choice (1-3): ")

        if choice == '1':
            print("\n--- Add New Student ---")
            name = input("Enter Name: ")
            id_no = input("Enter id Number: ")
            dept = input("Enter Department: ")
            
            record = "Name: " + name + " | id: " + id_no + " | Dept: " + dept
            student_records.append(record)
            print("\n Student added to the list")

        elif choice == '2':
            print("\n--- Registered Students ---")
            if not student_records:
                print("No records found")
            else:
                count = 1
                for student in student_records:
                    print(f"{count}. {student}")
                    count += 1  

        elif choice == '3':
            print("Exiting")
            break
        else:
            print("Invalid selection. Please enter 1, 2, or 3")


student_management_menu()