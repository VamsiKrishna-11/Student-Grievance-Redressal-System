import os
import json
import pandas as pd

BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DATA_PATH = os.path.join(BASE_DIR, "data", "database.json")
CSV_PATH = os.path.join(BASE_DIR, "data", "grievances.csv")

def save_data(data_list):
    os.makedirs(os.path.dirname(DATA_PATH), exist_ok=True) 
    with open(DATA_PATH, 'w') as file:
        json.dump(data_list, file, indent=4)
    print(f"[SYSTEM] Saved to {DATA_PATH}")

def load_data():
    try:
        with open(DATA_PATH, 'r') as file:
            return json.load(file)
    except FileNotFoundError:
        print("\n[SYSTEM INFO] Database not found. Initializing new record storage.")
        return []
    except json.JSONDecodeError:
        # Week 11: Handling corrupted JSON files
        print("\n[CRITICAL ERROR] Database file is corrupted!")
        raise SystemExit("Exiting: Please fix 'database.json' or delete it to reset.")
    
def export_to_csv(data_list):
    if not data_list:
        print("Nothing to export yet.")
        return        
    df = pd.DataFrame(data_list)
    df.to_csv("data/grievance_report.csv", index=False)
    print("\n[SYSTEM] CSV Report generated: grievance_report.csv")