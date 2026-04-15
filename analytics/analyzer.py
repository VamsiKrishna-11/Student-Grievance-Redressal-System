import pandas as pd
import numpy as np

def get_summary_statistics():
    try:
        df = pd.read_csv("data/grievances.csv")
        if df.empty:
            return "No data available."
            
        # Using Pandas to group data
        category_counts = df['issue'].value_counts() # This finds recurring issues
        
        # Using NumPy for a simple metric (e.g., total count)
        total_grievances = np.array(df.index).size
        
        return {
            "total": total_grievances,
            "categories": category_counts.to_dict()
        }
    except FileNotFoundError:
        return "Report file not found."