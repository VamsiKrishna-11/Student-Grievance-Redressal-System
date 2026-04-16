def get_verified_input():
    # 1. Validate Name (Cannot be empty)
    while True:
        name = input("Enter Student Name: ").strip()
        if len(name) > 2:
            break
        print("Name is too short! Please enter a valid name.")

    # 2. Validate ID (Must be numbers only)
    while True:
        s_id = input("Enter 10-digit Student ID: ").strip()
        if s_id.isdigit() and len(s_id) == 10:
            break
        print("Invalid ID! Please enter exactly 10 digits.")
        
    return name, s_id