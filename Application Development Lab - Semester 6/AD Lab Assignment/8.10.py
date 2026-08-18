import pandas as pd

df = pd.read_csv("data.csv")

avg = df.groupby('Dept')['Salary'].transform('mean')
df = df[df['Salary'] < avg]

print(df)