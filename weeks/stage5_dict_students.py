student_db = {}

unique_ids = set()

activity_log = []

def add_student():
    print("\n--- Register Student ---")
    s_id = input("Enter Student ID: ").strip().upper()
    
    if s_id in unique_ids:
        print("[ERROR] This ID already exists!")
        return

    name = input("Enter Name: ").strip().title()
    dept = input("Enter Department: ").strip().upper()
    
    student_db[s_id] = {
        "name": name,
        "dept": dept,
        "status": "Active"
    }
    
    unique_ids.add(s_id)
    log_entry = (s_id, "REGISTERED", "2026-03-11")
    activity_log.append(log_entry)
    
    print(f"[SUCCESS] {name} registered.")

def view_logs():
    print("\n--- Activity History---")
    for log in activity_log:
        user_id, action, date = log
        print(f"[{date}] ID: {user_id} | Action: {action}")

def search_student():
    s_id = input("Enter ID to search: ").upper()
    if s_id in student_db:
        info = student_db[s_id]
        print(f"Name: {info['name']} | Dept: {info['dept']}")
    else:
        print("Student not found.")


add_student() 
add_student() 
search_student()
view_logs()