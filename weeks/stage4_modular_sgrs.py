grievance_db = []

def add_grievance():
    print("\nSubmit New Grievance")
    name = input("Student Name: ").strip().title()
    roll = input("Roll Number: ").strip().upper()
    cat = input("Category (Academic/Hostel/Exam): ").strip().capitalize()
    issue = input("Description: ").strip()

    record = {
        "name": name,
        "id": roll,
        "category": cat,
        "description": issue,
        "status": "Submitted"
    }
    
    grievance_db.append(record)
    print(f"SUCCESS Grievance ID {roll} recorded.")

def view_all():
    print("\n" + "------------------------------------------------------------")
    print("No.\tRoll ID\t\tCategory\tStatus")
    print("------------------------------------------------------------------")
    
    if not grievance_db:
        print("No grievances in the system.")
    else:
        for i, g in enumerate(grievance_db, 1):
            print(f"{i} | {g['id']} | {g['category']} | {g['status']}")
    print("----------------------------------------------------------------")

def search_grievance():
    search_id =    print("\n") 
    input("\nEnter Roll Number to track: ").strip().upper()
    
    for g in grievance_db:
        if g['id'] == search_id:
            print("\n--- Grievance Details Found ---")
            print(f"Student: {g['name']}")
            print(f"Status : {g['status']}")
            print(f"Issue  : {g['description']}")
            return 
            
    print(f"No records found for ID: {search_id}")

def main():
    while True:
        print("\n--- SGRS MAIN MENU (MODULAR) ---")
        print("1. Add Grievance\n2. View All\n3. Search/Track\n4. Exit")
        choice = input("Select (1-4): ").strip()

        if choice == '1':
            add_grievance()
        elif choice == '2':
            view_all()
        elif choice == '3':
            search_grievance()
        elif choice == '4':
            print("Exiting System...")
            break
        else:
            print("Invalid Choice!")

main()