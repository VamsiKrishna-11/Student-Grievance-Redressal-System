def student_search_system():
    student_database = []

    while True:
        print("\n" + "------------------------------------------------------------")
        print(" SGRS: STUDENT DATA & SEARCH SYSTEM ")
        print("1. Register Student")
        print("2. Display All Records (Table View)")
        print("3. Search Student by ID")
        print("4. Exit")
        
        choice = input("\nSelect (1-4): ").strip()

        if choice == '1':
            print("\n--- Registration ---")
            name = input("Enter Name: ").strip().title()
            roll_no = input("Enter Roll Number: ").strip().upper()
            dept = input("Enter Department: ").strip().upper()
            student_record = {
                "name": name, 
                "id": roll_no, 
                "dept": dept
            }
            student_database.append(student_record)
            print(f"\n {name} Succesfully added to database.")

        elif choice == '2':
            print("\n" + "-----------------------------------------------------------------------")
            print("No.\tID\tName\tDept")
            print("-----------------------------------------------------------")
            
            if not student_database:
                print("No records found in system.")
            else:
                for i, student in enumerate(student_database, 1):
                    print(f"{i:<5} {student['id']:<12} {student['name']:<15} {student['dept']:<10}")
            print("----------------------------------------------------")

        elif choice == '3':
            print("\nSearch")
            search_id = input("Enter Roll Number to find: ").strip().upper()
            found = False

            for student in student_database:
                if student['id'] == search_id:
                    print("\nRECORD FOUND")
                    print(f"Name: {student['name']}\nDept: {student['dept']}")
                    found = True
                    break
            
            if not found:
                print(f"\n[ERROR] No student found with ID: {search_id}")

        elif choice == '4':
            print("Exiting")
            break
        
        else:
            print("INVALID choice. Choose 1, 2, 3, or 4.")

student_search_system()