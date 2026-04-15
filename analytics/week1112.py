import pandas as pd
import matplotlib.pyplot as plt

# 1. Create a dummy dataset (you can also use pd.read_csv('your_file.csv'))
data = {
    'Student': ['Alice', 'Bob', 'Charlie', 'David', 'Eva', 'Frank'],
    'Subject': ['Math', 'Math', 'Science', 'Science', 'Math', 'Science'],
    'Score': [85, 92, 78, None, 95, 88] # Added a None to show cleaning
}
df = pd.DataFrame(data)

# 2. Clean missing values
# We'll fill the missing score with the average score
df['Score'] = df['Score'].fillna(df['Score'].mean())

# 3. Filter & Group Data
# Let's see the average score per subject
grouped_data = df.groupby('Subject')['Score'].mean()

# 4. Generate stats (Min, Max, Mean, Median)
print("--- Statistics for Scores ---")
print(f"Max Score: {df['Score'].max()}")
print(f"Min Score: {df['Score'].min()}")
print(f"Mean Score: {df['Score'].mean():.2f}")
print(f"Median Score: {df['Score'].median()}")

# 5. Visualize
plt.figure(figsize=(8, 4))

# Bar chart of students and scores
plt.bar(df['Student'], df['Score'], color='skyblue')
plt.title('Student Scores Comparison')
plt.xlabel('Student Name')
plt.ylabel('Score')
plt.show()







import pandas as pd
import matplotlib.pyplot as plt

# 1. Simulate/Parse Log File
# In a real scenario, you'd use: with open('server.log', 'r') as file:
log_data = [
    "2024-05-01 08:00,INFO",
    "2024-05-01 08:30,ERROR",
    "2024-05-01 09:00,INFO",
    "2024-05-01 09:15,INFO",
    "2024-05-01 10:00,ERROR",
    "2024-05-01 10:30,INFO",
    "2024-05-01 10:45,INFO",
]

# 2. Convert to DataFrame
parsed_logs = []
for line in log_data:
    timestamp, log_type = line.split(',')
    parsed_logs.append({'Timestamp': timestamp, 'Type': log_type})

df_logs = pd.DataFrame(parsed_logs)
df_logs['Timestamp'] = pd.to_datetime(df_logs['Timestamp'])
df_logs['Hour'] = df_logs['Timestamp'].dt.hour

# 3. Count log types
print("--- Log Type Counts ---")
print(df_logs['Type'].value_counts())

# 4. Identify peak hours
peak_hour = df_logs['Hour'].value_counts().idxmax()
print(f"\nPeak Hour for activity: {peak_hour}:00")

# 5. Plot time-series graph
# Count logs per hour
hourly_counts = df_logs.groupby('Hour').size()

plt.plot(hourly_counts.index, hourly_counts.values, marker='o', linestyle='-', color='red')
plt.title('Server Activity Over Time')
plt.xlabel('Hour of Day')
plt.ylabel('Number of Logs')
plt.grid(True)
plt.show()





import pandas as pd
import matplotlib.pyplot as plt

csv_data = """id,name,maths,science,english
1,Alice,85.0,90,88.0
2,Bob,78.0,85,NaN
3,Charlie,92.0,88,91.0
4,David,NaN,70,75.0
5,Eva,88.0,92,89.0"""

df = pd.read_csv(io.StringIO(csv_data))
print("--- TC11.1: DataFrame Loaded ---")
print(df)

null_count = df.isnull().sum().sum()
print(f"\n--- TC11.2: Null count ---")
print(f"Null count: {null_count}")

high_maths = df[df['maths'] >= 85]
print("\n--- TC11.3: Filter + Group ---")
print(f"result\nPass {len(high_maths)}")

means = df[['maths', 'science', 'english']].mean()
print("\n--- TC11.4: Mean ---")
print(means)

print("\n--- TC11.5: Plot ---")
plt.plot(df['name'], df['maths'], marker='o', color='green', label='Maths Score')
plt.title('Student Names vs Maths Scores')
plt.xlabel('Student Names')
plt.ylabel('Maths Scores')
plt.legend()
plt.show()
print("Graph displayed")




import pandas as pd         
import matplotlib.pyplot as plt

print("--- TC12.1: Parsing log file ---")
log_list = []
try:
    with open('logs.txt', 'r') as file:
        for line in file:
            parts = line.strip().split(',')
            if len(parts) == 2:
                log_list.append(parts)
    print("log file data is loaded")
except FileNotFoundError:
    print("Error: logs.txt not found!")

print("\n--- TC12.2: Converting to DataFrame ---")
df = pd.DataFrame(log_list, columns=['Timestamp', 'Level'])
df['Timestamp'] = pd.to_datetime(df['Timestamp'])
print("Data Frame of log file is displayed:")
print(df)

print("\n--- TC12.3: Identify peak hours ---")
df['Hour'] = df['Timestamp'].dt.hour
peak_hour = df['Hour'].value_counts().idxmax()
print(f"The time interval with the highest number of requests: {peak_hour}:00")

print("\n--- TC12.4: Count log types ---")
log_counts = df['Level'].value_counts()
print(log_counts)

log_counts.plot(kind='bar', color=['blue', 'orange', 'red'])
plt.title('Count of Log Levels (INFO, WARNING, ERROR)')
plt.xlabel('Log Level')
plt.ylabel('Frequency')
plt.show()

print("\n--- TC12.5: Plot time-series graph ---")
hourly_trend = df.groupby('Hour').size()

plt.figure()
plt.plot(hourly_trend.index, hourly_trend.values, marker='o', color='purple')
plt.title('Log Frequency Over Time')
plt.xlabel('Hour of Day')
plt.ylabel('Number of Logs')
plt.grid(True)
plt.show()
print("Line chart of logs over time displayed")