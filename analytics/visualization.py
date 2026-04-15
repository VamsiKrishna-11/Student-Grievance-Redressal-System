import matplotlib.pyplot as plt
import pandas as pd

def generate_charts():
    try:
        # Change 'grievances.csv' to 'grievance_report.csv'
        df = pd.read_csv("data/grievance_report.csv")
        
        # 1. Bar Chart: Grievances per Student
        plt.figure(figsize=(10, 6))
        df['student'].value_counts().plot(kind='bar', color='skyblue')
        
        plt.title('Grievance Distribution by Student')
        plt.xlabel('Student Name')
        plt.ylabel('Number of Grievances')
        plt.xticks(rotation=45)
        
        plt.tight_layout()
        plt.savefig('data/analytics_chart.png') # Saves a copy
        plt.show() # Shows the window
        
    except Exception as e:
        print(f"Could not generate chart: {e}")